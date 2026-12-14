#pragma once
#include "sky.hpp"
// Rig a tern around its backbone, shoulder, elbow and carpal joint.
void tern(Canvas &cn,V root,V vel,float span,float pitch,float roll,float wing,float bend,float lag){
 V axis=norm(vel),side=norm(cross(axis,V(0,1,0))),up=norm(cross(axis,side));
 V a=norm(axis+up*pitch),b=side*cosf(roll)+up*sinf(roll),d=norm(cross(a,b));
 auto bird=[&](float x,float y,float z){return root+(a*x+b*y+d*z)*span;};
 float haze=sm(14,153,root.z);
 V shade=mix(c(0x5267a3),c(0x80b1dd),haze);
 V clear=mix(c(0xfffcf4),c(0xb2d9f8),haze*.8f);
 V dark=mix(c(0x1d3362),c(0x518acc),haze);
 V mid=mix(shade,clear,.58f);
 V rim=V(1.16f,1.12f,1.03f);
 auto flap=[&](int k){
  V p[8],q[8];
  float el=wing+k*.022f,wr=wing+bend+.06f*k;
  V base=root+b*(span*k*.032f);
  V e=base+(d*sinf(el)+b*(k*cosf(el)))*(.176f*span),wrist=e+(d*sinf(el+.55f*bend)+b*(k*cosf(el+.55f*bend)))*(.086f*span);
  auto set=[&](int i,V j,float fx,float rx,float dy){
   p[i]=j+(a*fx+d*dy)*span;q[i]=j+(a*rx-d*(.012f+lag*.033f))*span;
  };
  set(0,base,.060,-.084,.007f);
  set(1,mix(base,e,.55f),.041,-.115,.015f);
  set(2,e,.056,-.090,.013f);
  set(3,wrist,.072,-.054,.006f);
  for(int j=1;j<=4;j++){
   float t=j*.25f;float z=wr+.23f*t-.17f*lag;
   V s=wrist+(d*sinf(z)+b*(k*cosf(z)))*(.236f*span*t);
   float lx=.072f-.174f*powf(t,1.6f);
   set(3+j,s,lx,lx-.127f*(1-powf(t,1.28f)),.002f);
  }
  q[7]=p[7];
  for(int i=0;i<7;i++){
   V f=(i<5?clear:mid),l=(i<5?mid:dark);
   if(k>0&&roll>0)l=mix(l,shade,.22f);
   cn.face(p[i],p[i+1],q[i+1],q[i],f,i==6?dark:f,l,i>=5?dark:l);
   cn.stroke(q[i],q[i+1],span*.0055f,dark,.69f);
   if(i<=5)cn.stroke(p[i],p[i+1],span*.011f,rim,.94f);
   if(i>=4){
    cn.stroke(mix(p[i],q[i],.63f),q[i+1]-a*(.014f*span),span*.008f,dark,.89f);
   }
  }
 };
 flap(1);
 V neck=bird(.147,0,.029),head=bird(.188,0,.049),rump=bird(-.165,0,.012);
 for(int k:{1,-1}){
  V tail=bird(-.283,k*.087,.005f),inside=bird(-.199f,0,.002f);
  cn.triangle(bird(-.07,0,0),tail,inside,shade,clear,mid);
  cn.stroke(rump,tail,span*.011f,mid);
 }
 cn.stroke(rump,neck,.062f*span,shade);
 cn.stroke(rump+d*.021f*span,neck+d*.013f*span,.036f*span,clear);
 cn.stroke(neck,head,.068f*span,clear);
 cn.stroke(head,head+a*.057f*span-d*.008f*span,.016f*span,c(0xf69b65));
 cn.stroke(head+d*.019f*span,head-a*.04f*span+d*.027f*span,.019f*span,dark,.87f);
 cn.stroke(rump,root-d*.022f*span,.043f*span,mid);
 flap(-1);
}
void seabirds(Canvas& cn){
 auto &cam=cn.cam;float t=cam.t;
 struct B{float x,y,z,vs,dy,roll,spread,amp,phase;};
 const B birds[]={
 {2050,358,23.7f,-296,-33,.30f,1.39f,68,.4f},
 {2125,389,32.f,-282,-15,.12f,1.28f,34,2.08f},
 {2105,307,39.f,-311,-29,-.17f,1.17f,31,3.97f},
 {1777,452,48.f,-184,-29,.15f,1.38f,31,3.74f},
 {1607,455,71.f,-148,-11,.18f,1.19f,27,1.f},
 {1641,493,83,-148,-13,-.08f,1.2f,20,4.33f},
 {1792,416,90,-169,-18,.24f,1.3f,17,1.04f}
 };
 for(int k=int(size(birds))-1;k>=0;k--){
  const B &m=birds[k];float g=t-2.55f;
  float dep=m.z-.91f*g*(1+.13f*k);
  float cyc=g*1.42f+m.phase;
  float bank=m.roll+.52f*sinf(cyc*.86f-.87f);
  float px=m.x+m.vs*t-26.f*sinf(g*1.47f+m.phase);
  float py=m.y+m.dy*g+m.amp*sinf(cyc);
  V pos=V(px-center.x,py-center.y,FL)*(dep/FL);
  float dm=m.dy+m.amp*1.42f*cosf(cyc);
  V vel=V(m.vs,dm,-(6.8f+1.9f*sinf(cyc))*FL/dep);
  if(k<3)vel.z*=.86f;
  float wh=sm(.035f,.58f,sinf(3.04f*t+1.75f*m.phase+1.1f))*.86f+.05f;
  float phase=t*(14.51f+.42f*k)+m.phase;
  float swing=sinf(phase);
  float w=.104f+wh*(.71f*swing+.1f)-.12f*sinf(cyc*.62f);
  float el=-.29f+wh*(-.36f*cosf(phase)-.14f);
  pos.y+=.037f*swing*wh;
  tern(cn,pos,vel,m.spread,.055f+.05f*cosf(cyc),bank,w,el,.88f*wh*cosf(phase));
 }
 Rand rnd{9123};
 for(int i=0;i<15;i++){
  float z=rnd.rf(126,243),x=(i<9?230:740)+rnd.n()*72+t*rnd.rf(52,91);
  float y=(i<9?509:590)+rnd.n()*16+8*sinf(t*1.4f+i)-t*rnd.rf(4,18);
  V p=(V(x-center.x,y-center.y,FL))*(z/FL);
  float a=.15f+.55f*sinf(t*(13.7f+i*.15f)+i)*sm(.15f,.69f,sinf(t*2+i));
  tern(cn,p,V(1,-.05,-.48),rnd.rf(.85,1.29),.07f,.2f*sinf(t*1.63f+i),a,-.44f,.2f);
 }
}
