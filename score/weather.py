from studio import *
# Glass bell tuned to B. Unequal shell thickness splits the resonance of two vibration modes.
def glass(f0,soft=1,seed=3):
 r=np.random.default_rng(seed)
 n=int(2.95*F)
 x=np.arange(n)/F
 attack=(1-exp(-2900*x))**2
 e=np.zeros(n)
 for ratio,amp,dec in [(1,.706,.361),(1.00295,.46,.443),(1.01086,.174,.189),(1.384,.108,.127),(1.496,.141,.22),(2.661,.366,.144),(2.682,.175,.124),(3.416,.086,.084),(4.767,.141,.067),(6.551,.044,.031),(7.829,.038,.022)]:
  a=amp*(1 if ratio<1.13 else soft)*r.uniform(.84,1.12)
  w=twopi*f0*ratio*(x+.000018*(1-exp(-53*x)))
  e+=sine(w+r.uniform(-.3,.3))*a*exp(-x/dec)
 for ratio,amp,dec in [(.297,.226,.023),(.908,.088,.012),(.195,.166,.008)]:
  e+=amp*sine(twopi*f0*ratio*x)*exp(-x/dec)
 e+=.18*norm(bp(r.normal(size=n),1300,10900))*exp(-x/.0034)
 e+=.11*norm(bp(r.normal(size=n),660,2200))*exp(-x/.008)
 return attack*e
def chimes():
 e=silent()
 f0=hz(95)*.999
 for i,(at,vol,pan,soft) in enumerate([
   (.286,1.04,-.235,.91),(.350,.264,-.24,.48),
   (1.158,.683,-.36,.865),(1.238,.184,-.39,.52),
   (1.932,.292,-.77,.615),(2.055,.063,-.83,.47),
   (3.447,.123,-.84,.58),(3.517,.05,-.78,.45)
 ]):
  s=glass(f0*(1.0004**((i%2)+.32*i)),soft,7+i*47)
  piece=splay(s,pan)
  piece[:,1]=delay(piece[:,1],.000157*abs(pan))
  s=lp(piece,12600-5900*abs(pan))
  put(e,s,at,vol)
  put(e,s[:,::-1],at+.0117,.13*vol)
  put(e,s[:,::-1],at+.0173,.069*vol)
 return hp(hall(e,1.69,.405,679,.022),320,1)
def moving_air():
 flow=.47+.37*gcenter(.48,.49)+.71*gcenter(1.84,.62)+.38*gcenter(3.54,.69)+.57*gcenter(4.84,.38)
 swell=.275+.624*gcenter(2.9,1.3)+.305*gcenter(-.23,.98)+.38*gcenter(4.98,.52)
 dry=stereoair(58,236,cor=.72)*(.204*flow[:,None])+stereoair(113,1020,cor=.292)*(.347*swell[:,None])
 detail=.177*stereoair(700,2130,cor=.29)*(.56*swell+.67*flow)[:,None]
 gust=.84*gcenter(.363,.21)+.52*gcenter(.874,.18)+.76*gcenter(1.239,.26)+.58*gcenter(1.79,.3)+.45*gcenter(2.16,.31)+.45*gcenter(3.94,.36)+.67*gcenter(4.57,.37)
 hiss=.128*stereoair(2300,8726,cor=.089)*(.56*flow+.77*gust)[:,None]
 sea=stereoair(172,847,cor=.23)*(.38*swell[:,None])+.20*stereoair(950,4240)*(.49*gcenter(2.584,1.11)+.235*gcenter(3.829,.68))[:,None]
 flutter=silent()
 for i in range(387):
  when=rng.uniform(-.4,5.2)
  n=int(F*rng.uniform(.023,.091))
  pitch=rng.uniform(1400,5000)
  dust=colour(pitch,min(11200,pitch*rng.uniform(1.4,3.2)),n)
  rustle=dust*sine(np.linspace(0,pi,n))**2
  put(flutter,rustle,when,rng.uniform(.016,.12),rng.uniform(-1,1))
 leaves=flutter*(gust*.97)[:,None]
 # A thin paper strip snapping over in the wind
 paper=silent()
 for j,(at,level_) in enumerate([(.319,.19),(.496,.128),(.761,.085),(1.153,.118),(1.336,.207),(1.626,.107),(2.076,.177)]):
  for k in range(9):
   n=int(F*rng.uniform(.019,.087))
   a=colour(660+rng.random()*221,5200+1620*rng.random(),n)
   w=sine(np.linspace(0,pi,n))**2
   put(paper,a*w,at+rng.normal()*.054,level_*rng.uniform(.27,.71),-.17-.068*j)
 return hp(dry+detail+hiss+sea+leaves+paper,55)
def drops():
 e=silent()
 for i in range(33):
  n=int(.284*F)
  u=np.arange(n)/F
  f=1451+2791*rng.random()
  w=f*twopi*(u-.00064*(1-exp(-207*u)))
  s=(sine(w)+.169*sine(1.241*w))*exp(-rng.uniform(175,335)*u)
  s=(s+colour(2100,8300,n)*.27*exp(-u/.0095))*(1-exp(-u/.001))
  when=rng.choice([.488,.715,1.337,4.321,4.784])+rng.normal()*.13
  put(e,s,when,rng.uniform(.21,1.1),rng.uniform(-.98,-.22) if when<2 else rng.uniform(.38,.99))
 return hall(e,.46,.19,1714)
def shorebirds():
 e=silent()
 for k,(start,duration,base,vol,pan) in enumerate([
  (.944,.154,2398,.093,.482),(1.108,.087,2212,.078,.49),
  (2.537,.527,1032,.336,.72),(3.282,.166,1168,.134,.36),(3.49,.117,1237,.139,.32),(4.522,.218,945,.111,-.21)
 ]):
  n=int(duration*F);x=np.arange(n)/F;u=x/duration
  if duration<.2:freq=base*(.89+.2*gcenter(.37,.41,u)+.09*gcenter(.29,.15,u)-.176*u)
  else:freq=base*(.865+.308*gcenter(.31,.35,u)-.185*u+.064*gcenter(.71,.129,u))
  freq*=1+.013*sine(twopi*(7.8+3.3*u)*x)+.024*colour(3,27,n)
  w=phase(freq)+.067*colour(201,536,n)
  bird=.47*sine(w)+.19*sine(2*w)+.067*sine(3*w)+.05*colour(base*.82,base*2.4,n)
  a=np.sin(pi*u)**1.41*(.83+.12*cos(twopi*(18+k)*x))
  put(e,lp(bird*a,3247),start,vol,pan)
 return hall(e,1.29,.94,176,.063)

def passing_train():
 out=silent();rail=silent()
 # Travel time, pan and Doppler shift use the same straight elevated line as the image.
 z=42.6
 x=14.05*(t-3.601)
 dx=1/math.hypot(1,.606)
 dz=-.606*dx
 def dimensions(s):
  X=s*dx-.14*t
  Z=z+s*dz
  D=np.sqrt(X*X+Z*Z+6.47**2)
  pan=np.clip(np.arctan2(X,Z)*1.5,-.84,.84)
  return D,pan
 for car in range(2):
  s=x-8.3-16.99*car
  D,pan=dimensions(s)
  local=t-D/343
  amp=(44/D)**1.84
  var=.81+.14*sine(2*pi*(local*3.27+.04))+.04*sine(2*pi*9.472*local+1.39*car)
  lows=colour(51,146)*.331+colour(121,297)*.247+colour(426,760)*.084
  lower=colour(644,1680)*.078+colour(1790,4330)*.034+colour(178,429)*.084
  drive=np.zeros(N)
  for base,a in [(49,.306),(98,.221),(146.9,.084),(220.51,.046),(293.8,.067),(590,.015),(791,.016),(1316,.006)]:
   drive+=a*sine(twopi*base*local+.049*colour(4,15)+1.66*car+rng.random()*twopi)
  wheel=(lows+lower)*(.757+.24*var)+drive*.59
  out+=splay(wheel*amp,pan)
  out+=stereoair(96,642,cor=.24)*(.177*amp[:,None])
  out+=stereoair(774,2320,cor=.17)*(.036*amp[:,None])
 # Two wheelsets on each bogie. A clatter at each expansion joint excites the girder.
 for anchor in np.arange(-52.31,39,15.7):
  D=np.sqrt((anchor*dx-.53)**2+(z+anchor*dz)**2+6.47**2)
  pan=np.clip(1.5*np.arctan2(anchor*dx-.53,z+anchor*dz),-.88,.88)
  for k in (2.67,13.88,19.66,30.87):
   for off in [-1.014,1.014]:
    onset=(anchor+k+off)/14.05+3.601+D/343
    if onset<-.72 or onset>5.21:continue
    n=int(F*.57)
    u=np.arange(n)/F
    hit=np.zeros(n)
    for f,a,ld in [(68,.55,.093),(102,.41,.062),(146,.28,.047),(255,.294,.038),(447,.244,.031),(766,.123,.026),(1414,.174,.029),(2130,.092,.061)]:
     hit+=a*sine(twopi*(f+rng.normal()*1.6)*u+.54)*exp(-u/ld)
    hit+=.858*colour(121,728,n)*exp(-u/.036)+.264*colour(1130,3236,n)*exp(-u/.017)
    hit=lp(hit*(1-exp(-u/.0015)),2900)
    put(rail,hit,onset,(44/D)**1.86*rng.uniform(.83,1.27),pan)
 out+=rail*1.87
 out=hall(out,.88,.332,58,.039)
 shape=curve([(-1,.084),(.53,.18),(1.51,.54),(2.53,.86),(3.88,.966),(4.48,.98),(5,.89),(5.6,.71)])
 return bp(out,40,5100)*shape[:,None]
if __name__=="__main__":
 for name,func,l in [('chimes',chimes,-30.3),('air',moving_air,-34.2),('drops',drops,-47),('birds',shorebirds,-46),('train',passing_train,-31.7)]:
  x=level(func(),l)
  save(name,x)
