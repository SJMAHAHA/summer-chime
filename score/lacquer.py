from studio import *
from mix import limit,dynamics
# The same sphere heard at three increasing camera distances.
def lip(x,f,decay,cycles,phase=0,d=.008):
 angle=twopi*(f*x+.018*exp(-95*x)+d*sine(twopi*cycles*x))
 return np.sin(angle+phase)*exp(-x/decay)
def blown_glass():
 out=silent()
 r=np.random.default_rng(42654)
 F0=hz(93)
 n=int(3.05*F)
 x=np.arange(n)/F
 for t0,v,h,dist in [(.289,.937,.98,-.22),(.378,.23,.73,-.27),(1.158,.742,1.14,-.362),(1.225,.185,.81,-.434),(1.94,.297,.68,-.72),(2.017,.134,.55,-.73),(3.475,.115,.44,-.85)]:
  f=F0*r.uniform(.9982,1.002)
  c1=r.uniform(.58,1.27)
  c2=1.6-c1
  # Two pairs of modes determine the asymmetric beating pattern, coloured by the point of contact.
  low=c1*lip(x,f,.523,3.01)+c2*lip(x,f+7.36,.407,1.72,1.21)
  low+=.196*lip(x,f+19.1,.196,1.8,2.37)+.126*lip(x,f*1.435,.212,2.61,.74)
  hi=.354*lip(x,2.62*f,.098,3.12,.92)+.342*lip(x,2.62*f+18.1,.142,1.78,.541)
  hi+=.216*lip(x,f*3.829,.075,2.88,1.0)+.264*lip(x,f*5.29,.031,3.61)+.126*lip(x,f*6.917,.022,1.952)
  hammer=.32*lip(x,f*.41,.009,3)+.21*lip(x,f*.265,.023,3)+.257*lip(x,f*1.81,.012,3)
  knock=.223*colour(520,4432,n)*exp(-x/.009)+.336*colour(3244,11073,n)*exp(-x/.0026)
  wave=(low+hi*h+hammer+knock)*(1-exp(-x/.00048))
  wave=lp(wave,12940-5800*abs(dist),2)
  wave*=.88+.12*sine(twopi*2.26*x+.51)
  put(out,wave,t0,v,dist)
  put(out,wave,t0+.0137,v*.13,.43)
  put(out,wave,t0+.0276,v*.087,-.36)
 return hall(bp(out,175,13104),1.51,.39,1993,.0167)
def master(name='c'):
 ch=level(blown_glass(),-31.35)
 save('lip',ch)
 x=np.arange(5*F)/F
 e=during(ch)
 m=read('felt')*gain(.18)+read('orchestra')*gain(.6)+read('aura')*gain(-.5)
 q=read('drops')*gain(-2.71)+read('birds')*gain(-1.11)
 q+=read('air')*gain(-1.63)+read('train')*gain(-.5)
 # Plume of sea-spray noise as the scene opens.
 for k in range(2):
  gust=.713*gcenter(2.078,.371,x)+.25*gcenter(2.46,.668,x)
  q[:,k]+=gust*(.0043*colour(182,487,F*5)+.0025*colour(1502,5350,F*5)+.00164*colour(5842,8866,F*5))
 s=(e+q)*step(0,.054,x)[:,None]*step(4.999,4.657,x)[:,None]
 s+=m*step(.13,.631,x)[:,None]*step(5.002,4.34,x)[:,None]
 s=hp(s,41,2)
 s=dynamics(s,-24.3,1.55)
 s=limit(s*gain(5.04))
 save(name,s)
if __name__=='__main__':master()
