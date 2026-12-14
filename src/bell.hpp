#pragma once
#include "sky.hpp"
Layer goldfish;
RGB tagArt;
void bell_assets(){
 read_rgba(goldfish,"assets/fish.rgba",1650,1050);
 read_rgb(tagArt,"assets/tanzaku.rgb",480,1616);
}
V refr(V v,V n,float ior){
 float k=-dot(v,n);
 float d=1-ior*ior*(1-k*k);
 return d<=0?ref(v,n):v*ior+n*(k*ior-sqrtf(d));
}
struct Bell{
 const Cam& cam;
 float t;
 float r=.044f;
 V axis,U,D,F,origin,clap,clapDir,bead,top,glassCam;
 V lightSource;
 float flex,turn,gust,angle,ring;
 static float pulse(float t){
  return .36f+.57f*bell(t,.46f,.33f)+.76f*bell(t,1.36f,.235f)+.84f*bell(t,2.06f,.39f)+.10f*sinf(11.f*t+.15f);
 }
 static float clapper(float t){
  return .068f+.278f*bell(t,.322f,.16f)-.245f*bell(t,.788f,.175f)+.295f*bell(t,1.205f,.169f)-.142f*bell(t,1.57f,.145f)+.25f*bell(t,1.949f,.237f);
 }
 Bell(const Cam& camera):cam(camera),t(cam.t){
  gust=pulse(t);
  float lean=.04f+.071f*sinf((t-.22f)*6.886f)+.033f*sm(.92f,1.41f,t);
  float z=.035f*cosf(6.9f*t+.82f);
  V hang=norm(V(sinf(lean),cosf(lean),z));
  origin=V(-.09f,-.235f,.396f)+.167f*hang;
  angle=-.064f+lean*1.29f-.049f*sinf(t*7.5f)+.047f*sinf(t*14.25f+.64f);
  flex=-.044f+z*.67f+.047f*sinf(t*6.85f);
  axis=norm(V(sinf(angle),cosf(angle),flex));
  turn=.027f-.176f*sinf(3.72f*t+.17f)-.18f*sm(.79f,1.68f,t);
  V side=norm(cross(axis,V(0,0,1)));
  D=axis;
  U=norm(side*cosf(turn)+cross(side,D)*sinf(turn)); F=cross(U,D);
  top=origin-r*D;
  clap=origin-D*(r*.965f);
  float delta=clamp(clapper(t),-.325f,.325f);
  clapDir=norm(D*cosf(delta)+side*sinf(delta)+V(0,0,.11f*sinf(t*6.52f+.74f)));
  bead=clap+clapDir*(r*1.731f);
  glassCam=(cam.eye-origin)/r;
  lightSource=norm(toSun+V(-.018f,.033f,0));
  ring=bell(t,.302f,.088f)+.7f*bell(t,1.179f,.09f);
 }
 V local(V p)const{return V(dot(p,U),dot(p,D),dot(p,F));}
 V world(V p)const{return U*p.x+D*p.y+F*p.z;}
 // Goldfish, blue reeds and little trapped air bubbles painted on the curved outer shell.
 RGBA enamel(V p)const{
  V n=local(p);
  float a=atan2f(n.x,-n.z),b=asinf(clamp(n.y,-1.f,1.f));
  float u=.5f+(a-.13f)/2.01f,v=.5f+(b-.112f)/1.17f;
  RGBA pat;
  if(u>0&&u<1&&v>.05f&&v<1){
   pat=goldfish.uv(u,v);
   pat.rgb*=V(1.03f,1.f,1.05f)*(.91f+.16f*sat(.61f+p.x*.5f-p.y*.42f));
  }
  float turn=a>0?a-tau:a;
  float u2=.5f-(turn+1.628f)/1.54f,v2=.5f+(b+.042f)/.96f;
  if(u2>=0&&u2<=1&&v2>0&&v2<1){
   RGBA fish=goldfish.uv(u2,v2);
   pat.over(fish);
  }
  float u3=.5f+(a-2.315f)/1.49f,v3=.5f+(b-.05f)/.88f;
  if(u3>0&&u3<1&&v3>0&&v3<1){
   RGBA fish=goldfish.uv(u3,v3);
   fish.rgb=V(.52f*fish.rgb.z,.55f*fish.rgb.x,.58f*fish.rgb.x+.32f*fish.rgb.z);
   pat.over(fish*.81f);
  }
  float flt=.0035f*(fnoise(a*58,b*57)-.5f);
  if(b>.307f){
   float line=.637f+.072f*sinf(5*a+.627f)+.029f*sinf(8*a+.177f)+flt;
   float dif=b-line;
   float wave=sm(.006f,.001f,fabsf(dif)-(.005f+.004f*sinf(12*a+.1f)));
   float break1=sm(.37f,.64f,.6f+.52f*sinf(a*7-.51f)+.14f*sinf(a*18));
   pat.blend(c(0x2475b4),wave*break1*.86f);
   pat.blend(V(1.1f,1.13f,1.16f),sm(.005f,.001f,fabsf(dif-.017f)-.005f)*break1*.91f);
   dif-=.046f+.02f*sinf(10*a);
   pat.blend(c(0xf2ffff),sm(.009f,.002f,fabsf(dif))*sm(-.15f,.43f,sinf(a*10))*.92f);
  }
  // Hand-drawn arcs of pond grass.
  float aa=a>2.72f?a-tau:a;
  for(int j=0;j<4;j++){
   float base=j==0?-.77f:(j==1?1.27f:(j==2?-2.64f:2.13f));
   if(fabsf(aa-base)>.43f)continue;
   for(int k=0;k<5;k++){
    float amp=.163f+.046f*(k-2);
    float tt=(.84f-b)/(.57f+.325f*cosf(3.1f*k+.75f*j)+.093f*sinf(k*2.3f));
    if(tt<=0||tt>=1)continue;
    float q=sin(tt*pi);
    float slender=.011f+.009f*(1.f+cosf(k*5.f));
    float dis=aa-base+.079f*(k-2)*tt+amp*q*sinf(tt*4.6f+1.38f*j+.82f*k)+flt;
    float w=slender*q*(1+.34f*sinf(10*tt+k));
    V co=mix(c(0x123e94),c(0x00c9c1),tt*.8f+.22f*cosf(k*5.f));
    float alpha=sm(.004f,-.003f,fabsf(dis)-w);
    pat.blend(co,alpha*.88f);
    pat.blend(c(0x9affff),alpha*sm(.29f,.92f,dis/(w+1e-5f))*.83f);
   }
  }
  struct Bubble{float a,b,r;};
  constexpr Bubble dots[]={
   {-.522f,.056f,.040f},{-.618f,-.059f,.026f},{-.604f,-.194f,.071f},{-.386f,-.253f,.022f},{-.483f,-.373f,.031f},{-.452f,-.441f,.013f},
   {-.28f,.455f,.029f},{-.15f,.525f,.013f},{.32f,.542f,.037f},{.424f,.619f,.022f},{.76f,.432f,.019f},
   {.869f,-.353f,.053f},{.992f,-.441f,.02f},{.70f,-.458f,.026f},{1.044f,.46f,.069f},{1.252f,.141f,.05f},{1.15f,-.032f,.017f},
   {.396f,-.28f,.022f},{.36f,-.41f,.029f},{.433f,-.50f,.012f},{-.966f,.125f,.047f},{-1.029f,.256f,.026f},
   {1.6f,-.139f,.036f},{1.74f,-.250f,.073f},{1.85f,-.48f,.054f},{-1.52f,.382f,.07f},{-1.74f,.391f,.026f}
  };
  for(auto dot:dots){
   if(fabsf(dot.a-a)>dot.r*1.3f)continue;
   float x=a-dot.a,y=b-dot.b,ds=sqrtf(x*x+y*y);
   if(ds>dot.r+.006f)continue;
   float v=sm(.004f,-.001f,ds-dot.r);
   pat.blend(c(0xaeffff),v*.18f);
   pat.blend(c(0xf6ffff)*1.21f,v*(.65f+.23f*(y-x)/dot.r)*sm(.005f,-.001f,fabsf(ds-dot.r+.0045f)-.005f));
   pat.blend(c(0xffffff)*1.34f,sm(.004f,-.002f,len(V2(x+dot.r*.39f,y+dot.r*.41f))-dot.r*.23f));
  }
  return pat;
 }
 V gold(float v,float u)const{
  float band=sm(-1.f,-.18f,u)-sm(.22f,.83f,u);
  V co=mix(c(0x653246),c(0xf19536),.3f+band*.69f);
  co=mix(co,c(0xffef99),sm(.02f,.65f,u));
  co+=V(1.36f,1.08f,.66f)*(bell(u,.51f,.078f)+.55f*bell(u,-.62f,.06f)+.3f*bell(u,.91f,.074f));
  co*=.91f+.12f*cosf(v*12.f+2*u);
  return co;
 }
 V inside(V rayO,V rayD,V col)const{
  // Intersect the two red silk strands and the hardwood striker.
  V a=(clap-origin)/r;
  V v=rayO-a;V chord=norm(cross(rayD,clapDir));
  float proj=dot(rayD,clapDir);
  float s=(dot(v,clapDir)-proj*dot(v,rayD))/(1-proj*proj);
  if(s<-.014f||s>1.985f)return col;
  float u=dot(v,chord),d=fabsf(u);
  float w=.0188f;
  bool knob=false;V color;
  if(s<.15f){
   w=s<.083f?.083f:.049f;
   color=s<.09f?gold(.9f,-u/w)*.81f:mix(c(0xba5c3a),c(0xffda84),.67f);
  }else if(s>1.352f&&s<1.985f){
   float a1=stepf(1.352f,1.985f,s);
   w=(.088f+.045f*a1)*sm(0,.11f,a1)*sm(1.f,.93f,a1);
   if(d>w+.005f)return col;
   float f=-u/max(.001f,w);
   color=mix(c(0x48203f),c(0xdf5731),sm(-.62f,.86f,f));
   color+=V(.54f,.43f,.29f)*bell(f,.68f,.094f)+V(.24f,.16f,.16f)*bell(f,-.69f,.12f);
   color*=.92f+.079f*cosf(20*f+4*s)+.056f*sinf(65*f+s);
   if((a1>.08f&&a1<.18f)||(a1>.81f&&a1<.9f))color=gold(s,f);
   if(fabsf(a1-.24f)<.018f||fabsf(a1-.775f)<.014f)color=c(0xffc063);
   if(a1>.957f)color=c(0x5b2138);
   knob=true;
  }else{
   color=mix(c(0x691039),c(0xff562f),sm(-.85f,.62f,-u/w));
   color+=V(.39f,.22f,.14f)*bell(-u/w,.69f,.13f);
   if(s>1.983f)color=c(0xc01729);
  }
  return mix(col,color,sm(.003f,-.002f,d-w));
 }
 V beyond(V d,V2 uv,const RGB& bg)const{
  if(d.z<.35f){
   return mix(c(0x68c6ff),c(0x263965),sm(-.36f,.24f,d.y));
  }
  V2 coord=cam.plate(d);
  V2 xy=cam.screen(coord);
  float margin=min(min(xy.x,xy.y),min(cam.W-xy.x,cam.H-xy.y));
  V far=sharpp.sample(coord);
  V p=mix(far,bg.sample(xy),sm(0,9,margin)*.61f);
  return p;
 }
 V glint(V n,V d,float mu,V col,V2 uv)const{
  // Reflect a blue canopy, openings in the eaves and the brilliant sun.
  V R=ref(d,n);
  float rim=1-sat(mu);
  float fres=.044f+.93f*p4(rim);
  V rfl=mix(c(0x166af3),c(0x92efff),.6f+.36f*R.y);
  if(R.z>0)rfl=mix(rfl,plate.sample(cam.plate(R)),sm(.2f,.86f,R.z));
  float u=atan2f(R.x,-R.z),v=asinf(clamp(R.y,-1.f,1.f));
  float land=sm(.05f,.23f,v+.08f*sinf(u*2)+.032f*sinf(u*18));
  rfl=mix(rfl,c(0x062957),land*.84f);
  float eave=sm(.005f,-.021f,v+.51f-.18f*cosf(u*2.2f+.3f));
  float eave2=sm(.05f,-.018f,v+.83f-.16f*cosf(u*2.f-.46f));
  rfl=mix(rfl,c(0x142371),eave*(.48f+eave2*.4f));
  float shaft=.88f*bell(u,-1.072f,.27f)*bell(v,-.37f,.28f)+.57f*bell(u,.79f,.62f)*bell(v,-.36f,.16f);
  float stripe=sm(.066f,.014f,fabsf(v+.525f-.21f*cosf(u*2.16f+.3f)))*sm(.58f,1.09f,fabsf(u+.15f));
  float edge=sm(.076f,.0f,mu),ridge=bell(mu,.245f,.046f);
  col=mix(col,V(.055f,.62f,.90f),.17f*(1-mu));
  col=mix(col,rfl,.085f+.82f*fres+.096f*(eave+land)+.06f*ridge);
  col+=V(.55f,.86f,1.05f)*((.8f*stripe+shaft)*(.19f+.18f*rim)+.21f*ridge);
  // Bold cell-animation specular shapes with several fine streaks trailing off.
  float axis=u+1.01f;
  float dy=v+.562f+.092f*axis;
  float blob=sq(axis/.304f)+sq(dy/.098f);
  float sp=.655f*sm(1.12f,.82f,blob);
  sp+=sm(1.1f,.79f,sq((axis-.36f)/.066f)+sq((dy+.028f)/.044f));
  sp+=.75f*sm(1.1f,.78f,sq((axis+.5f)/.112f)+sq((dy-.024f)/.043f));
  sp+=.16f*bell(axis,0,.65f)*bell(dy,0,.21f);
  sp+=.63f*sm(1.21f,.82f,sq((u-.72f)/.247f)+sq((v+.454f+.07f*(u-.72f))/.033f));
  sp+=.48f*sm(1.31f,.79f,sq((u-.32f)/.09f)+sq((v+.44f)/.024f));
  sp+=.6f*sm(1.29f,.92f,sq((u+1.72f)/.031f)+sq((v-.5f)/.332f));
  V S=lightSource;
  float shine=max(0.f,dot(R,S)),m=dot(n,S);
  col+=V(1,.90f,.63f)*(.46f*p64(shine)+.97f*p256(shine)+3.53f*p16(p256(shine)));
  col+=V(.98f,1.06f,1.09f)*sp;
  float linel=sm(.023f,.003f,fabsf(mu-.32f))*sm(-.04f,.25f,-n.x)*sm(-.64f,-.18f,n.y);
  col+=V(.36f,1.f,1.09f)*linel*.62f;
  col+=V(.39f,1.1f,1.34f)*bell(mu,.133f,.037f)*(.35f+.32f*sm(.12f,.32f,-n.y));
  col=mix(col,c(0x123876),edge*.79f);
  return col;
 }

 RGBA glass(V d,V2 uv,const RGB& bg)const{
  const float cut=.727f, r2=.962f;
  V O=glassCam;
  float halfb=-dot(O,d),dis=halfb*halfb+1-len2(O);
  if(dis<.0f)return {};
  float mu=sqrtf(dis);
  V n=O+d*(halfb-mu);
  V far_n=O+d*(halfb+mu);
  float near_y=dot(n,D),far_y=dot(far_n,D);
  if(near_y>cut&&far_y>cut)return {};
  bool front=near_y<cut;
  V i=d,p=n;
  if(front){
   V k=refr(d,n,.6785f);
   float b=-dot(k,n);
   float len=b-sqrtf(max(0.f,b*b-1+r2*r2));
   p=n+k*len;
   i=refr(k,p/r2,1.474f);
  }
  // Far wall of the transparent shell
  float l=-dot(p,i);
  float det=l*l+r2*r2-len2(p);
  float rad=sqrtf(max(0.f,det));
  V q=p+i*(l+rad);
  float qy=dot(D,q);
  bool farwall=det>0&&qy<cut;
  V final=i,last=q;
  if(farwall){
   V t1=refr(i,-q/r2,.6785f);
   float b=dot(t1,q);
   last=q+t1*(sqrtf(max(0.f,b*b+1-r2*r2))-b);
   final=refr(t1,-last,1.474f);
  }
  float inner_rim=sm(.064f,0.f,fabsf(qy-cut)),outer_rim=sm(.076f,0.f,fabsf(near_y-cut));
  V col=beyond(final,uv,bg);
  if(farwall){
   col=mix(col,V(.26f,.72f,1.02f),.115f+.46f*p4(1-rad));
   RGBA paint=enamel(last);
   col=(paint*.58f).on(col);
   col+=V(.13f,.25f,.28f)*bell(rad,.31f,.095f);
  }
  if(inner_rim>0){
   V dark=mix(c(0x123876),c(0x15c6ed),sm(-.06f,.015f,qy-cut));
   dark+=V(.75f,1.f,1.15f)*bell(qy,cut-.016f,.009f);
   col=mix(col,dark,.77f*inner_rim);
  }
  col=inside(p,i,col);
  if(front){
   float blue=sm(.83f,.21f,mu);
   col=mix(col*V(.951f,.995f,1.025f),V(.064f,.63f,1.13f),.019f+.166f*blue);
   col+=V(.03f,.32f,.51f)*bell(mu,.45f,.102f)*(.62f+.38f*n.y);
   col+=V(.073f,.058f,.016f)*gauss((n.x+.53f)/.18f)*gauss((n.y-.51f)/.25f);
   col=enamel(n).on(col);
   col=glint(n,d,mu,col,uv);
  }
  if(outer_rim>0){
   V dark=mix(c(0x124487),c(0x34d2fa),sm(-.075f,-.031f,near_y-cut));
   float b=dot(n,U);
   dark+=V(.58f,.97f,1.2f)*(bell(near_y,cut-.035f,.0085f)+bell(near_y,cut-.012f,.0039f));
   dark+=V(.96f,.89f,.66f)*(bell(b,.33f,.149f)+bell(b,-.542f,.12f))*.62f;
   dark=mix(dark,c(0x03377f),sm(-.008f,0.f,near_y-cut)*.73f);
   col=mix(col,dark,.92f*outer_rim*(front?1.f:.1f));
  }
  return {col,1};
 }
 void cord(Canvas& cn,V a,V b,float radius,bool loop=false,float white=.0f)const{
  V2 p=cam.proj(a),q=cam.proj(b);
  V2 axis=norm(q-p);
  float lenp=len(q-p),rad=radius*.5f*(cam.px(a)+cam.px(b)),R=rad+.8f;
  cn.region(min(p.x,q.x)-R,max(p.x,q.x)+R,min(p.y,q.y)-R,max(p.y,q.y)+R,[&](int x,int y,RGBA& k){
   V2 e=V2(x,y)-p;
   float d=dot(e,axis);
   float l=len(e-axis*clamp(d,0.f,lenp));
   if(l>R)return;
   float h=cross(e,axis)/rad;
   float t=d/rad;
   float metal=cosf(4.18f*t+2.9f*h);
   float braid=.83f+.161f*metal;
   V col=mix(c(0x540c30),c(0xfc2325),sm(-1.f,.66f,h+metal*.19f));
   col=mix(col,c(0xff7841),sm(.44f,.8f,h));
   col=mix(col,c(0xfbf8bf),white);
   col*=braid;
   col+=V(.66f,.53f,.38f)*(bell(h,.77f,.145f)*sm(-1,.19f,metal)+.47f*bell(h,-.59f,.1f));
   col=mix(col,c(0x3f1035),sm(.81f,1.f,fabsf(h))*.46f);
   k.blend(col,sat(R-l-.2f));
  });
 }
 void marble(Canvas& cn,V pos,float rad,int material=0) const{
  V2 p=cam.proj(pos);float R=cam.px(pos)*rad;
  cn.region(p.x-R-1,p.x+R+1,p.y-R-1,p.y+R+1,[&](int x,int y,RGBA& k){
   V2 u=(V2(x,y)-p)/R;float r2=len2(u);
   if(r2>1.f+.89f/R)return;
   float z=sqrtf(max(1e-5f,1-r2));
   V col=material==1?mix(c(0x290b35),c(0xe82d19),sm(-.96f,.47f,u.x-.37f*u.y)):gold(u.y,u.x);
   if(material==2){
    col=mix(c(0x054b98),c(0x6ffbff),sm(-.81f,.91f,u.x+.57f*u.y));
    col+=V(.39f,.48f,.60f)*bell(z,.47f,.21f);
   }
   col*=.76f+.33f*z;
   col+=V(1.51f,1.39f,1.22f)*gauss(len(u-V2(.39f,-.43f))/.192f);
   col+=V(.66f,.59f,.49f)*gauss(len(u-V2(-.57f,-.22f))/.169f);
   col+=V(.73f,.66f,.55f)*bell(z,.28f,.12f)*sat(.64f+u.x*.82f-u.y*.26f);
   col=mix(col,c(0x331b49),sm(.3f,0,z)*.49f);
   k.blend(col,sat(R*(1-sqrtf(r2))+.58f));
  });
 }
 void collar(Canvas& cn)const{
  V post=V(-.09f,-.235f,.396f);
  V a=top-D*.0083f;
  V strand=norm(cross(a-post,cam.eye-top));
  cord(cn,post-strand*.00058f,a-strand*.0006f,.00096f);
  cord(cn,post+strand*.0006f,a+strand*.00060f,.00091f);
  marble(cn,top-D*.0185f,.0036f,1);
  marble(cn,top-D*.0130f,.0029f,0);
  marble(cn,top-D*.0066f,.0050f,2);
  marble(cn,top-D*.002f,.00315f,0);
  V J=U*.0051f,K=D*.0023f;
  V tie=top-D*.0127f;
  for(int k:{-1,1}){
   V last=tie;
   for(int s=1;s<=29;s++){
    float t=tau*s/29;
    V z=tie+J*(k*(1.f-cosf(t))*.79f)+K*(sinf(t)*1.08f-(1-cosf(t))*.43f)+F*(sinf(t)*.0012f);
    cord(cn,last,z,.00071f);
    last=z;
   }
  }
  marble(cn,tie-F*.0022f,.00236f,1);
 }
 V flutter(float f)const{
  float tt=t-.165f*f;
  float wind=pulse(tt+.1f);
  float rx=.568f+.79f*(wind-.43f)+.112f*sinf(10.4f*tt+.28f)+.108f*f*sinf(6.81f*t-9.21f*f);
  float ry=-.154f+.29f*sinf(6.27f*tt+.89f)+.123f*cosf(11.63f*tt-3.21f*f);
  return norm(V(sinf(rx),cosf(rx),ry));
 }
 void paper(Canvas& cn)const{
  V hangDir=norm(mix(clapDir,flutter(0),.64f));
  V a=bead+clapDir*.009f,b=a+.033f*hangDir;
  V vec=flutter(0);
  int segments=65;
  V follow=b-vec*.0078f;
  struct Row{V l,r;float light;};
  Row prev; V nail;
  for(int i=0;i<=segments;i++){
   float u=i/float(segments);
   vec=flutter(u);
   if(i)follow+=vec*(.148f/segments);
   V side=norm(cross(vec,V(0,0,1)));
   float twist=-.38f+.83f*cosf(t*5.74f+u*2.5f+.27f)+.3f*sinf(u*5.11f-7.31f*t);
   V span=side*cosf(twist)+cross(side,vec)*sinf(twist);
   float w=.0219f;
   V n=cross(span,vec);
   float lit=1.f-.138f*sinf(twist*.9f)-.11f*(.5f-.5f*dot(n,toSun))-.14f*sm(.34f,.04f,u)+.076f*sinf(5.25f*u-t*4.34f);
   Row cur{follow-w*span,follow+w*span,lit};
   if(i){
    float u0=(i-1)/float(segments);
    auto shade=[&](V2 tex,V2 xy){
     V art=tagArt.uv(tex.x,tex.y);
     float light=mix(prev.light,cur.light,(tex.y-u0)*segments);
     float fiber=.53f*noise(40.f*tex.x+2,123*tex.y)+.47f*noise(100*tex.x,695*tex.y);
     float wisp=sm(.835f,.965f,fiber),k=.19f*bell(tex.x,.99f,.108f)+.085f*bell(tex.x,.04f,.083f);
     art*=V(1.01f,1.f,1.04f)*(light+(fiber-.5f)*.108f);
     art+=V(1.f,.86f,.63f)*(k+.24f*wisp+.023f);
     return pre(art,.946f);
    };
    cn.texquad(prev.l,prev.r,cur.r,cur.l,shade,{0,u0},{1,u0},{1,u},{0,u});
    cn.stroke(prev.l,cur.l,.00025f,c(0x305a81),.57f);
    cn.stroke(prev.r,cur.r,.00043f,V(1.4f,1.24f,.94f),.94f);
   }else cn.stroke(cur.l,cur.r,.00031f,V(.77f,.54f,.37f),.53f);
   prev=cur;
  }
  cord(cn,a-clapDir*.0045f,b,.00069f);
  marble(cn,b-hangDir*.0042f,.00178f,1);
  marble(cn,a+hangDir*.006f,.00245f,0);
 }
 void render(Canvas& cn,const RGB& bg)const{
  if(t>2.87f)return;
  paper(cn);
  collar(cn);
  V2 pos=cam.proj(origin);
  float rad=cam.px(origin)*r;
  int lo=max(0,int(pos.x-rad*1.47f)),hi=min(cam.W-1,int(pos.x+rad*1.48f));
  int u=max(0,int(pos.y-rad*1.29f)),v=min(cam.H-1,int(pos.y+rad*1.2f));
  #pragma omp parallel for schedule(dynamic,6)
  for(int y=u;y<=v;y++)for(int x=lo;x<=hi;x++){
   V2 p=cam.frompixel(x,y);V d=cam.ray(p);
   RGBA k=glass(d,p,bg);
   if(k.a<.5f&&y>pos.y+rad*.14f){V wood=inside(glassCam,d,V(-10.f));if(wood.z>-.5f)k={wood,1};}
   cn.img.at(x,y).over(k);
  }
  // Highlight at the point reflected from the sun, iterated for a finite camera distance.
  V off;
  for(int i=0;i<5;i++){V towards=norm(cam.eye-origin-r*off);off=norm(towards+lightSource);}
  V2 spot=cam.proj(origin+r*off);
  float gl=.37f+.93f*ring+.53f*bell(t,.724f,.12f)+.34f*bell(t,1.46f,.15f);
  cn.star(spot,rad*(.23f+.27f*gl),.063f+.2f*sinf(t*4.03f),V(1.12f,.93f,.62f),gl*.96f,.0093f);
  cn.spark(spot,.45f*rad,.42f*rad,V(1.04f,.68f,.22f),gl*.29f);
  if(ring>.02f){
   V2 glit=cam.proj(top-D*.0132f+U*.0017f);
   cn.star(glit,rad*.132f,.17f,V(1.12f,.83f,.56f),ring*.9f);
  }
 }
};
