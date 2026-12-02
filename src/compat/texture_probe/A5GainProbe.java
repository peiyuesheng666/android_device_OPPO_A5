// SPDX-License-Identifier: Apache-2.0
// Bounded diagnostic tone staircase. Restore the original stream state on exit.
import android.app.ActivityThread;
import android.content.Context;
import android.media.AudioAttributes;
import android.media.AudioDeviceInfo;
import android.media.AudioFormat;
import android.media.AudioManager;
import android.media.AudioRecord;
import android.media.AudioTrack;
import android.media.MediaRecorder;
import android.media.audiofx.AutomaticGainControl;
import android.os.Looper;
import android.os.SystemClock;
import java.io.FileOutputStream;
import java.util.concurrent.CountDownLatch;
import java.util.concurrent.TimeUnit;
import java.util.concurrent.atomic.AtomicBoolean;

public final class A5GainProbe {
    static final int RATE = 48000;
    static synchronized void emit(String event, String fields) {
        System.out.println("A5_GAIN {\"event\":\"" + event + "\",\"elapsed_ns\":"
                + SystemClock.elapsedRealtimeNanos() + fields + "}");
        System.out.flush();
    }
    static final class Capture implements Runnable {
        final AtomicBoolean finish = new AtomicBoolean(false);
        final CountDownLatch ready = new CountDownLatch(1);
        final AudioRecord record;
        volatile Throwable failure;
        Capture(AudioManager audio) {
            this(audio, -1);
        }
        Capture(AudioManager audio, int requestedSource) {
            boolean unprocessed = "true".equals(audio.getProperty(
                    AudioManager.PROPERTY_SUPPORT_AUDIO_SOURCE_UNPROCESSED));
            int source = unprocessed ? MediaRecorder.AudioSource.UNPROCESSED
                                     : MediaRecorder.AudioSource.VOICE_RECOGNITION;
            if (requestedSource != -1) source = requestedSource;
            record = new AudioRecord(source, RATE, AudioFormat.CHANNEL_IN_MONO,
                    AudioFormat.ENCODING_PCM_16BIT, Math.max(RATE * 2,
                    AudioRecord.getMinBufferSize(RATE, AudioFormat.CHANNEL_IN_MONO,
                            AudioFormat.ENCODING_PCM_16BIT)));
            if (record.getState() != AudioRecord.STATE_INITIALIZED) {
                record.release();
                throw new IllegalStateException("Recorder uninitialized");
            }
            emit("capture_initialized", ",\"source\":" + source
                    + ",\"unprocessed_supported\":" + unprocessed
                    + ",\"record_session\":" + record.getAudioSessionId());
        }
        public void run() {
            AutomaticGainControl agc = null;
            int total = 0;
            try (FileOutputStream output = new FileOutputStream("/dev/a5-gain-resume98/capture.pcm")) {
                if (AutomaticGainControl.isAvailable()) {
                    agc = AutomaticGainControl.create(record.getAudioSessionId());
                    if (agc != null && agc.hasControl()) agc.setEnabled(false);
                }
                emit("capture_processing", ",\"agc_available\":" + AutomaticGainControl.isAvailable()
                        + ",\"agc_instance\":" + (agc != null)
                        + ",\"agc_enabled\":" + (agc != null && agc.getEnabled()));
                record.startRecording();
                short[] buffer = new short[4800];
                boolean announced = false;
                while (!finish.get()) {
                    if (total >= RATE * 42) throw new IllegalStateException("Capture exceeded 42 seconds");
                    int count = record.read(buffer, 0, buffer.length);
                    if (count <= 0) throw new IllegalStateException("Record read " + count);
                    byte[] bytes = new byte[count * 2];
                    for (int i = 0; i < count; ++i) {
                        bytes[i*2] = (byte)buffer[i];
                        bytes[i*2+1] = (byte)(buffer[i] >> 8);
                    }
                    output.write(bytes);
                    total += count;
                    if (!announced && total >= RATE/2) {
                        emit("capture_ready", ",\"samples\":" + total);
                        announced = true;
                        ready.countDown();
                    }
                }
                record.stop();
                emit("capture_complete", ",\"samples\":" + total);
            } catch (Throwable error) {
                failure = error;
                ready.countDown();
            } finally {
                if (agc != null) agc.release();
                record.release();
            }
        }
    }
    static String state(AudioTrack track) {
        AudioDeviceInfo device = track.getRoutedDevice();
        return ",\"session\":" + track.getAudioSessionId()
                + ",\"head\":" + track.getPlaybackHeadPosition()
                + ",\"play_state\":" + track.getPlayState()
                + ",\"underruns\":" + track.getUnderrunCount()
                + ",\"routed_type\":" + (device == null ? -1 : device.getType());
    }
    static void trial(AudioManager audio, boolean ring) throws Exception {
        int stream = ring ? AudioManager.STREAM_RING : AudioManager.STREAM_MUSIC;
        String name = ring ? "ring" : "music";
        int original = audio.getStreamVolume(stream);
        int[] indices = ring ? new int[]{4, 5, 6, 7, 6, 5, 4}
                             : new int[]{8, 10, 12, 15, 12, 10, 8};
        if (audio.getStreamMaxVolume(stream) != (ring ? 7 : 15))
            throw new IllegalStateException("Unexpected runtime volume range");
        if (audio.isStreamMute(stream) || audio.getRingerMode() != AudioManager.RINGER_MODE_NORMAL)
            throw new IllegalStateException("Refuse to change a muted or silent stream");
        short[] signal = new short[RATE * 2];
        for (int i = 0; i < RATE; ++i) {
            short value = (short)(4500 * Math.sin(2 * Math.PI * 997 * i / RATE));
            signal[i * 2] = value;
            signal[i * 2 + 1] = value;
        }
        AudioTrack track = new AudioTrack.Builder()
                .setAudioAttributes(new AudioAttributes.Builder().setUsage(ring
                    ? AudioAttributes.USAGE_NOTIFICATION_RINGTONE : AudioAttributes.USAGE_MEDIA)
                    .setContentType(AudioAttributes.CONTENT_TYPE_SONIFICATION).build())
                .setAudioFormat(new AudioFormat.Builder().setSampleRate(RATE)
                    .setChannelMask(AudioFormat.CHANNEL_OUT_STEREO)
                    .setEncoding(AudioFormat.ENCODING_PCM_16BIT).build())
                .setTransferMode(AudioTrack.MODE_STATIC).setBufferSizeInBytes(signal.length * 2).build();
        try {
            if (track.write(signal, 0, signal.length) != signal.length)
                throw new IllegalStateException("Short tone write");
            if (track.setLoopPoints(0, RATE, -1) != AudioTrack.SUCCESS)
                throw new IllegalStateException("Loop setup failed");
            audio.setStreamVolume(stream, indices[0], 0);
            emit("stream_start", ",\"stream\":\"" + name + "\",\"original\":" + original);
            track.play();
            Thread.sleep(300);
            if (track.getPlaybackHeadPosition() == 0 || track.getRoutedDevice() == null
                    || track.getRoutedDevice().getType() != AudioDeviceInfo.TYPE_BUILTIN_SPEAKER)
                throw new IllegalStateException("No actual advancing speaker route");
            for (int step = 0; step < indices.length; ++step) {
                int index = indices[step];
                audio.setStreamVolume(stream, index, 0);
                Thread.sleep(200);
                int actual = audio.getStreamVolume(stream);
                if (actual != index) throw new IllegalStateException("Requested volume was not applied");
                emit("step", ",\"stream\":\"" + name + "\",\"step\":" + step
                        + ",\"index\":" + actual + ",\"framework_db\":"
                        + audio.getStreamVolumeDb(stream, actual, AudioDeviceInfo.TYPE_BUILTIN_SPEAKER)
                        + state(track));
                Thread.sleep(1800);
            }
            track.pause();
            Thread.sleep(200);
            emit("pause", ",\"stream\":\"" + name + "\"" + state(track));
            Thread.sleep(600);
            track.play();
            Thread.sleep(250);
            emit("resume", ",\"stream\":\"" + name + "\"" + state(track));
            Thread.sleep(1000);
            emit("stream_end", ",\"stream\":\"" + name + "\"" + state(track));
            track.stop();
        } finally {
            track.release();
            audio.setStreamVolume(stream, original, 0);
            if (audio.getStreamVolume(stream) != original)
                throw new IllegalStateException("Original volume did not restore");
            emit("restored", ",\"stream\":\"" + name + "\",\"index\":" + original);
        }
    }
    public static void main(String[] args) {
        try {
            if (args.length > 2 || (args.length >= 1 && !args[0].equals("phone-mic")))
                throw new IllegalArgumentException("Only optional phone-mic and diagnostic source accepted");
            int requestedSource = args.length == 2 ? Integer.parseInt(args[1]) : -1;
            if (requestedSource != -1 && requestedSource != 1 && requestedSource != 6
                    && requestedSource != 9 && requestedSource != 10)
                throw new IllegalArgumentException("Unsupported diagnostic source");
            Looper.prepareMainLooper();
            Context context = ActivityThread.systemMain().getSystemContext();
            AudioManager audio = context.getSystemService(AudioManager.class);
            emit("begin", "");
            Capture capture = args.length >= 1 ? new Capture(audio, requestedSource) : null;
            Thread recorder = capture == null ? null : new Thread(capture, "A5GainCapture");
            try {
                if (recorder != null) {
                    recorder.start();
                    if (!capture.ready.await(8, TimeUnit.SECONDS) || capture.failure != null)
                        throw new IllegalStateException("Capture did not become ready", capture.failure);
                }
                trial(audio, false);
                Thread.sleep(600);
                trial(audio, true);
            } finally {
                if (recorder != null) {
                    capture.finish.set(true);
                    recorder.join(5000);
                    if (recorder.isAlive()) throw new IllegalStateException("Capture failed to stop");
                    if (capture.failure != null) throw new IllegalStateException("Capture failed", capture.failure);
                }
            }
            emit("complete", "");
            System.exit(0);
        } catch (Throwable error) {
            error.printStackTrace();
            System.exit(1);
        }
    }
}
