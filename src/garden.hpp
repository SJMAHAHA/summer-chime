#pragma once
#include "sky.hpp"
struct Garden{
 Canvas& cn;
 const Cam& cam;
 float t,wind;
 Garden(Canvas& cn):cn(cn),cam(cn.cam),t(cam.t){
  wind=.48f+.5f*bell(t,.58f,.28f)+.9f*bell(t,1.52f,.38f)+1.08f*bell(t,2.31f,.41f)+.4f*bell(t,3.64f,.6f)+.78f*bell(t,4.61f,.38f);
 }
 inline V fixed(V2 q,float z,float time=4.15f)const{
  return Cam(960,540,time).at(q,z);
 }
 inline V flex(V p,float a,float b)const{
  float wave=t*4.85f+p.x*1.22f+p.z*.53f+p.y*.71f+b;
  return p+a*V(.434f*sinf(wave)+.414f*wind+.162f*sinf(2.32f*wave),.182f*cosf(wave)+.114f*cosf(wave*2.1f),.13f*sinf(1.53f*wave));
 }
 void verdure(V base,float R,Rand& g,int back){
  // Each clump has a blue occlusion layer, pools of local colour, and loose brushlike leaf marks catching the light.
  float s=cam.px(base);
  float ph=g.r()*pi;
  V2 o=cam.proj(flex(base,.037f,ph)),sunDir=norm(V2(.57f,-1));
  float radius=R*s;
  float value=g.rf(.78f,1.16f);
  float iso=g.rf(-.16f,.22f);
  V core=(back?c(0x102750):c(0x0d2452))*value;
  V mid=(back?c(0x157076):c(0x065560))*(value*.91f);
  V tip=(back?c(0x7aa840):c(0x47843c))*(value*1.04f);
  V rim=c(0xe4ea54)*value;
  if(cam.beam<.79f){tip*=.72f+.28f*cam.beam;rim*=.74f+.24f*cam.beam;}
  float xy=radius*.93f;
  cn.disk(o,xy,core);
  cn.disk(o+sunDir*radius*.396f,xy*.69f,mix(core,mid,.33f));
  int count=back?227:265;
  for(int i=0;i<count;i++){
   float th=g.rf(0,tau);
   V2 n=dir(th);
   float l=sqrtf(g.r());
   V2 d=n*l;
   float q=dot(d,sunDir)*.79f+iso;
   float a=g.rf(.049f,.194f)*(1.34f-.67f*i/count);
   V2 j=o+(d+V2(.06f*g.bi(),.08f*g.bi()))*radius;
   float value=q+g.rf(-.24f,.19f)+.11f*sinf(26*d.y+ph+.4f*d.x)+.09f*cosf(14*d.x+d.y*3.f);
   V col=mix(core,mid,sm(-.33f,.28f,value));
   col=mix(col,tip,sm(.29f,.72f,value));
   col=mix(col,rim,sm(.72f,1.19f,value));
   V2 fdir=dir(-.48f+g.rf(-1.04f,.69f)+.4f*n.x);
   float ll=radius*a;
   cn.line(j-fdir*ll*.52f,j+fdir*ll*.51f,ll*.485f,col,.89f);
   if(q>.12f&&i%2==0)cn.line(j+V2(0,-.22f*ll),j+fdir*ll*.79f,ll*.237f,col*1.22f,.78f);
  }
 }
 void trees(bool back){
  Rand g{back?336117u:911778u};
  for(int i=0;i<(back?24:18);i++){
   float x=-22+g.rf(0,1008),y=(back?834.f:871.f)+.083f*x+g.rf(0,66);
   if(i>14){x=1823-g.rf(0,386);y=(back?875:927)+g.rf(0,81);}
   float z=back?g.rf(69,74):g.rf(12,16);
   if(!back&&x>663&&x<1400)y+=25;
   for(int j=0;j<8;j++){
    float r=g.rf(13.f,38.f);
    V2 center(x+g.rf(-45,45),y+g.rf(-16,55));
    V p=fixed(center,z);
    if(cam.proj(p).y-r*cam.scale*1.3f>cam.H){continue;}
    Rand local{uint(4771+i*43178+j*55118)};verdure(p,z*r/FL,local,back);
   }
  }
 }
 // Serrated, curved, veined broad leaves. The two halves have different normals.
 void leaf(V base,V tip,float width,V sunlit,V shade,float rest,float twist,float waver,uint seed,bool glisten=true){
   Rand g{seed};
   V d=tip-base;
   V n=norm(cross(d,cam.eye-base));
   V l=norm(cross(n,d));
   V v1=norm(n*cosf(twist)+l*sinf(twist));
   float L=len(d);
   auto rib=[&](float k){
    return base+d*k+V(.019f,-.073f,.051f)*L*sinf(k*pi)*rest+n*(waver*L*sinf(k*pi)+.033f*L*sinf(tau*k));
   };
   float hot=sm(-.39f,.89f,cosf(twist+.34f))+g.rf(-.18f,.12f);
   V light=sunlit*max(.15f,min(1.3f,hot+.2f));
   V low=shade;
   V ml=mix(low,light,.33f);
   const int N=17;
   V a=base,b=base,m=base;
   float noiseAmp=g.rf(.4f,.88f);
   for(int i=1;i<=N;i++){
    float k=i/float(N);
    float w=width*powf(max(0.f,sinf(pi*(k+.089f*sinf(k*pi)))),.788f)*(1.f-.19f*k);
    V u1=v1+l*.16f*cosf(k*5.77f+twist);
    V o=rib(k);
    V shoulder=o-d*(.09f*sinf(k*pi))+l*(.14f*w*sinf(k*pi));
    V p=shoulder+u1*w*(1.f+g.rf(-.065f,.067f));
    V q=shoulder-u1*w*(1.f+g.rf(-.065f,.067f));
    V pl=mix(ml,light,.17f+.52f*k);
    V col=mix(low,ml,.45f+.49f*k);
    V hi=light*(.49f+.52f*k);
    float shadow=1.f-.067f*noiseAmp*(i%2);
    cn.face(m,o,p,a,col,pl*.76f,hi*shadow,hi*shadow);
    cn.face(m,o,q,b,col*.69f,col*.9f,pl*.91f,pl*.86f);
    if(i%3==1&&i<16){
     V e=rib(max(0.f,k-.22f));
     cn.stroke(e,p,width*.018f,hi*1.17f,.76f);
     cn.stroke(e,q,width*.015f,pl*1.09f,.68f);
    }
    cn.stroke(m,o,width*.022f,mix(ml,light,.56f)*1.33f,.84f);
    cn.stroke(a,p,width*.027f,light*1.21f,.84f);
    cn.stroke(b,q,width*.017f,shade,.7f);
    if(i>2&&i<N&&i%2==0){
     V e=p+.058f*w*v1+.041f*d;
     cn.triangle(p,e,a,hi,light,pl);
     e=q-.075f*w*v1+.036f*d;
     cn.triangle(q,e,b,pl,pl,col);
    }
    a=p;b=q;m=o;
   }
   if(glisten){
    for(int j=0;j<7;j++){
     float k=g.rf(.16f,.92f);
     float v=width*g.rf(-.58f,.68f)*sinf(k*pi);
     V pos=rib(k)+v*v1;
     V2 q=cam.proj(pos);
     float r=cam.px(pos)*width*g.rf(.011f,.048f);
     float gl=g.r();
     cn.disk(q,r*1.17f,low,.77f);
     cn.disk(q-V2(.1f,.12f)*r,r,mix(ml,light,.78f)*1.29f,.89f);
     cn.disk(q+V2(.25f,-.4f)*r,r*.54f,V(1.08f,1.12f,1.18f),.94f);
     float fl=bell(t,g.rf(.6f,5.4f),g.rf(.065f,.215f))*gl;
     if(fl>.42f)cn.star(q,r*14.6f,.2f,V(1.12f,1.17f,.93f),.53f*fl);
    }
   }
 }
 void hydrangea(V stem,float R,uint seed,bool purple){
  Rand g{seed};
  float variation=g.rf(.76f,1.11f);
  V core=(purple?c(0x261661):c(0x0b3587))*variation;
  V under=(purple?c(0x5e41bc):c(0x1751c2))*variation;
  V central=(purple?c(0xab78f7):c(0x3996ff))*variation;
  V edge=(purple?c(0xffc9ff):c(0x91efff))*variation;
  V white=V(1.16f,1.1f,1.17f)*variation;
  float px=cam.px(stem)*R;
  if(cam.proj(stem).y-px*1.3f>cam.H)return;
  cn.disk(cam.proj(stem),px*.92f,core);
  for(int j=0;j<91;j++){
   float lon=2.399963f*j+g.rf(-.073f,.073f);
   float a=clamp(.01f+j*.01079f,.01f,1.f);
   V2 n=dir(lon)*sqrtf(1-a*a);
   V normal=V(n.x,n.y,-a);
   V pos=stem+R*normal*g.rf(.88f,1.144f);
   float q=dot(normal,norm(V(.76f,-1.f,-.18f)))+g.rf(-.33f,.22f);
   float brightness=.57f*q+.18f*cam.beam+.34f;
   V ca=mix(core,under,sm(-.5f,.35f,brightness));
   V cb=mix(under,central,sm(-.15f,.62f,brightness));
   V cc=mix(central,edge,sm(.13f,.95f,brightness))*(.69f+.37f*sm(.02f,.39f,brightness));
   V pop=mix(cc,white,sm(.57f,1.23f,brightness));
   float size=g.rf(.147f,.241f)*R;
   float theta=g.rf(0,pi);
   V ux=norm(cross(normal,V(0,1,.03f))),uy=norm(cross(normal,ux));
   ux=norm(mix(V(1,0,0),ux,.62f));uy=norm(mix(V(0,-1,0),uy,.71f));
   for(int k=0;k<4;k++){
    float ang=theta+pi*.5f*k+g.rf(-.13f,.13f);
    V d=(ux*cosf(ang)+uy*sinf(ang))*size;
    V w=(uy*cosf(ang)-ux*sinf(ang))*size;
    float f=g.rf(.81f,1.29f);
    V e=pos+d*f+normal*(.19f*size);
    V x=pos+.7f*d+.523f*w+normal*(.23f*size),y=pos+.69f*d-.49f*w+normal*(.144f*size);
    V m=pos+.473f*d+normal*(.27f*size);
    V fin=pop*g.rf(.91f,1.12f);
    cn.triangle(pos,x,m,ca,cc,cb);
    cn.triangle(pos,m,y,ca,cb*.74f,cb);
    V z1=e-.086f*d+.3f*w,z2=e-.077f*d-.289f*w;
    cn.triangle(x,z1,m,cc,fin,cb);
    cn.triangle(y,z2,m,cb,cc,cb*.83f);
    cn.face(m,z1,e,z2,cb,fin,cc,cc);
    cn.stroke(z1,e,.043f*size,fin*1.12f);
    if(q>.15f)cn.stroke(z1,x,.045f*size,fin*1.13f,.95f);
   }
   cn.disk(cam.proj(pos),.108f*size*cam.px(pos),mix(ca,c(0xffeca9),sm(-.06f,.69f,brightness)),.94f);
  }
 }
 void flowers(){
  // Flower heads and layered leaves along the retaining bank.
  struct Entry{float x,y,z,R;bool amethyst;};
  const Entry pos[]={{141.f,847.f,3.8f,76,false},{-22,762,3.52f,63,true},{339,893,3.51f,49,true},{32,916,3.37f,82,true},{268,877,3.05f,68,false},{-98,775,2.83f,58,false},{65,808,2.67f,75,false},{153,942,2.35f,89,true},{406,965,2.47f,75,false},{1680,934,2.82f,66,true},{1767,879,2.71f,80,false}};
  for(int i=0;i<int(size(pos));i++){
   auto entry=pos[i]; float R=entry.z*entry.R/FL;
   Rand g{uint(19270+i*9124)};
   V c0=fixed({entry.x,entry.y},entry.z);
   c0=flex(c0,.22f*R,i*.47f);
   V stem=c0+V(-.42f,1.26f,.12f)*R;
   V root=stem+V(.08f,2,.72f)*R;
   cn.stroke(root,stem,R*.071f,c(0x112f47));
   cn.stroke(stem,c0,R*.068f,c(0x267152));
   for(int j=0;j<12;j++){
    float k=g.rf(0,.89f);
    float a=g.rf(-1.13f,.38f);
    V start=mix(stem,root,k);
    V d=V(cosf(a)*(j%2?1:-1),sinf(a),g.rf(-.81f,.83f));
    V end=flex(start+d*R*g.rf(1.39f,2.43f),.25f*R,g.rf(0,1.85f));
    float light=g.rf(.4f,1.13f);
    V lit=mix(c(0x279460),c(0xbce14b),sm(.58f,1.13f,light))*light;
    leaf(start,end,g.rf(.4f,.91f)*R,lit,c(0x0b2442),g.rf(-1,1),g.rf(-1.39f,1.44f)+.1f*sinf(t*4.53f+j),g.rf(-.22f,.22f),g.s*27);
   }
   hydrangea(c0,R,237371+i*423,entry.amethyst);
  }
 }

 void vines(bool left){
  // Vines above the veranda, kept to the very edge of the shot.
  float z=left?.742f:2.78f;
  if(left&&t>2.47f)return;
  V2 root=left?V2(-96,55):V2(1755,-68);
  float ref=left?0:4.93f;
  V start=fixed(root,z,ref);
  V2 endPt=left?V2(265,102):V2(1388,5);
  V end=fixed(endPt,z,ref);
  float R=z/FL;
  auto branch=[&](float f){
   V pos=mix(start,end,f)+V(0,50.f*R*sinf(2.64f*f),.013f*f);
   return flex(pos,14*R*f,.54f*f);
  };
  V a=start;
  for(int i=1;i<=21;i++){
   float u=i/21.f;
   V b=branch(u);cn.stroke(a,b,R*(19.f-14.43f*u),c(0x132543));a=b;
  }
  for(int i=0;i<8;i++){
   Rand g{uint(7111+i*123+(left?30:0))};
   float u=.14f+i*.103f;
   V base=branch(u);
   float side=left?1.f:-1.f;
   float size=R*(1.11f-u*.31f);
   V dx=V(side*g.rf(-22,124),g.rf(37,127)*(1.2f-u*.54f),g.rf(-45,36))*size;
   V peak=flex(base+dx,22*R*(.4f+.6f*u),.81f*i);
   cn.stroke(base,peak,3.9f*R,c(0x22404a));
   for(int j=0;j<7;j++){
    float part=(j+.1f)/7.f;
    V l=mix(base,peak,part),up=norm(cross(peak-base,V(0,0,1)));
    float angle=g.rf(-.91f,.91f);
    V direction=norm(up*(j%2?1.f:-1.f)+V(.44f*side,.51f,.08f)+norm(peak-base)*part);
    float length=g.rf(39.f,106.f)*size;
    V q=flex(l+direction*length,length*.294f,i*.61f+g.rf(-.61f,.61f));
    float v=g.rf(.33f,1.08f);
    V lit=mix(c(0x267669),c(0xd2f343),sm(.51,1,v));
    V col=mix(c(0x081941),lit,v);
    leaf(l,q,length*g.rf(.14f,.315f),col,c(0x09234a),1,angle+.217f*sinf(5.41f*t+i)+.113f*sinf(9.8f*t+j),g.rf(-.11f,.12f),7801+96*i+7*j,true);
   }
  }
 }
};
