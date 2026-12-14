"""夏浦 | Stereo mini-score, clocked to the camera and wheel positions."""
import math
from pathlib import Path
from functools import lru_cache
import ctypes as C
import numpy as np
import scipy.signal as sig
from scipy.io import wavfile
from scipy.interpolate import CubicSpline
from scipy.ndimage import gaussian_filter1d
F=48000
PRE=1.35
POST=1.65
N=int((PRE+5+POST)*F)
t=np.arange(N)/F-PRE
pi=math.pi;twopi=2*pi
sine=np.sin;cos=np.cos;exp=np.exp
rng=np.random.default_rng(913322)
def silent(n=N):return np.zeros((n,2),'f8')
def mono(x):return x.mean(axis=1) if x.ndim==2 else x
def size(x):return x.shape[0]
def hz(m):return 440*2**((m-69.)/12)
def gain(db):return 10**(db/20)
def dB(x):return 20*np.log10(max(1e-11,x))
def rms(x):return np.sqrt(np.mean(x*x))
def peak(x):return np.max(np.abs(x))
def norm(x):return x/max(rms(x),1e-9)
def unit(x):return x/max(peak(x),1e-9)
def lap(x,level=-22):return unit(x)*gain(level)
def during(x):return x[int(PRE*F):int(PRE*F)+5*F]
def level(x,l):return x*(gain(l)/max(rms(during(x)),1e-10))
def smooth(u):
 u=np.clip(u,0.,1.)
 return u*u*(3-2*u)
def step(a,b,tx=t):return smooth((tx-a)/(b-a))
def gcenter(at,r,tx=t):return np.exp(-((tx-at)/r)**2)
def env(start,end,attack=.06,release=.25,tx=t):return step(start,start+attack,tx)*step(end+release,end,tx)
def curve(data,tx=t):
 x,y=zip(*data)
 return CubicSpline(x,y,bc_type='clamped')(np.clip(tx,min(x),max(x)))
def splay(x,pan=0):
 rad=(np.asarray(pan)*.76+pi*.25)
 return np.column_stack((x*np.cos(rad),x*np.sin(rad)))*1.4142135623730951
def put(to,x,when,vol=1,pan=0):
 i=int((PRE+when)*F+.5)
 b=max(i,0);start=b-i
 e=min(i+len(x),len(to))
 if e<=b:return
 mono=x.ndim==1
 y=x[start:start+e-b]
 if mono and to.ndim==2:y=splay(y,pan)
 to[b:e]+=y*vol
def delay(x,s):
 n=int(F*s+.5)
 if n==0:return x
 a=np.zeros_like(x)
 a[n:]=x[:-n]
 return a
def filt(x,fr,kind='lowpass',order=2):
 sos=sig.butter(order,fr,btype=kind,fs=F,output='sos')
 return sig.sosfilt(sos,x,axis=0)
def lp(x,f,ord=2):return filt(x,f,'lowpass',ord)
def hp(x,f,ord=2):return filt(x,f,'highpass',ord)
def bp(x,f,g,ord=2):return filt(x,[f,g],'bandpass',ord)
def noise(n=N):return rng.normal(size=n)
def colour(low,high,n=N,order=2):return norm(bp(noise(n),low,high,order))
def stereoair(low,high,n=N,cor=.28,order=2):
 a=colour(low,high,n,order)
 b=colour(low,high,n,order)
 return np.column_stack([a,cor*a+np.sqrt(1-cor*cor)*b])
def phase(freq):return np.cumsum(freq)*(twopi/F)
def save(path,x):
 if len(x)==N:x=during(x)
 wavfile.write(str(path)+'.wav',F,x.astype('f'))
 print(f'{path:>16}   rms {dB(rms(x)):.1f} dB, pk {dB(peak(x)):.1f} dB, corr {np.corrcoef(x.T)[0,1]:.2f}')
def read(path):
 rate,x=wavfile.read(str(path)+'.wav')
 assert rate==F
 return x.astype('f8')
def rt_noise(seconds,strength,seed=0,predelay=.018,diffusion=1.0):
 # Spatially decorrelated exponential tails, with frequency-dependent damping.
 r=np.random.default_rng(seed)
 ln=int((seconds+predelay)*F)
 age=np.arange(ln)/F-predelay
 phase=np.maximum(0,age)
 early=np.zeros(ln)
 for i in range(24):
  edge=int((predelay+r.uniform(.003,.092))*F)
  early[edge]+=r.normal()*.112*np.exp(-i*.076)
 res=np.zeros(ln)
 for lo,hi,decay,ratio in [(69,288,.946,.22),(232,2673,1,.48),(1860,5150,.76,.19),(4950,12160,.53,.11)]:
  nu=bp(r.normal(0,1,ln),lo,hi)
  res+=ratio*norm(nu)*np.exp(-6.92*phase/(seconds*decay))
 res*=smooth(age/(.018*diffusion))
 res/=np.sqrt(np.sum(res**2))
 res+=early
 return res*strength
def hall(stereo,seconds,wet=.39,seed=11,predelay=.018):
 out=np.zeros_like(stereo)
 for k in range(2):
  src=stereo[:,k]*.74+stereo[:,1-k]*.26
  out[:,k]=sig.fftconvolve(src,rt_noise(seconds,1,seed+70*k,predelay),mode='full')[:len(src)]
 out=hp(out,153)
 return stereo+out*wet*rms(stereo)/max(rms(out),1e-9)
class Acoustic:
 """Render acoustic instruments one key at a time through FluidSynth for individual hammer envelopes and slopes."""
 def __init__(self):
  lib=C.CDLL('libfluidsynth.so.3')
  v=C.c_void_p;i=C.c_int;d=C.c_double;b=C.c_char_p
  def fun(name,ret,*params):
   x=getattr(lib,name);x.restype=ret;x.argtypes=list(params)
   return x
  self.lib=lib
  self.config=fun('new_fluid_settings',v)()
  opt=fun('fluid_settings_setnum',i,v,b,d)
  integer=fun('fluid_settings_setint',i,v,b,i)
  opt(self.config,b'synth.sample-rate',F);opt(self.config,b'synth.gain',.82)
  integer(self.config,b'synth.reverb.active',0);integer(self.config,b'synth.chorus.active',0)
  self.eng=fun('new_fluid_synth',v,v)(self.config)
  self.load=fun('fluid_synth_sfload',i,v,b,i)
  self.bank=self.load(self.eng,b'/usr/share/sounds/sf2/TimGM6mb.sf2',1)
  if self.bank<0:raise RuntimeError('No piano')
  self.prog=fun('fluid_synth_program_select',i,v,i,i,i,i)
  self.on=fun('fluid_synth_noteon',i,v,i,i,i)
  self.off=fun('fluid_synth_noteoff',i,v,i,i)
  self.play=fun('fluid_synth_write_float',i,v,i,v,i,i,v,i,i)
  self.halt=fun('fluid_synth_all_sounds_off',i,v,i)
  self.release=fun('delete_fluid_synth',None,v)
  self.deconfigure=fun('delete_fluid_settings',None,v)
  self.interp=fun('fluid_synth_set_interp_method',i,v,i,i)
  self.interp(self.eng,-1,7)
 def __del__(self):
  self.release(self.eng);self.deconfigure(self.config)
 def part(self,n):
  out=np.zeros((n,2),dtype=np.float32)
  self.play(self.eng,n,out.ctypes.data,0,2,out.ctypes.data,1,2)
  return out.astype('f8')
 @lru_cache(144)
 def note(self,note,vel=71,inst=0):
  self.halt(self.eng,0)
  self.part(256)
  self.prog(self.eng,0,self.bank,0,inst)
  self.on(self.eng,0,note,vel)
  sample=self.part(4*F)
  self.off(self.eng,0,note)
  self.halt(self.eng,0)
  return mono(sample)
