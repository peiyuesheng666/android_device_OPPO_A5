// SPDX-License-Identifier: Apache-2.0
// Keep one speaker AudioTrack playing while alternating the real input sources.
import android.app.ActivityThread;
import android.content.Context;
import android.media.AudioAttributes;
import android.media.AudioDeviceInfo;
import android.media.AudioFormat;
import android.media.AudioManager;
import android.media.AudioRecord;
import android.media.AudioTrack;
import android.os.Looper;
import android.os.SystemClock;
import java.io.FileOutputStream;

public final class A5InputSwitchProbe {
    static final int RATE = 48000;
    static boolean inputFirst = false;
    static int[] sources = {1,6};
    static void emit(String event, String fields) {
        System.out.println("A5_INPUT {\"event\":\""+event+"\",\"elapsed_ns\":"
                +SystemClock.elapsedRealtimeNanos()+fields+"}");
        System.out.flush();
    }
    static String state(AudioTrack track) {
        AudioDeviceInfo routed=track.getRoutedDevice();
        return ",\"session\":"+track.getAudioSessionId()+",\"head\":"+track.getPlaybackHeadPosition()
                +",\"play_state\":"+track.getPlayState()+",\"underruns\":"+track.getUnderrunCount()
                +",\"routed_type\":"+(routed==null?-1:routed.getType());
    }
    static void trial(AudioManager audio, boolean ring) throws Exception {
        String stream=ring?"ring":"music";
        int streamId=ring?AudioManager.STREAM_RING:AudioManager.STREAM_MUSIC;
        if (audio.isStreamMute(streamId) || audio.getRingerMode()!=AudioManager.RINGER_MODE_NORMAL)
            throw new IllegalStateException("Muted stream; no state override");
        short[] tone=new short[RATE*2];
        for (int n=0;n<RATE;n++) {
            short value=(short)(4500*Math.sin(2*Math.PI*997*n/RATE));
            tone[2*n]=value; tone[2*n+1]=value;
        }
        AudioTrack track=new AudioTrack.Builder().setAudioAttributes(new AudioAttributes.Builder()
            .setUsage(ring?AudioAttributes.USAGE_NOTIFICATION_RINGTONE:AudioAttributes.USAGE_MEDIA)
            .setContentType(AudioAttributes.CONTENT_TYPE_SONIFICATION).build())
            .setAudioFormat(new AudioFormat.Builder().setSampleRate(RATE)
                .setChannelMask(AudioFormat.CHANNEL_OUT_STEREO).setEncoding(AudioFormat.ENCODING_PCM_16BIT).build())
            .setTransferMode(AudioTrack.MODE_STATIC).setBufferSizeInBytes(tone.length*2).build();
        try {
            if (track.write(tone,0,tone.length)!=tone.length || track.setLoopPoints(0,RATE,-1)!=AudioTrack.SUCCESS)
                throw new IllegalStateException("Signal initialization failed");
            if (!inputFirst) {track.play(); Thread.sleep(400);}
            if (!inputFirst && (track.getPlaybackHeadPosition()==0 || track.getRoutedDevice()==null
                    || track.getRoutedDevice().getType()!=AudioDeviceInfo.TYPE_BUILTIN_SPEAKER)
                ) throw new IllegalStateException("No real speaker route");
            if (!inputFirst) emit("stream_start",",\"stream\":\""+stream+"\",\"index\":"+audio.getStreamVolume(streamId)+state(track));
            for (int block=0;block<4;block++) {
                int source=sources[block%2];
                String fields=",\"stream\":\""+stream+"\",\"block\":"+block+",\"source\":"+source;
                AudioRecord record=new AudioRecord(source,RATE,AudioFormat.CHANNEL_IN_MONO,
                    AudioFormat.ENCODING_PCM_16BIT,Math.max(RATE*2,AudioRecord.getMinBufferSize(RATE,
                        AudioFormat.CHANNEL_IN_MONO,AudioFormat.ENCODING_PCM_16BIT)));
                try (FileOutputStream file=new FileOutputStream("/dev/a5-gain-resume98/"+stream+"-"+block+".pcm")) {
                    if (record.getState()!=AudioRecord.STATE_INITIALIZED) throw new IllegalStateException("Input init failed");
                    record.startRecording();
                    int count=0; boolean announced=false; short[] buffer=new short[4800];
                    long deadline=SystemClock.elapsedRealtime()+6000;
                    while (count<RATE*3) {
                        if (SystemClock.elapsedRealtime()>deadline) throw new IllegalStateException("Bounded input deadline");
                        int n=record.read(buffer,0,Math.min(buffer.length,RATE*3-count),AudioRecord.READ_NON_BLOCKING);
                        if (n<0) throw new IllegalStateException("Input error="+n);
                        if (n==0) {Thread.sleep(5);continue;}
                        byte[] pcm=new byte[n*2];
                        for(int i=0;i<n;i++) {pcm[2*i]=(byte)buffer[i];pcm[2*i+1]=(byte)(buffer[i]>>8);}
                        file.write(pcm);count+=n;
                        if(!announced && count>=RATE/2) {
                            if(inputFirst && block==0) {
                                track.play();Thread.sleep(400);
                                if(track.getPlaybackHeadPosition()==0 || track.getRoutedDevice()==null
                                        || track.getRoutedDevice().getType()!=AudioDeviceInfo.TYPE_BUILTIN_SPEAKER)
                                    throw new IllegalStateException("No actual speaker after input start");
                                emit("stream_start",",\"stream\":\""+stream+"\",\"index\":"+audio.getStreamVolume(streamId)+state(track));
                            }
                            emit("block_ready",fields+",\"samples\":"+count+state(track));announced=true;
                        }
                    }
                    emit("block_complete",fields+",\"samples\":"+count+",\"actual_source\":"+record.getAudioSource()+state(track));
                } finally {
                    try {if(record.getRecordingState()==AudioRecord.RECORDSTATE_RECORDING)record.stop();}
                    finally {record.release();}
                }
            }
            emit("stream_end",",\"stream\":\""+stream+"\""+state(track));
        } finally {track.stop();track.release();}
    }
    public static void main(String[] args) {
        try {
            for(String arg:args) {
                if(arg.equals("input-first")) inputFirst=true;
                else if(arg.matches("[169],[169]")) {
                    sources=new int[]{Integer.parseInt(arg.substring(0,1)),Integer.parseInt(arg.substring(2,3))};
                    if(sources[0]==sources[1]) throw new IllegalArgumentException("Distinct sources required");
                } else throw new IllegalArgumentException("Invalid diagnostic argument");
            }
            Looper.prepareMainLooper();Context context=ActivityThread.systemMain().getSystemContext();
            AudioManager audio=context.getSystemService(AudioManager.class);
            trial(audio,false);Thread.sleep(600);trial(audio,true);emit("complete","");System.exit(0);
        } catch(Throwable error) {error.printStackTrace();System.exit(1);}
    }
}
