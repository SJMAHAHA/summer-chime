#pragma once
#include "sky.hpp"
// A coastal double-car local. The full train is assembled in track coordinates S, H, N.
// S follows the tracks, H is elevation, N is the signed offset toward the valley.
RGB wall[2],nose;
void train_assets(){
 for(int j=0;j<2;j++)read_rgb(wall[j],string("assets/side")+to_string(j)+".rgb",3320,584);
 read_rgb(nose,"assets/face.rgb",560,584);
}
struct Railway{
 Canvas& cn;
 const Cam& cam;
 float t,first;
 V axis=norm(V(1,0,-.606f)),normal=norm(V(-.606f,0,-1)),up=V(0,-1,0);
 V anchor={0,6.47f,42.6f};
 V ink=c(0x1e2042),joint=c(0x14203e),steel=c(0x506988),pale=c(0xffeebc),gloss=V(1.4f,1.21f,.94f);
 float mast[5]={-78,-42,-6,30,66};
 Railway(Canvas& c1):cn(c1),cam(c1.cam),t(cam.t),first(14.05f*(cam.t-3.601f)){}
 V p(float s,float a,float n)const{return anchor+s*axis+n*normal+a*up;}
 float shadow(float s,float h,float n=0)const{
  // Gliding soft-edged shadow of hillside foliage, with a hard stripe cast by the poles.
  float x=s-.26f*h+.19f*n,ht=h+.2f*n;
  float pen=fnoise(x*.26f+4,ht*.32f+.3f*t)*.74f+.26f*noise(x*1.83f,ht*1.71f+.28f*t);
  float light=sm(.18f,.82f,pen+.29f*sinf(.31f*s-.92f*t)-.18f+.42f*cam.beam);
  float v=1;
  for(float st:mast)v-=.59f*bell(s-st-.42f*h,0.f,.203f);
  return max(.06f,light*v);
 }
 void line(float s,float a,float n,float e,float b,float m,float d,V col,float alpha=1){
  cn.stroke(p(s,a,n),p(e,b,m),d,col,alpha);
 }
 void beam(float s,float e,float a,float n,float d,V col,float alpha=1){line(s,a,n,e,a,n,d,col,alpha);}
 void panel(float s,float e,float a,float b,float n,V h,V l){
  cn.face(p(s,a,n),p(e,a,n),p(e,b,n),p(s,b,n),h,h,l,l);
 }
 void plane(float s,float e,float h,float n0,float n1,V c1,V c2){
  cn.face(p(s,h,n0),p(e,h,n0),p(e,h,n1),p(s,h,n1),c1,c1,c2,c2);
 }
 void end(float s,float n0,float n1,float h,float low,V color){
  cn.quad(p(s,h,n0),p(s,h,n1),p(s,low,n1),p(s,low,n0),color);
 }
 void box(float s,float e,float a,float b,float n0,float n1,V col,V rim,float trim=.014f){
  panel(s,e,a,b,n1,col,col*.71f);
  end(e,n1,n0,a,b,col*.61f);
  plane(s,e,a,n0,n1,rim*.77f,rim);
  if(trim>0){beam(s,e,b,n1,trim,joint);beam(s,e,a,n1,trim,rim);}
 }
 void contactWire(float a,float b,float s0,float s1,float n0,float n1,float sag,float thick,V color){
  V last=p(s0,a,n0);
  for(int i=1;i<=32;i++){
   float u=i/32.f;
   V q=p(mix(s0,s1,u),mix(a,b,u)-sag*4*u*(1-u),mix(n0,n1,u));
   cn.stroke(last,q,thick,color,.93f);
   last=q;
  }
 }
 void insulator(float s,float h,float n0,float n1,bool vertical){
  for(int i=0;i<6;i++){
   float k=mix(n0,n1,i/5.f),a=h+.059f*i;
   V x1=vertical?p(s,a,n0):p(s,h,k),x2=vertical?p(s,a+.029f,n0):p(s,h,k+.031f);
   cn.stroke(x1,x2,.135f,c(0x16284c));
   cn.stroke(x1+up*.012f,x2+up*.012f,.089f,c(0x91abc0));
  }
 }
 void wires(){
  V wire=c(0x253257);
  for(int j=0;j<4;j++){
   float s=mast[j],e=mast[j+1],q=(j%2?-.16f:.16f);
   contactWire(5.21f,5.21f,s,e,q,-q,.029f,.021f,wire);
   contactWire(6.22f,6.22f,s,e,q,-q,.679f,.020f,wire);
   contactWire(7.29f,7.29f,s,e,-2.08f,-2.08f,1.189f,.028f,wire*.83f);
   contactWire(7.12f,7.12f,s,e,-2.82f,-2.82f,1.195f,.024f,wire*.88f);
   contactWire(5.96f,5.96f,s,e,-2.56f,-2.56f,1.081f,.042f,wire*.77f);
   for(int i=1;i<=6;i++){
    float u=i/7.f,x=mix(s,e,u),z=mix(q,-q,u);
    line(x,6.24f-.679f*4*u*(1-u),z,x,5.17f,z,.013f,wire);
    line(x,5.24f,z,x,5.18f,z,.048f,wire);
   }
  }
  for(int j=0;j<4;j++){
   float s=mast[j],n=-2.21f;
   V a=p(s,-.63f,n),b=p(s,6.93f,n);
   cn.stroke(a,b,.195f,joint);
   cn.stroke(a+axis*.04f,b+axis*.04f,.094f,c(0x597490));
   cn.stroke(a+axis*.075f,b+axis*.075f,.023f,c(0xcfa872));
   // top arm, lightning arrestor, line posts, ribbed porcelain strings
   line(s,6.89,n-.83,s,6.89,n+.48f,.1f,ink);
   line(s,6.7,n,s,6.93,n-.75,.037f,ink);
   line(s,6.43,n,s,6.94,n+.41,.035f,steel);
   for(int k=0;k<2;k++){
    float u=n-.61f+.735f*k;
    line(s,6.87f,u,s,7.16f+.14f*k,u,.052f,ink);
    insulator(s,6.87f+.087f*k,u,u,true);
    line(s,7.17f+.11f*k,u-.11f,s,7.17f+.11f*k,u+.11f,.071f,wire);
   }
   line(s,6.98,n-.24f,s,6.98,n+.24f,.067f,wire);
   line(s,6.42,n+.04f,s,6.18f,.58f,.093f,ink);
   line(s,6.21f,.52f,s,6.23f,-.51f,.089f,ink);
   line(s,6.34f,n+.07f,s,5.03f,n+2.65f,.065f,ink);
   line(s,5.01f,n+.06f,s,6.18f,.19f,.074f,ink);
   line(s,5.16f,-.61f,s,5.17f,.49f,.063f,ink);
   line(s,5.06f,n+.06f,s,5.26f,.05f,.052f,ink);
   insulator(s,6.31f,n+.17f,n+.56f,false);
   insulator(s,5.74f,-.25f,-.25f,true);
   for(int k=0;k<5;k++){
    float y=6.48f-.267f*k;
    line(s-.06f,y,n,s+.06f,y,n,.181f,steel*.75f);
    line(s-.06f,y+.04f,n+.068f,s+.09f,y+.04f,n+.068f,.021f,c(0xe7cb9b));
   }
   line(s,5.8f,n-.62f,s,5.8f,n,.07f,ink);
   line(s,5.9f,n-.54f,s,5.89f,n-.13f,.064f,ink);
   box(s-.094f,s+.099f,3.61f,3.23f,n+.09f,n+.16f,c(0xf7e7b9),pale);
   line(s-.062f,3.49f,n+.16f,s+.042f,3.49f,n+.16f,.041f,ink);
   line(s-.047f,3.38f,n+.16f,s+.016f,3.38f,n+.16f,.04f,ink);
   for(int i=0;i<11;i++)line(s,4.9f-.35f*i,n,s+(i%2?-.19f:.21f),4.91f-.35f*i,n,.027f,ink);
   if(j==2){
    line(s-.22f,6.3f,n-.16f,s-.22f,2.38f,n-.13f,.031f,wire);
    line(s,5.89f,n,s-.29f,5.89f,n-.21f,.048f,ink);
    for(int m=0;m<2;m++){
     line(s-.24f,5.35f-.43f*m,n-.21f,s-.24f,5.05f-.43f*m,n-.21f,.118f,ink);
    }
   }
  }
 }
 void bridge(){
  V concrete=c(0x607995),paint=c(0x25617c),sunset=c(0xc1ac8a);
  // Piers and cast shadows
  for(int n=-5;n<3;n++){
   float s=15.7f*n-5.21f;
   box(s-.52f,s+.52f,-1.39f,-19.f,-1.49f,1.77f,concrete*.78f,concrete*.96f);
   box(s-.84f,s+.84f,-1.36f,-1.85f,-1.55f,1.9f,concrete*.64f,concrete*.89f);
   box(s-.65f,s+.69f,-1.79f,-2.03f,-1.55f,1.82f,concrete*.61f,concrete*.86f);
   box(s-.44f,s+.41f,-1.33f,-1.52f,-1.51f,1.94f,ink,steel);
   panel(s-.53f,s+.55f,-2.03f,-2.59f,1.781f,joint*.89f,concrete*.60f);
   for(int k=0;k<5;k++)beam(s-.5f,s+.54f,-2.4f-k*.55f,1.79f,.015f,ink,.6f);
  }
  float l=-81,r=39;
  panel(l,r,-1.18f,-1.48f,1.42f,joint,ink*.58f);
  panel(l,r,-.23f,-1.38f,2.10f,paint*.57f,paint*1.23f);
  for(int k=-163;k<78;k++){
   float s=.5f*k;
   V a=paint*(.68f+rn(k*223)*.63f);
   cn.face(p(s,-.42f,2.11f),p(s+.48f,-.42f,2.11f),p(s+.45f,-1.33f,2.11f),p(s,-1.33f,2.11f),a*.3f,paint*.64f,a,a*.95f,.47f);
  }
  for(int k=-5;k<3;k++){
   float s=15.7f*k-5.21f;
   for(int i=0;i<10;i++){
    float a=s+i*1.57f,b=a+1.57f;
    line(a+.04f,-1.28f,2.12f,b-.05f,-.51f,2.12f,.096f,joint);
    line(a+.04f,-1.229f,2.15f,b-.05f,-.46f,2.15f,.045f,c(0x4992a1));
    float w=i==0?.11f:.056f;
    panel(a-w,a+w,-.335f,-1.34f,2.18f,c(0x162744),paint*.68f);
    line(a-w,-.377f,2.18f,a-w,-1.34f,2.18f,.021f,c(0x67a5a3));
    line(a+w,-.351f,2.19f,a+w,-1.33f,2.19f,.032f,ink*.65f);
    for(int j=0;j<6;j++)cn.disk(cam.proj(p(a-.023f,-.52f-.144f*j,2.2f)),.0145f*cam.px(p(a,0,2.2f)),c(0x95c3bf));
   }
  }
  beam(l,r,-1.361f,2.22f,.14f,ink);
  beam(l,r,-1.31f,2.23f,.067f,c(0x4d8c9a));
  plane(l,r,-.247f,-2.39f,2.34f,ink,concrete*.91f);
  panel(l,r,-.27f,-.46f,2.34f,steel*.8f,joint);
  beam(l,r,-.25f,2.34f,.042f,concrete*1.42f);
  beam(l,r,-.42f,2.34f,.044f,joint);
  for(int j=-75;j<34;j++){
   for(float s=j;s<j+1.f;s+=.5f){
    line(s,-.13f,-1.24f,s,-.13f,1.29f,.183f,c(0x4d485d));
    line(s,-.049f,-1.25f,s,-.049f,1.31f,.058f,c(0xc9a581));
   }
  }
  for(float n:{-.56f,.56f}){
   beam(l,r,-.047f,n,.142f,joint);
   beam(l,r,.004f,n,.054f,steel);
   beam(l,r,.033f,n,.021f,c(0xffda9c));
  }
  for(int i=-58;i<33;i++){
   float x=i*1.44f;
   line(x,-.23f,-2,x,.683f,-2,.043f,joint);
  }
  beam(l,r,.66f,-2,.051f,ink);
  beam(l,r,.274f,-2,.022f,steel);
 }
 void foreground_rail(){
  float l=-81,r=39;
  // Cable troughs and the near maintenance walkway.
  beam(l,r,-.348f,2.34f,.085f,ink*.69f);
  beam(l,r,-.272f,2.36f,.038f,c(0x898490));
  beam(l,r,-.218f,2.36f,.049f,c(0xd3b7a1));
  for(int i=-50;i<25;i++){
   float x=i*1.78f-.28f;
   V a=p(x,-.301f,2.32f),b=p(x,.584f,2.32f);
   cn.stroke(a,b,.057f,ink);
   cn.stroke(b+axis*.012f,a+axis*.012f,.0165f,c(0x96a6a6));
   line(x-.09f,-.16f,2.34f,x+.094f,-.16f,2.34f,.095f,steel);
   if(i%3==0){
    line(x-.28f,-.17f,2.38f,x+.24f,.36f,2.38f,.026f,ink);
    line(x-.25f,-.24f,2.38f,x+.25f,-.24f,2.38f,.039f,joint);
   }
  }
  beam(l,r,.56f,2.34f,.065f,ink);
  beam(l,r,.587f,2.34f,.023f,c(0xb8bca9));
  beam(l,r,.283f,2.34f,.034f,ink);
  beam(l,r,.163f,2.34f,.025f,ink);
  beam(l,r,-.126f,2.28f,.059f,steel);
  beam(l,r,-.144f,2.27f,.035f,joint);
  for(int i=0;i<150;i++){
   float s=-57+.57f*i;
   float w=sm(.42f,.64f,noise(.58f*s,.63f*t))*.68f;
   if(w>.004f)beam(s,s+.57f,.592f,2.34f,.027f,gloss,w);
  }
 }

 void wheels(float a){
  for(int j:{-1,1}){
   float s=a+1.014f*j;
   for(int i=0;i<3;i++){
    V x=p(s,.38f,.69f);
    cn.disk(cam.proj(x),cam.px(x)*(.388f-.071f*i),i==1?c(0x414157):joint*.73f);
   }
   for(int k=0;k<6;k++){
    float b=s/.39f+k*tau/6;
    V c1=axis*cosf(b)+up*sinf(b);
    V ctr=p(s,.38f,.72f);
    cn.stroke(ctr+.11f*c1,ctr+.34f*c1,.041f,c(0x46455d));
   }
   box(s-.18f,s+.18f,.54f,.23f,.72f,1.04f,ink,steel);
   beam(s-.115f,s+.113f,.33f,1.06f,.033f,steel);
  }
  box(a-1.35f,a+1.36f,.77f,.49f,.55f,1.076f,c(0x292940),steel);
  box(a-.41f,a+.41f,.65f,.24f,.81f,1.09f,ink,steel);
  for(int k=0;k<3;k++)beam(a-.34f,a+.34f,.31f+.087f*k,1.1f,.042f,c(0x555066));
 }
 void pan(float s){
  V metal=c(0x30314a);
  box(s-1.16f,s+1.16f,4.105f,3.94f,-.65f,.65f,steel,c(0xeac19a));
  for(int k=0;k<2;k++){
   float z=k?.42f:-.42f;
   line(s-.16f,4.09f,z,s-1.35f,4.62f,z,.087f,joint);
   line(s-1.35f,4.62f,z,s-.09f,5.164f,z,.061f,ink);
   line(s+.36f,4.1f,z,s+1.46f,4.62f,z,.085f,metal);
   line(s+1.46f,4.62f,z,s+.061f,5.155f,z,.053f,ink);
   line(s-.68f,4.35f,z,s+.91f,4.36f,z,.022f,steel);
   line(s-1.35f,4.62f,z,s+1.46f,4.62f,z,.023f,ink);
   line(s-1.35f,4.62f,z,s-1.35f,4.66f,z,.11f,ink);
   line(s+1.46f,4.62f,z,s+1.46f,4.66f,z,.11f,ink);
  }
  for(int k:{-1,1}){
   line(s-.18f,5.17f,k*.91f,s-.19f,5.02f,k*1.16f,.044f,ink);
   line(s-.18f,5.17f,k*.91f,s+.18f,5.15f,k*.91f,.052f,ink);
   line(s+.18f,5.17f,k*.91f,s+.19f,5.02f,k*1.16f,.044f,ink);
  }
  line(s-.18f,5.186f,-.94f,s-.18f,5.186f,.91f,.06f,ink);
  line(s+.18f,5.186f,-.94f,s+.18f,5.186f,.91f,.06f,ink);
  line(s-.18f,5.216f,-.94f,s-.18f,5.216f,.91f,.022f,gloss);
 }
 V car_shader(V tex,float s,float h,float n,V2 pos,bool front,int k)const{
  float x=cam.frompixel(pos).x;
  float f=shadow(s,h,n);
  float dx=(x-1184.f)+49.f*(h-2.3f)+5.f*sinf(3.11f*s+1.1f);
  float sh=bell(dx,0,195.f);
  V base=tex;
  auto lit=mix(V(.68f,.66f,.85f),V(1.075f,.998f,.92f),f);
  float face=front?.87f:.94f;
  V co=base*lit*face+V(.035f,.028f,.115f)*(1-f);
  co*=1-.158f*sm(3.49f,3.67f,h);
  float window=sm(.048f,.18f,base.z-base.x)*sm(1.96f,2.05f,h)*sm(3.32f,3.04f,h);
  if(window>.012f){
   // Alternating reflections of clouds, roadside hedge and water, varying with the viewing ray.
   float xx=1530-x*.68f+236.f*t;
   float yy=181+(h-1.96f)*142.f-1.1f*xx*.016f;
   V patch=plate.sample(368+720*frac(xx/1900),yy);
   float patchiness=sm(.45f,.85f,lum(patch));
   float fragment=sm(-.2f,.65f,sinf(x*.074f-10.f*t+5*h)+.44f*sinf(x*.115f+3.4f*h-12.f*t));
   float weight=.11f+.16f*patchiness+.127f*fragment;
   V bright=mix(c(0x1f507f),patch,.42f)+V(.032f,.082f,.095f);
   co=mix(co,bright,weight*window);
   co+=V(.38f,.86f,1.3f)*window*(.13f*fragment+.063f*patchiness);
   co+=V(1,.87f,.53f)*(window*(.747f*bell(dx,0,24)+.39f*bell(dx,-57,7)+.34f*bell(dx,47,10)+.15f*sh));
   if(front)co+=V(.68f,.94f,1.13f)*(window*.17f);
  }
  float seam=bell(h,1.718f,.191f)+.35f*bell(h,3.16f,.069f);
  co+=V(1.f,.78f,.46f)*(sh*(.089f+.115f*seam)+.61f*seam*bell(dx,46,27.f));
  co+=V(.49f,.22f,.06f)*(f*(.08f*seam+.024f));
  float haze=sm(26,97,p(s,h,n).z);
  co=mix(co,c(0x83ade4),.047f+.149f*haze);
  return co;
 }
 void roof(float s,float h,int car){
  float tail=s-16.6f;
  V dark=c(0x393958),base=c(0x667692);
  V metal=mix(c(0x838da9),c(0xe0c8ac),cam.beam);
  for(int j=0;j<12;j++){
   float u0=j/12.f,u1=(j+1)/12.f;
   auto roofpoint=[&](float x,float u){return p(x,h+.284f*sinf(pi*u),-1.389f*cosf(pi*u));};
   auto mat=[&](float u){return mix(dark,metal,sm(.94f,.67f,u))*(.89f+.21f*bell(u,.57f,.112f));};
   cn.face(roofpoint(tail,u0),roofpoint(s,u0),roofpoint(s,u1),roofpoint(tail,u1),mat(u0),mat(u0),mat(u1),mat(u1));
   cn.triangle(roofpoint(s,.0f),roofpoint(s,u0),roofpoint(s,u1),dark,base,base);
  }
  beam(tail,s,h+.019f,1.378f,.053f,ink);
  beam(tail,s,h+.047f,1.361f,.022f,c(0xf7c091));
  beam(tail+.33f,s-.33f,h+.244f,.778f,.045f,dark);
  beam(tail+.38f,s-.36f,h+.264f,.77f,.025f,gloss);
  for(int j=0;j<4;j++){
   float q=s-2.1f-j*3.88f;
   if(car==0&&j==3)continue;
   float hh=h+.445f+(j%2==0?.035f:.0f);
   box(q-1.236f,q+1.264f,hh,h+.21f,-.784f,.784f,base,metal);
   box(q-1.143f,q+1.205f,hh+.047f,hh,-.765f,.765f,base,metal);
   for(int ii=-8;ii<=8;ii++){
    float a=q+ii*.122f;
    line(a,hh-.023f,.79f,a,hh-.163f,.79f,.042f,ink,.84f);
   }
   beam(q-.51f,q+.51f,hh+.049f,.77f,.026f,gloss);
   line(q+1.21f,hh+.037f,-.76f,q+1.21f,hh+.037f,.77f,.029f,gloss);
  }
  box(s-.44f,s-.19f,h+.33f,h+.22f,-.45f,.41f,base,metal);
  line(s-.319f,h+.329f,.12f,s-.319f,h+.666f,.12f,.055f,ink);
  if(!car)pan(tail+2.68f);
 }
 void car(float s,int k){
  float tail=s-16.6f;
  if(cam.proj(p(s+1.f,0,-2)).x<-250)return;
  float h=3.689f+.011f*sinf(s*2.9f+k*4.3f);
  float bottom=h-2.92f;
  V body=c(0xb51d33),shade=c(0x771333);
  box(tail+.095f,s-.081f,.79f,.558f,-1.201f,1.22f,joint,ink);
  // Underframe, buffers, brake cylinders and bogies
  wheels(s-2.67f);
  wheels(tail+2.72f);
  for(int j=0;j<5;j++){
   float q=s-4.32f-j*1.61f;
   box(q-1.39f,q,.724f,j%2?.25f:.17f,-.49f,1.037f,ink*1.21f,steel);
   for(int m=0;m<3;m++)beam(q-1.27f,q-.14f,.39f+.081f*m,1.046f,.021f,steel,.8f);
   line(q-1.28f,.23f,1.038f,q-1.28f,.64f,1.038f,.032f,steel);
  }
  box(s-.21f,s+.11f,.73f,.205f,-1.25f,1.21f,c(0x595069),steel);
  end(s+.11f,-1.25f,1.21f,.647f,.207f,c(0x50536a));
  end(s+.12f,-.7f,.7f,.71f,.212f,joint);
  box(s+.10f,s+.492f,.537f,.371f,-.201f,.201f,ink,steel);
  box(s+.41f,s+.536f,.588f,.327f,-.291f,.291f,ink,steel);
  for(int i=0;i<4;i++){
   float a=(i<2?-1:1)*(.51f+.16f*(i%2));
   line(s+.117f,.741f,a,s+.154f,.198f,a+.15f,.054f,ink);
   line(s+.159f,.357f,a,s+.14f,.258f,a+.3f,.052f,ink);
  }
  panel(tail,s,h,bottom,1.35f,body,shade);
  end(s,1.355f,-1.355f,h,bottom,body);
  // Wrap textures to the near side and a rounded cab.
  float b=.141f;
  auto sideShader=[&](V2 uv,V2 xy){
    V co=wall[k].uv(uv.x,uv.y);
    return RGBA{car_shader(co,tail+16.6f*uv.x,h-2.92f*uv.y,1.4f,xy,false,k),1};
  };
  cn.texquad(p(tail,h,1.4f),p(s-b,h,1.4f),p(s-b,bottom,1.4f),p(tail,bottom,1.4f),sideShader);
  auto faceShader=[&](V2 uv,V2 xy){
    V co=nose.uv(uv.x,uv.y);
    return RGBA{car_shader(co,s,h-2.92f*uv.y,1.4f-2.8f*uv.x,xy,true,k),1};
  };
  cn.texquad(p(s,h,1.4f-b),p(s,h,-1.4f+b),p(s,bottom,-1.4f+b),p(s,bottom,1.4f-b),faceShader);
  for(int j=0;j<6;j++){
   float a0=pi*j/12.f,a1=pi*(j+1)/12.f;
   auto corner=[&](float a,float hh){return p(s-b+b*sinf(a),hh,1.4f-b+b*cosf(a));};
   auto curve=[&](V2 uv,V2 xy){
    float edge=bell(uv.x,.4f,.192f);
    V co=mix(shade,c(0xff4634),.32f+.62f*edge);
    if(uv.y>.138f&&uv.y<.658f)co=mix(c(0xcf8659),c(0xffedc2),.42f+edge*.58f);
    if(uv.y>.67f&&uv.y<.68f)co=pale;
    return RGBA{co+gloss*.146f*edge,1};
   };
   cn.texquad(corner(a0,h),corner(a1,h),corner(a1,bottom),corner(a0,bottom),curve,{j/6.f,0},{(j+1)/6.f,0},{(j+1)/6.f,1},{j/6.f,1});
  }
  beam(tail,s-b,bottom,1.41f,.041f,ink);
  line(s,h,-1.27f,s,bottom,-1.27f,.034f,ink);
  line(s,bottom,1.282f,s,bottom,-1.281f,.029f,joint);
  roof(s,h,k);
  if(!k){
   for(int j:{-1,1}){
    V light=p(s+.012f,h-2.221f,.87f*j);
    V2 z=cam.proj(light);float m=cam.px(light);
    float glance=.74f+.22f*cosf(s*.8f)+.43f*bell(s,6,1.52f);
    cn.spark(z,.328f*m,.218f*m,V(1.f,.65f,.35f),glance*1.09f);
    cn.spark(z,.706f*m,.514f*m,V(1.04f,.42f,.11f),glance*.27f);
    cn.star(z,.62f*m,.106f,V(1,.894f,.7f),glance*.653f,.014f);
   }
   // Glass catches the sun for a fraction of a second.
   V q=p(s,h-.81f,1.35f);
   V2 xy=cam.proj(q);
   float r=cam.px(q);
   float e=bell(cam.frompixel(xy).x,1172.f,76);
   if(e>.016f){
    cn.star(xy,r*2.2f,.13f,V(1.33f,1.f,.62f),e*1.69f,.012f);
    cn.spark(xy,2.39f*r,.93f*r,V(1,.72f,.42f),.43f*e);
   }
  }
  for(int j=0;j<12;j++){
   float x=tail+2.47f+(j/6)*6.63f+(j%6)*.903f;
   V light=p(x,2.833f,1.404f);
   V2 z=cam.proj(light);float m=cam.px(light);
   float f=bell(cam.frompixel(z).x,1161.f,29);
   if(f>.012f){
    cn.spark(z,m*.83f,m*1.382f,V(1,.87f,.59f),f*.29f);
    cn.star(z,m*.969f,.13f,V(1,.888f,.63f),f*.97f,.023f);
   }
  }
 }
 void render(){
  wires();bridge();
  if(t>-.5f){
   float tail=first-16.6f;
   panel(tail-.615f,tail+.17f,3.53f,.53f,1.16f,ink,joint);
   for(int i=0;i<6;i++)line(tail-.063f*i,3.43f,1.197f,tail-.063f*i,.84f,1.197f,.027f,steel);
   car(first-16.99f,1);
   car(first,0);
  }
  foreground_rail();
 }
};
