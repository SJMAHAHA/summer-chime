from studio import *
# A two-bar instrumental cue for the rack focus. Three dotted eighths form the updraft in the right hand.
def piano(source,pitch,velocity,length):
 n=int(min(3.95,length+1.54)*F)
 u=np.arange(n)/F
 x=source.note(pitch,velocity)[:n].copy()
 cutoff=1780+(velocity-34)**1.52*13.1
 x=hp(lp(x,cutoff),45)
 x/=max(rms(x[:F//5]),1e-6)
 gate=(1-np.exp(-u/.0026))*exp(-.23*u)*step(length+1.35,length,u)*exp(-np.maximum(u-length,0)*3.51)
 x*=gate
 # Resonating strings with slightly different inharmonicities and a softer attack than the hammer.
 f0=hz(pitch)
 B=.00017+.00013*(f0/500)**1.49
 sympathetic=np.zeros(n);atk=1-exp(-u/.092)
 for i,(amp,damp) in enumerate([(1,.73),(.488,.491),(.216,.32),(.109,.294),(.048,.17),(.077,.16)]):
  m=i+1
  f=f0*m*np.sqrt(1+B*m*m)
  ph=rng.random()*twopi
  a=sine(u*twopi*(f-.34)+ph)+.54*sine(u*twopi*(f+.54)+ph+.617)
  sympathetic+=a*amp*atk*exp(-u/damp)
 x+=sympathetic*.33*gate
 thud=(colour(33,144,n)*.049+colour(845,3545,n)*.009)*exp(-u/.021)*(1-exp(-u/.004))
 x+=thud
 a=np.clip((pitch-63)*.0126,-.262,.262)+rng.uniform(-.045,.045)
 body=splay(x,a)
 echo=bp(delay(x,.0117),188,4294)
 body+=splay(echo,-a-.11)*.249
 body+=splay(lp(delay(x,.0224),3303),.083)*.093
 return body*((velocity/70)**1.62)
def play_score(src):
 y=silent()
 # onset, note, hammer velocity, hold
 left=[
 (.485,43,51,.65),(.514,57,45,.68),(.532,62,44,.639),
 (1.142,45,54,.84),(1.166,52,48,.82),(1.197,59,46,.77),
 (1.991,38,71,1.34),(2.014,45,59,.95),(2.043,54,62,1.01),(2.076,61,50,.74),
 (2.535,57,43,.631),(2.827,47,58,.691),(2.858,54,52,.722),(2.879,59,48,.6),
 (3.36,45,46,.32),(3.627,38,67,1.57),(3.655,45,61,1.46),(3.683,52,48,1.24),(3.695,54,54,1.21),
 (4.135,57,44,1.36)]
 right=[
 (.579,69,63,.825),(.861,71,70,.937),
 (1.393,76,62,.52),(1.695,74,54,.457),
 (2.036,66,58,1.017),(2.056,69,55,1.23),(2.083,78,83,.971),
 (2.823,76,70,.602),(3.106,71,59,.48),(3.342,69,51,.47),
 (3.679,66,58,1.385),(3.718,74,78,1.389),(4.222,81,51,.844)]
 for on,p,v,hold in left+right:
  x=piano(src,p,v,hold)
  put(y,x,on,(.655 if p<63 else .91))
 y=hall(hp(y,56),2.465,.665,431,.026)
 # A little filtered reflection from the sea wall
 y+=bp(delay(y[:,::-1],.273),417,3107)*.088
 return y
def player(f0,pan,duration,bright,vibdelay,bow):
 n=int(F*duration)
 x=np.arange(n)/F
 vf=rng.uniform(4.19,6.04)
 vibrato=sine(x*twopi*vf+rng.random()*twopi+.36*sine(x*twopi*1.731))
 vib=step(vibdelay,vibdelay+.36,x)*vibrato*rng.uniform(.0026,.0065)
 drift=.00112*colour(.66,3.34,n)
 f=f0*(1+vib+drift+rng.normal()*.00143-.00641*exp(-x/.052))
 theta=phase(f)
 y=np.zeros(n)
 for h in range(1,min(16,int(5800/f0))):
  voice=.62+abs(np.cos(h*bow))*.564
  atten=np.exp(-h/bright)
  harmonic=voice*atten*h**-.799
  breath=.893+.169*sine(twopi*x*rng.uniform(.206,2.3)+rng.random()*pi)
  y+=harmonic*breath*sine(h*theta+np.pi*rng.uniform(-1,1))
 y+=colour(1680,5520,n)*.0116
 return splay(y,pan)
def strings():
 out=silent()
 chords=[
  # start, hold until, swell in, release, pitch, velocity
  (-.389,1.05,.975,.59,55,.283),(-.32,1.86,1.33,.63,62,.337),(-.16,1.11,1.07,.58,66,.291),(-.11,1.09,1.07,.94,71,.132),
  (.798,1.976,.651,.72,45,.406),(.858,1.851,.611,.74,64,.428),(1.021,1.986,.81,.72,69,.337),
  (1.201,3.221,1.115,.66,57,.279),(1.539,2.675,.646,.83,38,.661),(1.443,2.604,.759,.991,54,.552),(1.626,2.687,.614,.623,62,.572),
  (1.775,2.571,.49,.87,78,.193),(1.244,3.217,1.155,.5,69,.29),
  (2.461,3.4,.622,.56,47,.422),(2.46,3.351,.571,.61,59,.26),(2.478,3.34,.622,.61,64,.337),(2.448,3.312,.635,.622,71,.2),
  (3.275,4.263,.585,1.08,38,.536),(3.216,4.166,.62,1.12,50,.475),(3.146,4.445,.543,.99,57,.30),
  (3.264,4.358,.492,.96,62,.339),(3.258,4.394,.631,.92,66,.429),(3.158,4.404,.718,.971,76,.187),(3.33,4.405,.466,.918,69,.24)]
 for start,stop,attack,rel,m,amp in chords:
  duration=stop-start+rel
  n=int(duration*F)
  x=np.arange(n)/F
  y=silent(n)
  for k in range(5):
   p=player(hz(m),rng.uniform(-.83,.83),duration,rng.uniform(2.6,4.84),rng.uniform(.031,.344),rng.uniform(.2,.62))
   y+=p
  env1=env(0,stop-start,attack,rel,x)
  y=norm(y)*env1[:,None]*amp
  put(out,y,start)
 out=lp(hp(out,63),3478)
 return hall(out,2.68,.884,779,.033)
def air_piano():
 y=silent()
 for st,m,amp in [(1.78,81,.267),(1.935,86,.397),(2.122,90,.4),(2.455,93,.173),(3.535,81,.19),(3.71,86,.34),(3.821,90,.202),(4.18,93,.15)]:
  x=np.arange(int(F*1.38))/F
  w=twopi*x*hz(m)
  bell=(sine(w)+.186*sine(2.03*w)+.184*sine(w*1.0049))*exp(-x/.347)*(1-exp(-x/.05))
  put(y,bell,st,amp,rng.uniform(-.52,.48))
 return hall(y,2.72,1.6,378)
if __name__=='__main__':
 src=Acoustic()
 save('keys',level(play_score(src),-23.5))
 save('airkeys',level(air_piano(),-43))
 save('strings',level(strings(),-29.65))
