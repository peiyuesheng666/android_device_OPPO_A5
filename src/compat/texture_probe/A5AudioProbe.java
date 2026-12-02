// SPDX-License-Identifier: Apache-2.0
// Short diagnostic signals only. Recording is confined to /dev tmpfs.
import android.app.ActivityThread;
import android.media.AudioAttributes;
import android.media.AudioFormat;
import android.media.AudioRecord;
import android.media.AudioTrack;
import android.media.MediaRecorder;
import android.os.Looper;
import android.os.SystemClock;
import java.io.FileOutputStream;
import java.util.concurrent.CountDownLatch;
import java.util.concurrent.TimeUnit;
import java.util.concurrent.atomic.AtomicBoolean;
import java.util.concurrent.atomic.AtomicReference;

public final class A5AudioProbe {
    static final int RATE = 48000;
    static final int SECONDS = 5;
    static int captureSource = MediaRecorder.AudioSource.MIC;
    public static void main(String[] args) throws Exception {
        try { run(args); }
        catch (Throwable error) { error.printStackTrace(); System.exit(1); }
    }
    static void run(String[] args) throws Exception {
        Looper.prepareMainLooper();
        ActivityThread.systemMain();
        if (args.length == 2 && args[1].equals("voice-recognition"))
            captureSource = MediaRecorder.AudioSource.VOICE_RECOGNITION;
        else if (args.length != 1) throw new IllegalArgumentException("mode [voice-recognition] required");
        if (args[0].equals("loopback") || args[0].equals("loopback-ring")
                || args[0].equals("loopback-pause") || args[0].equals("loopback-ring-pause")) {
            loopback(args[0].startsWith("loopback-ring"), args[0].endsWith("-pause"));
        } else if (args[0].equals("play") || args[0].equals("play-ring")) {
            short[] signal = new short[RATE * SECONDS * 2];
            for (int n = 0; n < RATE * SECONDS; ++n) {
                double t = n / (double) RATE;
                double frequency = ((int) t % 3 == 0) ? 997 : (((int) t % 3 == 1) ? 1499 : 1999);
                double envelope = Math.min(1, (t % 1) * 30) * Math.min(1, (1 - t % 1) * 30);
                short sample = (short) (4500 * envelope * Math.sin(2 * Math.PI * frequency * t));
                signal[n * 2] = sample; signal[n * 2 + 1] = sample;
            }
            AudioTrack track = new AudioTrack.Builder()
                .setAudioAttributes(new AudioAttributes.Builder().setUsage(args[0].equals("play-ring")
                    ? AudioAttributes.USAGE_NOTIFICATION_RINGTONE : AudioAttributes.USAGE_MEDIA)
                    .setContentType(AudioAttributes.CONTENT_TYPE_SONIFICATION).build())
                .setAudioFormat(new AudioFormat.Builder().setSampleRate(RATE)
                    .setChannelMask(AudioFormat.CHANNEL_OUT_STEREO)
                    .setEncoding(AudioFormat.ENCODING_PCM_16BIT).build())
                .setTransferMode(AudioTrack.MODE_STATIC).setBufferSizeInBytes(signal.length * 2).build();
            try {
                int written = track.write(signal, 0, signal.length);
                System.out.println("AudioTrack write=" + written + " session=" + track.getAudioSessionId());
                if (written != signal.length) throw new IllegalStateException("Incomplete write");
                if (track.getState() != AudioTrack.STATE_INITIALIZED) throw new IllegalStateException("Track uninitialized after write");
                track.play(); Thread.sleep(SECONDS * 1000 + 500);
                System.out.println("playback_head=" + track.getPlaybackHeadPosition()
                    + " underruns=" + track.getUnderrunCount() + " routed=" + track.getRoutedDevice());
                track.stop();
            } finally { track.release(); }
        } else if (args[0].equals("record")) {
            int bytes = Math.max(AudioRecord.getMinBufferSize(RATE, AudioFormat.CHANNEL_IN_MONO,
                AudioFormat.ENCODING_PCM_16BIT), RATE * 2);
            AudioRecord record = new AudioRecord(captureSource, RATE,
                AudioFormat.CHANNEL_IN_MONO, AudioFormat.ENCODING_PCM_16BIT, bytes);
            try {
                if (record.getState() != AudioRecord.STATE_INITIALIZED) throw new IllegalStateException("Recorder uninitialized");
                short[] buffer = new short[4800]; int total = 0; long energy = 0;
                record.startRecording();
                try (FileOutputStream f = new FileOutputStream("/dev/a5-audio-probe.pcm")) {
                    while (total < RATE * SECONDS) {
                        int n = record.read(buffer, 0, Math.min(buffer.length, RATE * SECONDS - total));
                        if (n <= 0) throw new IllegalStateException("Record read=" + n);
                        byte[] pcm = new byte[n * 2];
                        for (int i = 0; i < n; ++i) {
                            pcm[i * 2] = (byte) buffer[i]; pcm[i * 2 + 1] = (byte) (buffer[i] >> 8);
                            energy += (long) buffer[i] * buffer[i];
                        }
                        f.write(pcm); total += n;
                    }
                }
                System.out.println("recorded_samples=" + total + " rms=" + Math.sqrt(energy / (double) total)
                    + " routed=" + record.getRoutedDevice());
                record.stop();
            } finally { record.release(); }
        } else { throw new IllegalArgumentException("Unknown mode"); }
        System.exit(0);
    }

    static synchronized void event(String name, String fields) {
        System.out.println("A5_DIAG {\"event\":\"" + name + "\",\"elapsed_ms\":"
            + SystemClock.elapsedRealtime() + ",\"elapsed_ns\":"
            + SystemClock.elapsedRealtimeNanos() + fields + "}");
        System.out.flush();
    }

    // A single JVM removes independent app_process startup time from the acoustic window.
    // The signal and Android usage are identical to the legacy play/play-ring modes.
    static String trackFields(AudioTrack track) {
        android.media.AudioDeviceInfo routed = track.getRoutedDevice();
        return ",\"playback_head\":" + track.getPlaybackHeadPosition()
            + ",\"audio_session\":" + track.getAudioSessionId()
            + ",\"play_state\":" + track.getPlayState()
            + ",\"underruns\":" + track.getUnderrunCount()
            + ",\"routed_type\":" + (routed == null ? -1 : routed.getType())
            + ",\"routed_id\":" + (routed == null ? -1 : routed.getId());
    }

    static void loopback(boolean ring, boolean pauseResume) throws Exception {
        short[] signal = new short[RATE * SECONDS * 2];
        for (int n = 0; n < RATE * SECONDS; ++n) {
            double t = n / (double) RATE;
            double frequency = ((int) t % 3 == 0) ? 997 : (((int) t % 3 == 1) ? 1499 : 1999);
            double envelope = Math.min(1, (t % 1) * 30) * Math.min(1, (1 - t % 1) * 30);
            short sample = (short) (4500 * envelope * Math.sin(2 * Math.PI * frequency * t));
            signal[n * 2] = sample; signal[n * 2 + 1] = sample;
        }
        AudioTrack track = new AudioTrack.Builder()
            .setAudioAttributes(new AudioAttributes.Builder().setUsage(ring
                ? AudioAttributes.USAGE_NOTIFICATION_RINGTONE : AudioAttributes.USAGE_MEDIA)
                .setContentType(AudioAttributes.CONTENT_TYPE_SONIFICATION).build())
            .setAudioFormat(new AudioFormat.Builder().setSampleRate(RATE)
                .setChannelMask(AudioFormat.CHANNEL_OUT_STEREO)
                .setEncoding(AudioFormat.ENCODING_PCM_16BIT).build())
            .setTransferMode(AudioTrack.MODE_STATIC).setBufferSizeInBytes(signal.length * 2).build();
        AudioRecord record = new AudioRecord(captureSource, RATE,
            AudioFormat.CHANNEL_IN_MONO, AudioFormat.ENCODING_PCM_16BIT,
            Math.max(AudioRecord.getMinBufferSize(RATE, AudioFormat.CHANNEL_IN_MONO,
                AudioFormat.ENCODING_PCM_16BIT), RATE * 2));
        AtomicBoolean finish = new AtomicBoolean(false);
        AtomicReference<Throwable> failure = new AtomicReference<>();
        CountDownLatch preRoll = new CountDownLatch(1);
        Thread capture = new Thread(() -> {
            int total = 0; long energy = 0;
            try (FileOutputStream f = new FileOutputStream("/dev/a5-audio-probe.pcm")) {
                record.startRecording();
                if (record.getRecordingState() != AudioRecord.RECORDSTATE_RECORDING)
                    throw new IllegalStateException("Recorder did not start");
                event("record_started", ",\"source\":" + record.getAudioSource());
                short[] buffer = new short[4800];
                while (!finish.get()) {
                    if (total >= RATE * 15) throw new IllegalStateException("Capture exceeded 15 seconds");
                    int n = record.read(buffer, 0, buffer.length);
                    if (n <= 0) throw new IllegalStateException("Record read=" + n);
                    byte[] pcm = new byte[n * 2];
                    for (int i = 0; i < n; ++i) {
                        pcm[i * 2] = (byte) buffer[i]; pcm[i * 2 + 1] = (byte) (buffer[i] >> 8);
                        energy += (long) buffer[i] * buffer[i];
                    }
                    f.write(pcm); total += n;
                    if (total >= RATE / 2 && preRoll.getCount() != 0) {
                        event("record_ready", ",\"captured_samples\":" + total);
                        preRoll.countDown();
                    }
                }
                event("record_complete", ",\"captured_samples\":" + total);
                System.out.println("recorded_samples=" + total + " rms="
                    + Math.sqrt(energy / (double) total) + " routed=" + record.getRoutedDevice());
            } catch (Throwable error) {
                failure.set(error); preRoll.countDown();
            }
        }, "A5 diagnostic capture");
        try {
            if (record.getState() != AudioRecord.STATE_INITIALIZED)
                throw new IllegalStateException("Recorder initialization failed");
            int written = track.write(signal, 0, signal.length);
            if (written != signal.length) throw new IllegalStateException("Incomplete write=" + written);
            if (track.getState() != AudioTrack.STATE_INITIALIZED)
                throw new IllegalStateException("Track uninitialized after static data write");
            System.out.println("AudioTrack write=" + written + " session=" + track.getAudioSessionId());
            event("initialized", ",\"usage\":\"" + (ring ? "ring" : "media")
                + "\",\"pause_resume\":" + pauseResume + trackFields(track));
            capture.start();
            if (!preRoll.await(10, TimeUnit.SECONDS)) throw new IllegalStateException("Record readiness timed out");
            if (failure.get() != null) throw new IllegalStateException("Capture failed", failure.get());
            event("play_call", trackFields(track));
            track.play();
            long deadline = SystemClock.elapsedRealtime() + 3000;
            while (track.getPlaybackHeadPosition() == 0 && SystemClock.elapsedRealtime() < deadline)
                Thread.sleep(10);
            if (track.getPlaybackHeadPosition() == 0) throw new IllegalStateException("Playback head did not advance");
            event("play_ready", trackFields(track));
            if (pauseResume) {
                deadline = SystemClock.elapsedRealtime() + 4000;
                while (track.getPlaybackHeadPosition() < RATE * 2
                        && SystemClock.elapsedRealtime() < deadline) Thread.sleep(10);
                int beforePause = track.getPlaybackHeadPosition();
                if (beforePause < RATE * 2 || beforePause >= RATE * SECONDS)
                    throw new IllegalStateException("Invalid pause point=" + beforePause);
                event("pause_call", trackFields(track));
                track.pause();
                // Let a returned pause settle before checking that the same track stays paused.
                Thread.sleep(200);
                int pausedHead = track.getPlaybackHeadPosition();
                if (track.getPlayState() != AudioTrack.PLAYSTATE_PAUSED)
                    throw new IllegalStateException("Track did not enter paused state");
                event("pause_ready", trackFields(track));
                Thread.sleep(1300);
                if (track.getPlaybackHeadPosition() != pausedHead)
                    throw new IllegalStateException("Playback head advanced during settled pause");
                event("pause_complete", trackFields(track));
                event("resume_call", trackFields(track));
                track.play();
                deadline = SystemClock.elapsedRealtime() + 3000;
                while (track.getPlaybackHeadPosition() <= pausedHead
                        && SystemClock.elapsedRealtime() < deadline) Thread.sleep(10);
                if (track.getPlaybackHeadPosition() <= pausedHead)
                    throw new IllegalStateException("Playback head did not advance after resume");
                event("resume_ready", trackFields(track));
            }
            // Host snapshots begin only after play_ready. Keep capture through complete playback.
            long remainingFrames = Math.max(0, RATE * SECONDS - track.getPlaybackHeadPosition());
            deadline = SystemClock.elapsedRealtime() + remainingFrames * 1000 / RATE + 3000;
            while (track.getPlaybackHeadPosition() < RATE * SECONDS
                    && SystemClock.elapsedRealtime() < deadline) Thread.sleep(10);
            int head = track.getPlaybackHeadPosition();
            event("play_complete", trackFields(track));
            System.out.println("playback_head=" + head + " underruns=" + track.getUnderrunCount()
                + " routed=" + track.getRoutedDevice());
            if (head < RATE * SECONDS) throw new IllegalStateException("Incomplete playback=" + head);
            track.stop();
            Thread.sleep(500);
            finish.set(true);
            capture.join(5000);
            if (capture.isAlive()) throw new IllegalStateException("Capture stop timed out");
            if (failure.get() != null) throw new IllegalStateException("Capture failed", failure.get());
        } finally {
            finish.set(true);
            try { record.stop(); } catch (IllegalStateException ignored) { }
            if (capture.isAlive()) capture.join(5000);
            record.release();
            track.release();
        }
    }
}
