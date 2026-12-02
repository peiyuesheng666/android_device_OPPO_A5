// SPDX-License-Identifier: Apache-2.0
// Bounded real default-ringtone regression; diagnostic recording lives in /dev.
import android.app.ActivityThread;
import android.content.Context;
import android.media.AudioAttributes;
import android.media.AudioManager;
import android.media.AudioTrack;
import android.media.AudioFormat;
import android.media.Ringtone;
import android.media.RingtoneManager;
import android.net.Uri;
import android.os.Looper;
import java.util.concurrent.TimeUnit;

public final class A5RingtoneProbe {
    public static void main(String[] args) {
        A5GainProbe.Capture capture = null;
        Thread recorder = null;
        Ringtone ringtone = null;
        AudioTrack tone = null;
        try {
            boolean compare = args.length == 2 && args[1].equals("compare");
            if ((args.length != 1 && !compare) || !args[0].startsWith("content://"))
                throw new IllegalArgumentException("Actual selected ringtone URI required");
            Looper.prepareMainLooper();
            Context context = ActivityThread.systemMain().getSystemContext();
            AudioManager audio = context.getSystemService(AudioManager.class);
            if (audio.getRingerMode() != AudioManager.RINGER_MODE_NORMAL
                    || audio.isStreamMute(AudioManager.STREAM_RING)
                    || audio.getStreamVolume(AudioManager.STREAM_RING) == 0)
                throw new IllegalStateException("Existing ringtone state is silent");
            Uri actual = Uri.parse(args[0]);
            A5GainProbe.emit("ring_initialized", ",\"actual_uri\":\"" + actual
                    + "\",\"volume_index\":" + audio.getStreamVolume(AudioManager.STREAM_RING));
            ringtone = RingtoneManager.getRingtone(context, actual);
            if (ringtone == null) throw new IllegalStateException("No framework ringtone object");
            ringtone.setAudioAttributes(new AudioAttributes.Builder()
                    .setUsage(AudioAttributes.USAGE_NOTIFICATION_RINGTONE)
                    .setContentType(AudioAttributes.CONTENT_TYPE_SONIFICATION).build());
            ringtone.setLooping(true);
            if (compare) {
                short[] signal = new short[A5GainProbe.RATE*2];
                for(int n=0;n<A5GainProbe.RATE;n++) {
                    short v=(short)(4500*Math.sin(2*Math.PI*997*n/A5GainProbe.RATE));
                    signal[2*n]=v;signal[2*n+1]=v;
                }
                tone=new AudioTrack.Builder().setAudioAttributes(new AudioAttributes.Builder()
                    .setUsage(AudioAttributes.USAGE_MEDIA).setContentType(AudioAttributes.CONTENT_TYPE_SONIFICATION).build())
                    .setAudioFormat(new AudioFormat.Builder().setSampleRate(A5GainProbe.RATE)
                        .setChannelMask(AudioFormat.CHANNEL_OUT_STEREO).setEncoding(AudioFormat.ENCODING_PCM_16BIT).build())
                    .setTransferMode(AudioTrack.MODE_STATIC).setBufferSizeInBytes(signal.length*2).build();
                if(tone.write(signal,0,signal.length)!=signal.length)
                    throw new IllegalStateException("Tone initialization failed");
            }
            capture = compare ? new A5GainProbe.Capture(audio,9) : new A5GainProbe.Capture(audio);
            recorder = new Thread(capture, "A5RingtoneCapture");
            recorder.start();
            if (!capture.ready.await(8, TimeUnit.SECONDS) || capture.failure != null)
                throw new IllegalStateException("Capture not ready", capture.failure);
            Thread.sleep(800);
            for (int cycle = 0; cycle < (compare?4:3); ++cycle) {
                boolean toneCycle=compare && cycle%2==1;
                String kind=",\"playback_kind\":\""+(toneCycle?"media-tone":"system-ringtone")+"\"";
                A5GainProbe.emit("ring_play_call", ",\"cycle\":" + cycle);
                if(toneCycle) {
                    // AudioTrack.stop() clears static loop state. Re-arm every run.
                    if(tone.reloadStaticData()!=AudioTrack.SUCCESS
                            || tone.setLoopPoints(0,A5GainProbe.RATE,-1)!=AudioTrack.SUCCESS)
                        throw new IllegalStateException("Tone loop reset failed");
                    tone.play();
                } else ringtone.play();
                boolean playing = false;
                for (int poll = 0; poll < 20; ++poll) {
                    Thread.sleep(200);
                    playing = toneCycle ? tone.getPlaybackHeadPosition()>0 && tone.getRoutedDevice()!=null
                        && tone.getRoutedDevice().getType()==android.media.AudioDeviceInfo.TYPE_BUILTIN_SPEAKER
                        : ringtone.isPlaying();
                    if (playing) break;
                }
                A5GainProbe.emit("ring_ready", ",\"cycle\":" + cycle + ",\"is_playing\":" + playing+kind);
                if (!playing) throw new IllegalStateException("Framework ringtone is not playing");
                long lastHead=toneCycle?Integer.toUnsignedLong(tone.getPlaybackHeadPosition()):0;
                for(int second=1;second<=6;second++) {
                    Thread.sleep(1000);
                    if(toneCycle) {
                        long head=Integer.toUnsignedLong(tone.getPlaybackHeadPosition());
                        long advance=(head-lastHead)&0xffffffffL;
                        A5GainProbe.emit("tone_progress", ",\"cycle\":"+cycle+",\"second\":"+second
                                +",\"head\":"+head+",\"advance\":"+advance);
                        if(advance<A5GainProbe.RATE/2
                                || tone.getPlayState()!=AudioTrack.PLAYSTATE_PLAYING)
                            throw new IllegalStateException("Tone stopped advancing");
                        lastHead=head;
                    }
                }
                if(toneCycle)tone.stop();else ringtone.stop();
                for (int poll = 0; poll < 10; ++poll) {
                    Thread.sleep(100);
                    playing = toneCycle ? tone.getPlayState()==AudioTrack.PLAYSTATE_PLAYING : ringtone.isPlaying();
                    if (!playing) break;
                }
                A5GainProbe.emit("ring_stopped", ",\"cycle\":" + cycle + ",\"is_playing\":" + playing+kind);
                if (playing) throw new IllegalStateException("Framework ringtone did not stop");
                Thread.sleep(800);
            }
            ringtone.stop(); ringtone = null;
            if(tone!=null){tone.release();tone=null;}
            capture.finish.set(true);recorder.join(5000);
            if (recorder.isAlive() || capture.failure != null)
                throw new IllegalStateException("Capture not complete", capture.failure);
            recorder = null;
            A5GainProbe.emit("complete", "");
            System.exit(0);
        } catch (Throwable failure) {
            failure.printStackTrace();
            if (ringtone != null) ringtone.stop();
            if (tone != null) {tone.stop();tone.release();}
            if (capture != null) capture.finish.set(true);
            if (recorder != null) {
                try { recorder.join(5000); } catch (InterruptedException ignored) { }
            }
            System.exit(1);
        }
    }
}
