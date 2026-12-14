from studio import *
from scipy.ndimage import maximum_filter1d, uniform_filter1d
import sys
# Subtle stereo bus compression followed by a linked peak guard.
def dynamics(x,threshold=-22.8,ratio=1.65):
 p=np.mean(x*x,axis=1)
 env=np.maximum(0,uniform_filter1d(p,int(.119*F)))
 rms=10*np.log10(np.clip(env,1e-12,None))
 red=np.maximum(0,rms-threshold)*(1-1/ratio)
 red=uniform_filter1d(uniform_filter1d(red,4031),3421)
 return x*gain(-red[:,None])
def limit(x,cap=-1.46):
 pk=np.amax(abs(x),axis=1)
 pot=maximum_filter1d(pk,1651)
 reduction=np.minimum(1,gain(cap)/np.maximum(1e-7,pot))
 sm=uniform_filter1d(uniform_filter1d(reduction,810),586)
 return x*sm[:,None]
def mix(mid='draft'):
 q={stem:read(stem) for stem in ['chimes','keys','strings','airkeys','air','train','drops','birds']}
 x=np.arange(F*5)/F
 soundtrack=q['keys']+q['strings']*gain(1.9)+q['airkeys']*gain(1.9)
 fx=q['chimes']*gain(-.73)+q['drops']*gain(-1.05)+q['train']*gain(.64)+q['birds']*gain(.28)+q['air']*gain(.11)
 # Allow the sound of the veranda to establish the space first.
 soundtrack*=step(.101,.63,x)[:,None]
 soundtrack*=step(5.008,4.55,x)[:,None]
 fx*=step(.0,.042,x)[:,None]*step(5.0,4.69,x)[:,None]
 full=soundtrack+fx
 out=hp(full,39,2)
 out=dynamics(out)
 out=limit(out*gain(4.53))
 save(mid,out)
 print('Downmix change',dB(rms(mono(out))/rms(out)))
 print('True peak estimate',dB(peak(sig.resample_poly(out,4,1,axis=0))))
 for n in range(0,5*F,F//4):
  print(f'{n/F:4.2f}', ' '.join(f'{dB(rms(y[n:n+F//4])):5.1f}' for y in [soundtrack,fx,full,out]),f'pk {dB(peak(out[n:n+F//4])):5.1f}')
if __name__=='__main__':mix(sys.argv[1] if len(sys.argv)>1 else 'draft')
