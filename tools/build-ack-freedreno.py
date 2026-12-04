#!/usr/bin/env python3
"""Build A5 Freedreno GLES against ACK MSM without editing shared Mesa sources."""
import argparse, hashlib, json, os, subprocess
from pathlib import Path
from ack_freedreno_gmem import relink_gmem
p = argparse.ArgumentParser(description=__doc__)
p.add_argument('--android', type=Path, required=True)
p.add_argument('--ndk', type=Path, required=True)
p.add_argument('--meson', type=Path, required=True)
p.add_argument('--out', type=Path, required=True)
p.add_argument('--arch', choices=('arm64', 'arm'), default='arm64')
p.add_argument('--jobs', type=int, default=6)
a = p.parse_args()
assert 1 <= a.jobs <= 16
android, ndk, out = a.android.resolve(), a.ndk.resolve(), a.out.resolve()
mesa = android/'external/mesa3d'
libdrm = android/'external/libdrm'
assert (mesa/'meson.build').is_file() and (libdrm/'meson.build').is_file()
assert out != mesa and out != libdrm and not out.is_relative_to(mesa)
out.mkdir(parents=True, exist_ok=True)
tools = ndk/'toolchains/llvm/prebuilt/linux-x86_64/bin'
triple, family, cpu = ('aarch64-linux-android', 'aarch64', 'armv8') if a.arch == 'arm64' else ('armv7a-linux-androideabi', 'arm', 'armv7')
assert (tools/(triple+'35-clang')).is_file()
install = out/'deps'
cross = out/'android.cross'
cross.write_text("[binaries]\n" +
    "c = " + repr(str(tools/(triple+'35-clang'))) + "\n" +
    "cpp = [" + repr(str(tools/(triple+'35-clang++'))) + ", '-fno-exceptions', '-fno-rtti']\n" +
    "ar = " + repr(str(tools/'llvm-ar')) + "\nstrip = " + repr(str(tools/'llvm-strip')) + "\npkg-config = 'pkg-config'\n" +
    "[built-in options]\ncpp_link_args = ['-static-libstdc++']\n" +
    "[host_machine]\nsystem = 'android'\ncpu_family = " + repr(family) + "\ncpu = " + repr(cpu) + "\nendian = 'little'\n" +
    "[properties]\nneeds_exe_wrapper = true\npkg_config_libdir = [" + repr(str(install/'usr/lib/pkgconfig')) + "]\n")
env = os.environ.copy()
env['PATH'] = str(a.meson.resolve().parent) + ':' + env['PATH']
# Mesa may choose a newer host Python; expose this tool environment's pure
# Python build dependencies to that interpreter as well.
env['PKG_CONFIG_SYSROOT_DIR'] = str(install)
env['PKG_CONFIG_ALLOW_SYSTEM_CFLAGS'] = '1'
env['PKG_CONFIG_ALLOW_SYSTEM_LIBS'] = '1'
env['PYTHONPATH'] = subprocess.check_output([str(a.meson.resolve().parent/'python3'), '-c', 'import site; print(site.getsitepackages()[0])'], text=True).strip()
def run(cmd):
    print(' '.join(map(str,cmd)), flush=True)
    subprocess.run(list(map(str,cmd)), env=env, check=True)
def setup(directory, source, options):
    run([a.meson, 'setup'] + (['--reconfigure', '--clearcache'] if (directory/'meson-private/coredata.dat').exists() else []) + ['--buildtype=release', directory, source,
         '--cross-file', cross, '--prefix=/usr', '--libdir=lib', '--wrap-mode=nofallback'] + options)
    run([a.meson, 'compile', '-C', directory, '-j', str(a.jobs)])
drmout = out/'libdrm'
setup(drmout, libdrm, ['-Dlibkms=false', '-Dtests=false', '-Dudev=false'] + ['-D'+name+'=disabled' for name in ('intel','radeon','amdgpu','nouveau','vmwgfx','omap','exynos','freedreno','tegra','vc4','etnaviv','cairo-tests','man-pages','valgrind')])
run([a.meson, 'install', '-C', drmout, '--destdir', install])
mesaout = out/'mesa'
setup(mesaout, mesa, ['-Dplatforms=android', '-Dplatform-sdk-version=35', '-Dandroid-stub=true', '-Dandroid-libbacktrace=disabled',
    '-Dgallium-drivers=freedreno', '-Dvulkan-drivers=', '-Dfreedreno-kmds=msm', '-Degl=enabled', '-Dgles1=enabled', '-Dgles2=enabled',
    '-Dopengl=true', '-Dglx=disabled', '-Dgbm=disabled', '-Dllvm=disabled', '-Dlibunwind=disabled', '-Dlmsensors=disabled',
    '-Dzstd=disabled', '-Dxmlconfig=disabled', '-Dbuild-tests=false', '-Degl-lib-suffix=_mesa', '-Dgles-lib-suffix=_mesa'])
gmem_patch = relink_gmem(mesa, mesaout, out)
# Meson's install step removes build-tree RUNPATH entries. Only explicitly
# selected real libraries enter runtime staging; android_stub is never copied.
runtime = out/'runtime'
run([a.meson, 'install', '--no-rebuild', '-C', mesaout, '--destdir', out/'mesa-install'])
runtime.mkdir(exist_ok=True)
import re, shutil
inputs = [install/'usr/lib/libdrm.so'] + [out/'mesa-install/usr/lib'/n for n in
    ('libEGL_mesa.so', 'libGLESv1_CM_mesa.so', 'libGLESv2_mesa.so', 'libgallium_dri.so')]
files = []
external = {'libc.so','libm.so','libdl.so','liblog.so','libcutils.so',
            'libhardware.so','libnativewindow.so','libsync.so','libz.so'}
selected = {f.name for f in inputs}
for f in inputs:
    assert f.is_file() and not f.is_symlink(), f
    raw = subprocess.check_output([str(tools/'llvm-readelf'), '-d', '-h', str(f)], text=True)
    assert not re.search(r'\((?:RUNPATH|RPATH)\)', raw), (f, 'unexpected runtime search path')
    needed = re.findall(r'\(NEEDED\).*?\[(.*?)\]', raw)
    soname = re.findall(r'\(SONAME\).*?\[(.*?)\]', raw)
    assert soname == [f.name], (f, soname)
    assert not (set(needed) - selected - external), (f, needed)
    assert ('AArch64' if a.arch == 'arm64' else 'ARM') in raw
    dst = runtime/f.name
    shutil.copyfile(f, dst)
    files.append(dict(path=str(dst.relative_to(out)), bytes=dst.stat().st_size,
                      sha256=hashlib.sha256(dst.read_bytes()).hexdigest(), soname=soname[0], needed=needed))
probe_source = Path(__file__).resolve().parent.parent/'src/ackdiag/freedreno_gles_probe.c'
probe = runtime/'freedreno-gles-probe'
run([tools/(triple+'35-clang'), '-std=c11', '-D_POSIX_C_SOURCE=200809L',
     '-Wall', '-Wextra', '-Werror', '-O2', probe_source,
     '-I', out/'mesa-install/usr/include', '-L', runtime,
     '-Wl,-rpath-link,'+str(mesaout/'android_stub'),
     '-Wl,-rpath-link,'+str(runtime), '-lEGL_mesa', '-lGLESv2_mesa', '-o', probe])
probe_dynamic = subprocess.check_output([str(tools/'llvm-readelf'), '-d', str(probe)], text=True)
assert not re.search(r'\((?:RUNPATH|RPATH)\)', probe_dynamic)
probe_record = dict(path=str(probe.relative_to(out)), bytes=probe.stat().st_size,
                    sha256=hashlib.sha256(probe.read_bytes()).hexdigest(),
                    source_sha256=hashlib.sha256(probe_source.read_bytes()).hexdigest())
# Also exercise Android's normal EGL loader; direct Mesa linking alone does
# not validate the production ro.hardware.egl dispatch and linker namespace.
platform_probe = runtime/'freedreno-platform-probe'
run([tools/(triple+'35-clang'), '-std=c11', '-D_POSIX_C_SOURCE=200809L',
     '-Wall', '-Wextra', '-Werror', '-O2', probe_source,
     '-lEGL', '-lGLESv2', '-o', platform_probe])
platform_dynamic = subprocess.check_output([str(tools/'llvm-readelf'), '-d', str(platform_probe)], text=True)
assert not re.search(r'\((?:RUNPATH|RPATH)\)', platform_dynamic)
assert set(re.findall(r'\(NEEDED\).*?\[(.*?)\]', platform_dynamic)) <= {'libEGL.so','libGLESv2.so','libc.so','libdl.so','libm.so'}
platform_probe_record = dict(path=str(platform_probe.relative_to(out)), bytes=platform_probe.stat().st_size,
    sha256=hashlib.sha256(platform_probe.read_bytes()).hexdigest(),
    source_sha256=hashlib.sha256(probe_source.read_bytes()).hexdigest())
gmem_probe_source = probe_source.with_name('freedreno_gmem_probe.c')
gmem_probe = runtime/'freedreno-gmem-probe'
run([tools/(triple+'35-clang'), '-std=c11', '-D_POSIX_C_SOURCE=200809L',
     '-Wall', '-Wextra', '-Werror', '-O2', gmem_probe_source,
     '-lEGL', '-lGLESv3', '-o', gmem_probe])
gmem_probe_record = dict(path=str(gmem_probe.relative_to(out)), bytes=gmem_probe.stat().st_size,
    sha256=hashlib.sha256(gmem_probe.read_bytes()).hexdigest(),
    source_sha256=hashlib.sha256(gmem_probe_source.read_bytes()).hexdigest())
import_probe_source = probe_source.with_name('freedreno_import_probe.c')
import_probe = runtime/'freedreno-import-probe'
run([tools/(triple+'35-clang'), '-std=c11', '-Wall', '-Wextra', '-Werror', '-O2',
     import_probe_source, '-lEGL', '-lGLESv3', '-lnativewindow', '-o', import_probe])
import_probe_record = dict(path=str(import_probe.relative_to(out)), bytes=import_probe.stat().st_size,
    sha256=hashlib.sha256(import_probe.read_bytes()).hexdigest(),
    source_sha256=hashlib.sha256(import_probe_source.read_bytes()).hexdigest())
shared_iova_source = probe_source.with_name('msm_shared_iova_probe.c')
shared_iova_probe = runtime/'msm-shared-iova-probe'
run([tools/(triple+'35-clang'), '-std=c11', '-D_GNU_SOURCE',
     '-Wall', '-Wextra', '-Werror', '-O2', '-static',
     '-I', mesa/'include/drm-uapi', shared_iova_source, '-o', shared_iova_probe])
shared_iova_probe_record = dict(path=str(shared_iova_probe.relative_to(out)),
    bytes=shared_iova_probe.stat().st_size,
    sha256=hashlib.sha256(shared_iova_probe.read_bytes()).hexdigest(),
    source_sha256=hashlib.sha256(shared_iova_source.read_bytes()).hexdigest())
def source_identity(path):
    def git(*args):
        return subprocess.check_output(['git', '-C', str(path), *args], text=True).strip()
    return dict(path=str(path), head=git('rev-parse','HEAD'),
                working_diff_sha256=hashlib.sha256(subprocess.check_output(['git','-C',str(path),'diff','HEAD','--','.'])).hexdigest(),
                status=git('status','--porcelain','--untracked-files=normal'))
(out/'build-manifest.json').write_text(json.dumps(dict(arch=a.arch, api=35, kernel_interface='upstream MSM DRM',
    source_script_sha256=hashlib.sha256(Path(__file__).read_bytes()).hexdigest(), files=files,
    sources=dict(mesa=source_identity(mesa), libdrm=source_identity(libdrm)),
    shared_iova_probe=shared_iova_probe_record, gmem_patch=gmem_patch, gmem_probe=gmem_probe_record, import_probe=import_probe_record, probe=probe_record, platform_probe=platform_probe_record, android_stub_libraries='link inputs only; never deploy stubs', runtime_verified=False), indent=2)+'\n')
