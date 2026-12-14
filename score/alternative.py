from studio import *
from music import piano, player
from mix import limit,dynamics
src=Acoustic()
T=np.arange(5*F)/F
def felt(m,vel,length):
 k=piano(src,m,vel,length)
 age=np.arange(len(k))/F
 k=lp(k,3280,1)*(.74+.26*np.exp(-age/.066))[:,None]
 # Early reflections and una corda sympathetic tail.
 k0=lp(k,1560,2)
 w=step(0,.16,age)*step(length+1.13,length-.11,age)
 q=k+.24*k0*w[:,None]+.12*delay(k0[:,::-1],.103)+.136*delay(k[:,::-1],.0428)
 return q
def bkeys():
 notes=[
  (.704,43,57,1.489),(.727,50,44,1.33),(.764,62,48,1.241),(.793,69,62,.76),
  (1.356,71,71,.96),(1.795,74,54,.57),
  (1.957,42,66,1.151),(1.993,49,55,.959),(2.039,57,58,1.052),(2.101,62,52,.847),(2.145,66,47,.694),(2.197,78,77,1.22),
  (2.778,76,55,1.011),
  (3.095,45,53,.59),(3.147,59,42,.623),(3.192,62,51,.358),(3.273,69,48,.569),
  (3.717,38,68,1.71),(3.751,45,59,1.59),(3.790,54,62,1.68),(3.831,64,46,1.66),
  (3.855,74,68,1.61),(4.263,81,35,.93)
 ]
 out=silent()
 for o,m,v,d in notes:put(out,felt(m,v,d),o,.67 if m<63 else .94)
 return hall(hp(out,47),2.8,.87,2176,.021)
def layer():
 out=silent()
 for start,end,vel,n,aa,rr in [
  (-.3,1.49,.30,50,1.654,.92),(-.13,1.44,.337,55,1.389,.97),(.043,1.41,.315,59,1.313,.887),(.395,1.876,.256,66,1.231,.958),
  (.31,1.77,.19,62,1.28,.7),(.639,2.127,.25,69,.916,.963),
  (1.315,2.956,.684,42,.98,.74),(1.339,3.017,.414,54,.905,.834),(1.256,2.988,.41,57,1.011,.941),(1.522,2.906,.52,62,.886,.794),
  (1.353,3.247,.398,69,1.166,.831),(1.941,2.696,.21,78,.582,.683),(2.481,3.479,.221,76,.507,.629),
  (2.704,3.57,.486,45,.538,.493),(2.611,3.57,.218,59,.613,.574),(2.714,3.53,.169,61,.66,.4),
  (3.319,4.266,.611,38,.541,.964),(3.31,4.467,.455,50,.568,1.035),(3.218,4.264,.35,57,.736,.957),
  (3.312,4.431,.363,62,.596,.812),(3.251,4.387,.385,66,.634,1.101),(3.113,4.243,.285,69,.681,.989),(3.44,4.136,.192,74,.555,.831)]:
  duration=end-start+rr
  x=np.arange(int(F*duration))/F
  group=silent(len(x))
  for k in range(6):group+=player(hz(n),rng.uniform(-.91,.91),duration,rng.uniform(2.33,5.16),rng.uniform(.024,.43),rng.uniform(.2,.62))
  w=env(0,end-start,aa,rr,x)
  put(out,norm(group)*w[:,None],start,vel)
 return hall(lp(hp(out,52),4073),2.77,.99,712,.031)
def airy():
 w=silent()
 for start,key,amp in [(1.484,66,.091),(1.664,69,.184),(1.764,74,.24),(1.823,78,.17),(1.922,81,.166),(1.992,85,.13),(2.077,86,.17),(2.163,90,.23),(2.257,93,.16),(3.813,88,.21),(4.012,90,.116),(4.292,93,.15)]:
  x=np.arange(F*2)/F
  ph=x*twopi*hz(key)
  sound=(sine(ph)+.16*sine(2.004*ph)+.25*sine(1.00164*ph))*exp(-x/.437)*(1-exp(-x/.061))
  put(w,sound,start,amp,rng.uniform(-.69,.69))
 return hall(w,2.81,1.53,379)
def mix_b(p='b'):
 keys,orchestra,air=[read(stem) for stem in ('felt','orchestra','aura')]
 ambience=read('air')
 train=read('train')
 chimes=read('chimes')
 aux=read('drops')*gain(-2.7)+read('birds')*gain(-1.86)
 music=(keys+orchestra+air)*step(.13,.61,T)[:,None]*step(5.006,4.49,T)[:,None]
 world=ambience*gain(-1.27)+train*gain(-.47)+aux+chimes*gain(-2.34)
 world*=step(0,.054,T)[:,None]*step(4.999,4.671,T)[:,None]
 sound=music+world
 sound=hp(sound,38,2)
 sound=dynamics(sound,-24.3,1.61)
 sound=limit(sound*gain(5.51))
 save(p,sound)
if __name__=='__main__':
 save('felt',level(bkeys(),-24.66))
 save('orchestra',level(layer(),-27.76))
 save('aura',level(airy(),-40.1))
 mix_b()
