import json, subprocess, sys, os, pathlib
import numpy as np
from scipy.ndimage import median_filter
from scipy import signal
from scipy.io.wavfile import read
from pathlib import Path
# Read from an isolated build tree, leaving the original video and WAV intact.
ROOT = Path(__file__).resolve().parents[1]
fp = Path(sys.argv[1]).resolve() if len(sys.argv)>1 else ROOT/'build/SummerChime.mp4'
os.chdir(ROOT/'build')
Path('tmp').mkdir(exist_ok=True)
count=int(sys.argv[2]) if len(sys.argv)>2 else 300
duration=count/60
w=1920;h=1080
def get(cmd):
 return subprocess.check_output(cmd)
data=json.loads(get(['ffprobe','-hide_banner','-loglevel','error','-print_format','json','-show_format','-show_streams','-show_entries','frame=stream_index,media_type,pts_time,best_effort_timestamp_time,duration_time','-show_frames',str(fp)]))
assert len(data['streams'])==2
v,a=data['streams']
VFR=[q for q in data['frames'] if q['media_type']=='video']
AFR=[q for q in data['frames'] if q['media_type']=='audio']
print('Size',round(int(data['format']['size'])/1e6,2),'MB. Video rate',v['bit_rate'],'bps. Audio rate',a['bit_rate'],'bps')
print('Video',v['codec_name'],v['profile'],v['level'],v['pix_fmt'],v['width'],v['height'],v['color_space'],v['color_primaries'],v['color_transfer'],v['avg_frame_rate'],len(VFR),v['duration'])
print('Audio',a['codec_name'],a['sample_rate'],a['channels'],len(AFR),a['duration'])
assert v['width']==w and v['height']==h and v['profile']=='High'
assert v['level']==42 and v['pix_fmt']=='yuv420p'
assert v['color_primaries']==v['color_space']==v['color_transfer']=='bt709'
assert v['avg_frame_rate']==v['r_frame_rate']=='60/1'
assert a['codec_name']=='aac' and a['sample_rate']=='48000' and int(a['channels'])==2
assert abs(float(data['format']['duration'])-duration)<.00001
assert abs(float(v['duration'])-duration)<.00001
assert abs(float(a['duration'])-duration)<.00001
assert int(v['nb_frames'])==len(VFR)==count
assert all(abs(float(frame['pts_time'])-i/60)<.000001 for i,frame in enumerate(VFR))
assert all(abs(float(frame['pts_time'])-i*1024/48000)<.0001 for i,frame in enumerate(AFR))
fd=fp.read_bytes()
assert 0<fd.find(b'moov')<fd.find(b'mdat')
metrics=[];max_clipped=0
print('The 60 Hz time base is continuous, AAC is synchronized and the MP4 index is at the head.')
# Check every frame against the uncompressed render before delivery. Compare at the 4:2:0 sampling resolution.
pipe=subprocess.Popen(['ffmpeg','-v','error','-xerror','-threads','3','-i',str(fp),'-map','0:v:0','-an','-filter_threads','2','-vf','zscale=matrixin=709:rangein=limited:matrix=gbr:range=full:filter=spline36,format=gbrp,format=rgb24','-c:v','rawvideo','-pix_fmt','rgb24','-f','rawvideo','pipe:1'],stdout=subprocess.PIPE)
prev=None
luma=np.array([.2126,.7152,.0722],dtype='f')
for i in range(count):
 raw=pipe.stdout.read(w*h*3)
 assert len(raw)==w*h*3
 rgb=np.frombuffer(raw,dtype='u1').reshape(h,w,3)
 filename=Path('frames')/f'r{i:04d}.ppm'
 with filename.open('rb') as f:
  assert f.readline().strip()==b'P6'
  assert f.readline().strip()==b'1920 1080'
  assert f.readline().strip()==b'65535'
  p=f.read()
  assert len(p)==w*h*6
  ref=np.frombuffer(p,dtype='>u2').reshape(h,w,3)
 # Vary the sample grid over every frame to cover all offsets.
 ry=i%3
 rx=(i//3)%3
 org=ref[ry::3,rx::3,:].astype('f')*(255/65535)
 out=rgb[ry::3,rx::3,:].astype('f')
 err=org-out
 le=err@luma
 y=rgb[::2,::2,:].astype('f')@luma
 y_mean=float(np.mean(y));y_sd=float(np.std(y))
 assert y_sd>32 and y_sd<80 and y_mean>110 and y_mean<177,(i,y_mean,y_sd)
 dy=np.abs(y-prev) if prev is not None else np.zeros_like(y)
 diff=float(dy.mean())
 assert i==0 or .01<diff<22,(i,diff)
 rgbpsnr=-10*np.log10(np.mean(err**2)/255**2)
 ypsnr=-10*np.log10(np.mean(le**2)/255**2)
 cov=(org@luma).ravel()
 y2=(out@luma).ravel()
 # Global and 8x8 local luminance SSIM at the test grid.
 o=cov.reshape(45,8,80,8).transpose(0,2,1,3).reshape(-1,64)
 a=y2.reshape(45,8,80,8).transpose(0,2,1,3).reshape(-1,64)
 om=o.mean(axis=-1);am=a.mean(axis=-1)
 va=o-om[:,None];vb=a-am[:,None]
 ssim=(2*om*am+6.5025)*(2*np.mean(va*vb,axis=1)+58.5225)/((om*om+am*am+6.5025)*(np.mean(va*va+vb*vb,axis=1)+58.5225))
 cmp=float(np.mean(ssim))
 metrics.append([i,y_mean,y_sd,diff,float((y>252).mean()),float((y<3).mean()),rgbpsnr,ypsnr,cmp,np.mean(np.abs(err))])
 prev=y
assert pipe.stdout.read(1)==b''
assert pipe.wait()==0
a=np.array(metrics)
print('Luma mean, std, between-frame absolute delta, clipped white/black, RGB PSNR, Y PSNR, Y SSIM, mean RGB absolute error')
for fn in (np.min,np.mean,np.max):print(fn.__name__,np.round(fn(a[1:,1:],axis=0),5))
jumps=a[1:,3]-median_filter(a[1:,3],7)
print('Largest motion delta outliers', sorted(enumerate(jumps.tolist(),start=1),key=lambda i:-abs(i[1]))[:6])
print('Max average luma change',np.max(np.abs(np.diff(a[:,1]))))
print('Weakest encoded-frame PSNR',int(a[np.argmin(a[:,7]),0]),'Weakest SSIM',int(a[np.argmin(a[:,8]),0]))
np.savetxt('tmp/'+fp.stem+'-audit.csv',a,fmt='%.6f',delimiter=',')
assert np.min(a[:,7])>36
assert np.min(a[:,8])>.963
assert np.max(a[:,4])<.04
assert np.max(a[:,5])<.02
assert np.max(np.abs(np.diff(a[:,1])))<3
sound=get(['ffmpeg','-v','error','-xerror','-i',str(fp),'-map','0:a','-c:a','pcm_f32le','-ar','48000','-f','f32le','-'])
sample=np.frombuffer(sound,dtype='<f4').reshape(-1,2)[:int(duration*48000)]
assert sample.shape==(int(duration*48000),2)
truepeak=20*np.log10(np.max(np.abs(signal.resample_poly(sample,4,1,axis=0))))
print('Stereo samples, peak dBTP',len(sample),truepeak)
assert truepeak<-1.0 and truepeak>-10
if count==300:
 rate,master=read(ROOT/'score/SummerChime.wav')
 cc=np.corrcoef(master.ravel(),sample.ravel())[0,1]
 lag=np.argmax(signal.correlate(master.mean(axis=1),sample.mean(axis=1),method="fft"))-len(sample)+1
 print('Soundtrack correlation / sample lag',cc,lag)
 assert cc>.999 and abs(lag)<2
 assert np.max(np.abs(sample[-240:]))<.001
print('Check complete.')
