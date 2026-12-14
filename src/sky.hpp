#pragma once
#include "draw.hpp"
RGB plate,sharpp;
void background_assets(){
 read_rgb(plate,"assets/sea.rgb",1672,941);
 auto low=plate;gaussblur(low,1.08f);sharpp=plate;
 for(int y=0;y<plate.h;y++)for(int x=0;x<plate.w;x++){
  V p=plate.at(x,y);sharpp.at(x,y)=sat(p+(p-low.at(x,y))*.29f);
 }
}
float bottomline(float x){
 constexpr V2 shore[]={{0,682},{135,716},{185,737},{272,730},{315,748},{418,751},{495,760},{599,759},{666,775},{665,795},{710,810},{850,832},{933,830},{1040,846},{1206,861},{1350,862},{1570,829},{1588,824},{1672,845}};
 for(int i=1;i<int(size(shore));i++)if(x<=shore[i].x)return mix(shore[i-1].y,shore[i].y,stepf(shore[i-1].x,shore[i].x,x));
 return 844;
}
float seafrac(float x,float y){
 float f=sm(650.f,655.f,y);
 if(x<700){
  f*=sm(462.f,478.f,x+(y-681.f)*2.84f)*sm(660.f,665.f,y);
  if(x<390)f*=sm(705,709,y);
 }
 return f*sm(0,7,bottomline(x)-y);
}
inline V lightplate(float x,float y,const Cam& cam){
 V col=sharpp.sample(x,y);
 float t=cam.t,beam=cam.beam;
 V2 d=V2(x,y)-sun;
 float amp=1.f-beam;
 float hori=sm(632,667,y);
 float softshade=amp*(.6f+.4f*sm(1340,410,x));
 col*=V(1-.142f*softshade,1-.084f*softshade,1-.015f*softshade);
 col*=1.f-.057f*softshade*(.5f+.5f*hori);
 float l=lum(col);
 col+=V(.004f,.012f,.040f)*(amp*(1.f-l));
 if(y>351 && y<891){
  float theta=atan2f(-d.x,d.y);
  float edge=theta-.081f*sm(.3,4,t)+.029f*sinf(t*1.2f);
  float gate=sm(1.44f,.68f,fabsf(theta-.39f))*sm(-.37f,-.215f,theta);
  if(gate>.001f){
   float ray1=bell(edge,.464f,.038f),ray2=bell(edge,.102f,.047f),ray3=bell(edge,.61f,.087f),ray4=bell(edge,-.11f,.06f);
   float ragged=.26f*noise(edge*82,t*.26f)+.36f*noise(edge*28,t*.32f)+.38f;
   float source=(.15f+ray1*.37f+.35f*ray2+.25f*ray3+.22f*ray4+.18f*bell(edge,.325f,.007f))*gate*ragged;
   float amount=source*sm(856.f,542.f,y)*(.22f+beam*.78f)*(.95f+.32f*bell(t,2.32f,.42f));
   col=screen(col,V(1,.86f,.44f)*amount*.68f);
   col+=V(1,.93f,.79f)*(amount*.074f);
  }
 }
 if(y>650&&y<870){
  float water=seafrac(x,y);
  if(water>0){
   // Rays intersect a sloping plane. Two passing trains of wind waves modulate the sun path.
   float z=160.f/max(27.f,y-622),gx=(x-883)*z,gy=z*244;
   float a1=noise(gx*.040f+1.7f*t,gy*.253f+3.3f*t);
   float a2=noise(gx*.116f-4.9f*t,gy*.672f-3.5f*t);
   float a3=noise(gx*.018f+.48f*t,gy*.072f+1.2f*t);
   float v1=sm(.59f,.915f,a1*.48f+a2*.52f),v2=sm(.70f,.9f,a3*.62f+a1*.38f);
   float glitter=gauss((x-1208.f)/(110+.4f*(y-648)));
   float br=sm(.39f,.88f,lum(col));
   float ampl=water*(.42f+.58f*beam);
   V tint=V(.12f,.47f,.72f)+V(.72f,.27f,.035f)*glitter;
   col=mix(col,tint,water*(.42f-.27f*glitter)*br*sm(.65f,.34f,a2*.64f+a3*.36f));
   col+=V(.89f,1.f,1.12f)*(ampl*((a3-.52f)*.086f+(a1-.5f)*.061f+v2*.058f+v1*(.17f+.16f*glitter)));
   col+=V(1,.83f,.47f)*(ampl*(glitter*glitter*(.12f*(a1-.45f)+.37f*v1)));
  }
 }
 // Advancing edge of the cloud shadow on the shore.
 if(y>607){
  float bright=sm(760.f,20.f,x-(1750*sm(.14f,4.02f,t)-685)+108*fnoise(x*.013f-t*.8f,y*.021f+t*.22f));
  col*=mix(V(.925f,.968f,1.f),V(1.08f,1.038f,1.006f),bright*sm(601,715,y));
 }
 return col;
}
void sky(RGB& pic,const Cam& cam){
 #pragma omp parallel for schedule(dynamic,8)
 for(int y=0;y<cam.H;y++)for(int x=0;x<cam.W;x++){
  V2 p=cam.frompixel(x,y);
  pic.at(x,y)=lightplate(p.x,p.y,cam);
 }
}
void oceanStars(Canvas& cn){
 auto &cam=cn.cam;float t=cam.t;
 Rand g{71262};
 for(int i=0;i<1770;i++){
  float x=i<1180?1206+g.n()*117:g.rf(361,1675),y=g.rf(655,860);
  float water=seafrac(x,y);
  float freq=g.rf(.61f,1.98f),offset=g.r(),fall=frac(t*freq+offset)-.5f;
  float id=floorf(t*freq+offset);
  float r=powf(g.r(),3),s=(.48f+r*2.25f)*(.59f+.52f*sm(650,817,y))*cam.scale;
  float mag=(.44f+.55f*rn(i*2764+int(id)))*(.54f+.46f*cam.beam);
  if(water==0 || fabsf(fall)>.27f)continue;
  V2 q=cam.screen({x+fall*6+(rn(i*4863+int(id))-.5f)*24,y+fall*1.6f+(rn(i*257+int(id))-.5f)*5});
  float f=water*gauss(fall*9.63f)*mag;
  V col=mix(V(.8f,1.f,1.13f),V(1.3f,.94f,.53f),gauss((x-1209)/164));
  cn.spark(q,s*1.8f,max(.5f,.48f*s),col,f*1.35f);
  if(r>.71f&&f>.05f)cn.star(q,s*4.7f,.21f,col,f*.92f,.026f);
 }
 Rand g2{124};
 for(int i=0;i<140;i++){
  V2 p={g2.rf(40,1620),g2.rf(706,918)};
  V base=plate.sample(p);
  float shine=sm(.74f,.93f,big(base))*sm(.18f,.4f,lum(base));
  float f=shine*bell(t,g2.rf(.5f,5.4f),g2.rf(.04f,.14f));
  if(f>.04f)cn.star(cam.screen(p),cam.scale*g2.rf(9,23),.19f,V(1,.86f,.58f),f*.63f);
 }
}
// Layer-aware circular aperture. Fractional radii are integrated over the disk, including edge pixels.
void lens(RGB& pic,float radius){
 if(radius<.45f)return;
 radius*=1.95f;
 int q=1;
 if(radius>6.0f)q=2;if(radius>12.2f)q=4;if(radius>25.8f)q=8;
 while(pic.w%q||pic.h%q)q/=2;
 auto small=halfsize(pic,q);
 float r=radius/q;
 RGB res(small.w,small.h);
 int rad=ceilf(r+.5f);
 vector<V> kernel;float total=0;
 for(int j=-rad;j<=rad;j++)for(int i=-rad;i<=rad;i++){
  float d2=i*i+j*j;
  float w=sat(r+.48f-sqrtf(d2))*(1+.58f*p4(sat(d2/(r*r))));
  if(w>0){kernel.push_back(V(i,j,w));total+=w;}
 }
 for(auto &p:small.data){p=max0(p);p=p*p;p=p*p;}
 #pragma omp parallel for schedule(static)
 for(int j=0;j<res.h;j++)for(int i=0;i<res.w;i++){
  V p;
  for(V a:kernel)p+=small.at(clamp(i+int(a.x),0,res.w-1),clamp(j+int(a.y),0,res.h-1))*a.z;
  p=p/total;
  res.at(i,j)=V(sqrtf(sqrtf(p.x)),sqrtf(sqrtf(p.y)),sqrtf(sqrtf(p.z)));
 }
 #pragma omp parallel for schedule(static)
 for(int j=0;j<pic.h;j++)for(int i=0;i<pic.w;i++)pic.at(i,j)=res.sample((i+.5f)/q-.5f,(j+.5f)/q-.5f);
}
