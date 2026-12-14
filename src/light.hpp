#pragma once
#include "draw.hpp"
// Airborne backlit water, hydrangea petals and light carried by the gust over the veranda.
void glissade(Canvas &cn){
 auto &cam=cn.cam;
 float t=cam.t;
 for(int j=0;j<327;j++){
  Rand g{uint(37841+36*j)};
  float age=g.rf(-.48f,5.56f);
  float life=g.rf(.25f,.95f);
  float dt=t-age;
  if(fabsf(dt)>life)continue;
  float amount=sm(-life,0,dt)*sm(life,0,dt);
  float z=g.rf(.51f,5.4f);
  V2 on={g.rf(-48,1710),g.rf(-8,914)};
  Cam start(960,540,age);
  V pos=start.at(on,z);
  float vel=g.rf(.17f,.62f);
  pos+=V(dt*vel+.023f*sinf(7*t+1.67f*j),dt*g.rf(-.226f,.26f)+dt*dt*.117f+.046f*sinf(3.41f*t+.49f*j),dt*g.rf(-.167f,.173f));
  if(pos.z<=cam.eye.z+.12f)continue;
  V2 q=cam.proj(pos);
  if(q.x<-30||q.y<-30||q.x>cam.W+30||q.y>cam.H+30)continue;
  float k=abs(.39f/(pos.z-cam.eye.z)-(1-cam.focus));
  float r=cam.scale*(g.rf(.42f,1.68f)+k*g.rf(.48f,4.7f));
  V col=mix(V(.69f,.92f,1.31f),V(1.39f,.97f,.43f),g.r());
  float f=powf(g.r(),1.7f);
  float glitter=amount*(.28f+.55f*bell(dt,0,life*.23f))*(.48f+.58f*cam.flare)*f;
  float power=max(.14f,min(1.2f,1.58f*cam.scale/r));
  cn.disk(q,r,col*1.06f,glitter*.68f*power);
  cn.spark(q,r*1.86f,r*1.86f,col,glitter*.287f*power);
  if(g.r()<.23f&&k<.44f)cn.star(q,13.8f*cam.scale,.13f,col,glitter*.74f,.022f);
 }
 // A handful of petals fly up from the bank, each with its own oscillating normals.
 for(int j=0;j<41;j++){
  Rand g{uint(39071+j*716)};
  float u=g.rf(.44f,5.51f);
  float z=g.rf(.65f,5.13f);
  float dx=g.rf(.52f,2.04f);
  float dy=g.rf(.21f,.84f);
  V2 home={g.rf(-536,535),g.rf(614,1010)};
  float lift=g.rf(.113f,.75f);
  float dt=t-u;
  if(dt<-.71f||dt>3.24f)continue;
  V p=Cam(960,540,u).at(home,z);
  float a=g.rf(.0f,6.28f),turn=g.rf(-4.36f,6.84f),w=g.rf(3.95f,8.89f);
  float q=t*w+a;
  p+=V(dt*dx+.092f*cosf(q*.79f),-.1f-dy*dt+.183f*dt*dt+.075f*sinf(q*.697f)-lift*bell(dt,.44f,.61f),-.18f*dt+.139f*sinf(q));
  if(p.z<cam.eye.z+.34f)continue;
  V2 xy=cam.proj(p);
  if(xy.x<-55||xy.y<-55||xy.x>cam.W+55||xy.y>cam.H+55)continue;
  float alpha=sm(-.71f,-.31f,dt)*sm(3.24f,2.51f,dt);
  float k=abs(.39f/(p.z-cam.eye.z)-(1-cam.focus));
  float length=cam.px(p)*g.rf(.006f,.021f);
  float angle=q*.72f+cosf(q*.723f)*1.53f;
  V2 uv=dir(angle);
  float rr=.36f+.64f*fabsf(sinf(t*turn+a));
  float thick=max(cam.scale*.5f,length*.36f*rr);
  float bl=cam.scale*(.4f+4.69f*k);
  V col=mix(V(.739f,.848f,1.32f),V(1.19f,.80f,.99f),g.r());
  col+=V(.22f,.22f,.094f)*sm(.632f,.96f,rr);
  float power=sat((thick*length)/((thick+bl*.66f)*(length+bl*.66f)));
  float extent=length*1.8f+bl*2.07f;
  cn.region(xy.x-extent,xy.x+extent,xy.y-extent,xy.y+extent,[&](int x,int y,RGBA &pix){
   V2 q=V2(x,y)-xy;
   float a=dot(q,uv)/(length+bl*.8f);
   float b=cross(uv,q)/(thick+bl*.69f)+a*a*.64f*power;
   if(fabsf(a)>3.4f||fabsf(b)>4.31f)return;
   float s=a*a+b*b*(1.04f-.56f*clamp(a,-1.f,1.f))+.22f*gauss(b*3.9f)*sm(.41f,.86f,a);
   float f=mix(expf(-s*1.21f),sm(1.f,.636f,s),power)*power;
   pix.blend(col*(1-.36f*sat(b+.12f)*power)-V(.11f,.12f,.04f)*sm(.11f,-.73f,a)*power,f*alpha);
  });
 }
 // A few drops break away from the leaves and pick up the sky before leaving the frame.
 for(int j=0;j<42;j++){
  Rand g{uint(644378+j*941)};
  bool left=j<27;
  float start=left?g.rf(-.13f,1.59f):g.rf(3.67f,5.02f);
  if(j<17)start=.313f+g.rf(-.143f,.177f);
  float dt=t-start;if(dt<0||dt>.76f)continue;
  float z=left?g.rf(.59f,.83f):g.rf(2.35f,3.12f);
  V drop=Cam(960,540,left?0.f:4.93f).at(left?V2(g.rf(-50,301),g.rf(104,218)):V2(g.rf(1470,1702),g.rf(38,112)),z);
  V vel(g.rf(.16f,.87f),g.rf(-.49f,.41f),g.rf(-.13f,.17f));
  V x=drop+dt*vel+V(0,4.902f*dt*dt,0);
  V2 pos=cam.proj(x);
  if(pos.x<-30||pos.x>cam.W+30||pos.y<0||pos.y>cam.H+18)continue;
  V2 v=norm(cam.proj(x+.006f*vel+V(0,.0588f*dt,0))-pos);
  float s=cam.px(x)*g.rf(.00057f,.0021f);
  float def=cam.scale*(.44f+7.f*abs(.391f/(x.z-cam.eye.z)-(1-cam.focus)));
  float width=s+def;
  float gl=.35f+.61f*gauss((dt-g.rf(.13f,.39f))/.09f);
  float opacity=sm(0,.045f,dt)*gl*sat(1.68f*s/width);
  V2 q=pos-v*(s*.31f);
  V col=V(.892f,1.09f,1.21f);
  cn.line(q-v*s*.672f,pos,width,col,.51f*opacity);
  cn.spark(q,width*.94f,width*1.16f,col,.52f*opacity);
  if(g.r()>.76f)cn.star(pos,s*6.f,.19f,col,opacity*.47f);
 }
}
inline float shoulder(float col){
 if(col<=.898f)return col;
 return .898f+.112f*(1-expf(-8.94f*(col-.898f)));
}
inline V shoulder(V a){return V(shoulder(a.x),shoulder(a.y),shoulder(a.z));}
void expose(RGB& image,float t,int index){
 int W=image.w,H=image.h;
 Cam cam(W,H,t);
 V2 p=cam.screen(sun),C=V2(W*.5f,H*.5f);
 V2 d=p-C;
 float flare=cam.flare,beam=cam.beam;
 float breath=.452f-.243f*sm(1.49f,2.78f,t)+.32f*bell(t,2.22f,.295f)+.055f*bell(t,4.37f,.23f);
 float reflection=bell(t,.31f,.18f)+bell(t,1.24f,.12f);
 RGB low=halfsize(image,2);
 for(V &k:low.data){
  float l=lum(k);
  float hot=max(0.f,l-.699f)*3.17f;
  k=min1(k*.26f)*(1.f/.26f)*(min(hot*hot,4.24f)+.029f*hot);
 }
 auto med=halfsize(low,4);
 auto high=halfsize(med,2);
 gaussblur(low,1.87f*cam.scale);gaussblur(med,1.94f*cam.scale);gaussblur(high,3.21f*cam.scale);
 // Ghosts move as a group about the optical axis around the real sun.
 float scale=cam.scale;
 #pragma omp parallel for schedule(static)
 for(int y=0;y<H;y++)for(int x=0;x<W;x++){
  V2 u(x,y),q=(u-C)/scale;
  V2 k=(u-p)/scale;
  V glow=low.sample((x+.5f)/2-.5f,(y+.5f)/2-.5f)*.133f+
        med.sample((x+.5f)/8-.5f,(y+.5f)/8-.5f)*.169f+
        high.sample((x+.5f)/16-.5f,(y+.5f)/16-.5f)*.21f;
  V v=image.at(x,y);
  float light=lum(v);
  float radial=len2(q/843.f);
  float fall=1-.242f*radial*radial;
  v=mix(V(light),v,1.066f-.031f*cam.focus);
  v*=V(1.018f,1.005f,1.03f);
  v+=V(.016f,.005f,.027f)*sq(max(.0f,1-light));
  v=mix(v,v*V(.915f,.966f,1.064f),(.48f+.52f*(1-cam.beam))*sm(.75f,.08f,light));
  v*=fall;
  // Diffusion in the glass spreads the brighter colours beyond the specular cores.
  glow*=V(1.06f,1.f,1.02f)*(.69f-.245f*cam.focus);
  v+=glow*(V(1)-min1(v)*.68f);
  float dist=len(k);
  float core=.18f*gauss(dist/152)+.237f*gauss(dist/73)+.102f*gauss(dist/352);
  float ray=gauss(k.y/(9+.114f*fabsf(k.x)))*gauss(k.x/523.f);
  float shaft=gauss((k.y+.4f*k.x)/42.f)*gauss(dist/502.f);
  V halation=V(1.073f,.588f,.258f)*(core+.089f*ray+.054f*shaft);
  float white=gauss(dist/25.f)+.184f*gauss(dist/63.f);
  float roll=atan2f(k.y,k.x);
  float split=p16(sinf(roll*8+.05f))*.78f+.22f*p64(cosf(roll*16+.3f));
  float corona=split*gauss(dist/125.f);
  halation+=V(1.05f,.913f,.632f)*(.72f*white+.138f*corona);
  v+=halation*(breath*(.81f+.10f*cam.focus))*(V(1)-min1(v)*(.64f*cam.focus));
  V2 a=(u-C+d*.72f)/scale;
  float ellipse=len(a*V2(1.0f,.98f));
  float edge=.89f+.1f*cosf(t*2.18f);
  float s1=sm(42,30,ellipse)+.5f*bell(ellipse,39,4.7f);
  float s2=gauss(len((u-C+d*.533f)/scale)/21.2f);
  float s3=gauss(len((u-C+d*.36f)/scale)/66.f);
  float s4=gauss(len((u-C+d*1.07f)/scale)/21.f);
  float s5=gauss(len((u-C-d*.68f)/scale)/14.f);
  float s6=gauss(len((u-C-d*.388f)/scale)/24.f);
  V ghost=V(.14f,.59f,.77f)*(.126f*s1+.146f*s4+.127f*s5)+V(1.f,.33f,.45f)*(.16f*s2+.073f*s3+.087f*s6);
  // Prismatic arc from the outer element, gently curved and allowed to fall out of frame.
  float delta=dist-1082.f-38.f*sinf(.62f*t+.33f);
  float arc=gauss((k.y-.42f*(-k.x))/226.f)*sm(-75,-418,k.x);
  V rainbow=V(gauss((delta+18.f)/14.f),gauss((delta-3.f)/14.f),gauss((delta-19.f)/17.f))*(.039f*arc);
  ghost+=rainbow;
  ghost+=V(.34f,.67f,.87f)*(.025f*sm(237,115,len((u-C+d*1.11f)/scale)));
  v+=ghost*(flare*edge*(.74f+.27f*breath));
  float n=rn(uint(y*W+x)+uint(index)*5763169u)+rn(uint(y*W+x)+uint(index)*168167u+783451)-1.f;
  v=shoulder(max0(v));
  v+=V((.0038f+.0027f*light)*n);
  image.at(x,y)=v;
 }
}
