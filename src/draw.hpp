#pragma once
#include "math.hpp"
// Optical axis is +Z. All lengths are metres except for plate space.
const V2 center(836.f,622.f),sun(1206.5,356.f);
const float FL=1360;
const V toSun=norm(V(sun.x-center.x,sun.y-center.y,FL));
inline float ramp(float x,float d){
 if(x<0)return 0;
 if(x<d)return x*x/(2*d);
 return x-d*.5f;
}
struct Cam{
 int W,H;
 float t,scale,iw,viewW,focus,shutter,flare,beam;
 V eye;
 V2 origin,uvcenter;
 Cam(int w,int h,float t):W(w),H(h),t(t){
  float look=sm(.15f,5.4f,t);
  float turn=.77f*sm(.48f,3.95f,t)+.23f*sm(-.65f,5.9f,t);
  float lift=sm(1.38f,4.82f,t);
  eye={.0115f*t+.272f*ramp(t-.96f,1.15f)-.146f*ramp(t-3.45f,2.2f),
     -.0045f*t-.087f*lift, .011f*t+.13f*look};
  viewW=1302.f+200.f*sm(.33f,4.9f,t);
  uvcenter={684+198*turn,481+30*sm(.42f,2.55f,t)-38*lift};
  origin=uvcenter-V2(viewW*.5f,viewW*H/W*.5f);
  scale=W/viewW;iw=1/scale;
  focus=.87f*ease(.81f,2.26f,t)+.13f*sm(.58f,2.58f,t);
  shutter=(1.f-focus)*12.8f;
  flare=.58f+.3f*sm(1,2.65,t)+.25f*bell(t,2.56f,.52f)+.2f*bell(t,4.3f,.28f);
  beam=.08f+.9f*sm(.55f,3.5f,t)-.13f*sm(4.15f,5.65f,t);
 }
 inline V2 plate(V d)const{return center+d.xy()*(FL/d.z);}
 inline V2 screen(V2 uv)const{return (uv-origin)*scale-V2(.5f,.5f);}
 inline V2 frompixel(float x,float y)const{return origin+V2(x+.5f,y+.5f)*iw;}
 inline V2 frompixel(V2 p)const{return frompixel(p.x,p.y);}
 inline V2 proj(V p)const{return screen(plate(p-eye));}
 inline V ray(V2 uv)const{return norm(V(uv.x-center.x,uv.y-center.y,FL));}
 inline float px(V p)const{return FL*scale/(p.z-eye.z);}
 inline V at(V2 uv,float z)const{return eye+V(uv.x-center.x,uv.y-center.y,FL)*(z/FL);}
};
struct Canvas{
 Layer &img;const Cam& cam;
 Img<float> zbuf;
 int w,h;
 Canvas(Layer& layer,const Cam& cam,bool depth=false):img(layer),cam(cam),zbuf(depth?layer.w:0,depth?layer.h:0),w(layer.w),h(layer.h){}
 template<typename F>inline void region(float x0,float x1,float y0,float y1,F f){
  if(x1<0||x0>=w||y1<0||y0>=h)return;
  int l=max(0,int(x0)),r=min(w-1,int(x1)),u=max(0,int(y0)),b=min(h-1,int(y1));
  for(int y=u;y<=b;y++)for(int x=l;x<=r;x++)f(x,y,img.at(x,y));
 }
 inline void line(V2 a,V2 b,float radius,V col,float opacity=1){
  if(radius<.001f)return;
  V2 d=b-a;float ls=len2(d);if(ls<.0001f)return;
  float inv=1.f/ls,edge=radius+.65f;
  float m=radius<.5f?2*radius:1;
  auto stroke=[&](int x,int y,RGBA& p){
   V2 e=V2(x,y)-a;
   float q=len2(e-d*sat(dot(e,d)*inv));
   if(q<edge*edge)p.blend(col,opacity*min(m,sat(radius+.55f-sqrtf(q))));
  };
  // Limit the work to the principal axis span for long catenaries.
  if(fabsf(d.x)>40&&fabsf(d.y)>8&&fabsf(d.x)>=fabsf(d.y)){
   for(int x=max(0,int(min(a.x,b.x)-edge));x<=min(w-1,int(max(a.x,b.x)+edge));x++){
    float q=(x-a.x)/d.x,yo=a.y+q*d.y;
    for(int y=max(0,int(yo-edge*1.6f));y<=min(h-1,int(yo+edge*1.6f));y++)stroke(x,y,img.at(x,y));
   }
  }else if(fabsf(d.y)>40&&fabsf(d.x)>8){
   for(int y=max(0,int(min(a.y,b.y)-edge));y<=min(h-1,int(max(a.y,b.y)+edge));y++){
    float q=(y-a.y)/d.y,xo=a.x+q*d.x;
    for(int x=max(0,int(xo-edge*1.6f));x<=min(w-1,int(xo+edge*1.6f));x++)stroke(x,y,img.at(x,y));
   }
  }else region(min(a.x,b.x)-edge,max(a.x,b.x)+edge,min(a.y,b.y)-edge,max(a.y,b.y)+edge,stroke);
 }
 inline void stroke(V a,V b,float diameter,V col,float alpha=1){
  if(a.z<=cam.eye.z||b.z<=cam.eye.z)return;
  line(cam.proj(a),cam.proj(b),diameter*.25f*(cam.px(a)+cam.px(b)),col,alpha);
 }
 inline void disk(V2 o,float r,V col,float opacity=1){
  float e=r+.6f,m=min(1.f,r*r*3.14f);
  region(o.x-e,o.x+e,o.y-e,o.y+e,[&](int x,int y,RGBA& p){
   float q=len2(V2(x,y)-o);if(q<e*e)p.blend(col,opacity*min(m,sat(r+.53f-sqrtf(q))));
  });
 }
 inline void spark(V2 o,float rx,float ry,V col,float growth=1){
  if(rx<=0||ry<=0)return;
  float dx=rx*2.9f+1,dy=ry*2.9f+1;
  region(o.x-dx,o.x+dx,o.y-dy,o.y+dy,[&](int x,int y,RGBA& p){
   float r=sq((x-o.x)/rx)+sq((y-o.y)/ry);
   if(r<8)p.rgb+=col*(expf(-r)*growth);
  });
 }
 inline void star(V2 o,float r,float a,V col,float energy=1,float breadth=.026f){
  float rad=r*1.35f;
  if(r<=0)return;
  V2 u=dir(a)/r;
  region(o.x-rad,o.x+rad,o.y-rad,o.y+rad,[&](int x,int y,RGBA& p){
   V2 q=V2(x,y)-o;
   float U=fabsf(dot(q,u)),T=fabsf(cross(q,u)),st=min(U,T),lt=max(U,T);
   float w=breadth*.55f+(breadth*1.7f)/(1.f+lt*13.f)+.36f/r;
   float shine=gauss(st/w)*expf(-lt*3.2f)*sm(1.3f,.73f,lt);
   float d2=U*U+T*T;
   p.rgb+=col*(energy*(shine*1.4f+.75f*expf(-d2*77.f)+.18f*expf(-d2*7.f)));
  });
 }
 template<typename F> inline void tri(V2 p0,V2 p1,V2 p2,F f){
  V2 a=p1-p0,b=p2-p0;float cr=cross(a,b);if(fabsf(cr)<1e-5f)return;
  V2 du=-b.perp()/cr,dv=a.perp()/cr;
  float left=min({p0.x,p1.x,p2.x}),right=max({p0.x,p1.x,p2.x});
  float top=min({p0.y,p1.y,p2.y}),bottom=max({p0.y,p1.y,p2.y});
  if(left>=w||right<0||top>=h||bottom<0)return;
  int x0=max(0,int(ceilf(left))),x1=min(w-1,int(right)),y0=max(0,int(ceilf(top))),y1=min(h-1,int(bottom));
  for(int y=y0;y<=y1;y++){
   int l=x0,r=x1;
   if(x1-x0>45&&bottom-top>15){
    float lf=1e8f,rt=-1e8f;
    auto span=[&](V2 p,V2 q){
     if(y<min(p.y,q.y)||y>max(p.y,q.y))return;
     if(q.y==p.y){lf=min(lf,min(p.x,q.x));rt=max(rt,max(p.x,q.x));return;}
     float x=p.x+(q.x-p.x)*((y-p.y)/(q.y-p.y));lf=min(lf,x);rt=max(rt,x);
    };
    span(p0,p1);span(p1,p2);span(p2,p0);l=max(l,int(lf)-1);r=min(r,int(rt)+1);
   }
   for(int x=l;x<=r;x++){
    V2 d=V2(x,y)-p0;float u=dot(du,d),v=dot(dv,d);
    if(min(u,v)>=-1.e-5f&&u+v<=1.00001f)f(x,y,1.f-u-v,u,v);
   }
  }
 }
 inline void triangle(V a,V b,V d,V ca,V cb,V cd,float op=1){
  if(min({a.z,b.z,d.z})<=cam.eye.z)return;
  tri(cam.proj(a),cam.proj(b),cam.proj(d),[&](int x,int y,float f,float g,float k){
   img.at(x,y).blend(ca*f+cb*g+cd*k,op);
  });
 }
 inline void face(V a,V b,V d,V e,V ca,V cb,V cd,V ce,float op=1){
  triangle(a,b,d,ca,cb,cd,op);triangle(a,d,e,ca,cd,ce,op);
 }
 inline void quad(V a,V b,V d,V e,V co,float op=1){
  face(a,b,d,e,co,co,co,co,op);
 }
 template<typename F>inline void textri(V a,V b,V d,V2 uv0,V2 uv1,V2 uv2,F f,bool depth=false){
  if(min({a.z,b.z,d.z})<=cam.eye.z)return;
  float ia=1/(a.z-cam.eye.z),ib=1/(b.z-cam.eye.z),ic=1/(d.z-cam.eye.z);
  tri(cam.proj(a),cam.proj(b),cam.proj(d),[&](int x,int y,float u,float v,float w){
   float q=u*ia,r=v*ib,s=w*ic,iz=q+r+s;
   if(depth&&iz<zbuf.at(x,y)-1.e-6f)return;
   RGBA col=f((uv0*q+uv1*r+uv2*s)/iz,V2(x,y));
   img.at(x,y).over(col);
   if(depth&&col.a>.9f)zbuf.at(x,y)=iz;
  });
 }
 template<typename F>inline void texquad(V a,V b,V d,V e,F f,V2 uv0={0,0},V2 uv1={1,0},V2 uv2={1,1},V2 uv3={0,1},bool depth=false){
  textri(a,b,d,uv0,uv1,uv2,f,depth);textri(a,d,e,uv0,uv2,uv3,f,depth);
 }
};
inline void composite(RGB& img,const Layer& layer){
 int n=img.w*img.h;
 #pragma omp parallel for schedule(static)
 for(int i=0;i<n;i++)img.data[i]=layer.data[i].on(img.data[i]);
}
inline void softcomposite(RGB& img,const Layer& layer,float radius){
 if(radius<.45f){composite(img,layer);return;}
 int q=1;if(radius>=2.3f)q=2;if(radius>=4.6f)q=4;if(radius>9.2f)q=8;
 while(img.w%q||img.h%q)q/=2;
 auto low=halfsize(layer,q);gaussblur(low,radius/q);
 #pragma omp parallel for schedule(static)
 for(int y=0;y<img.h;y++)for(int x=0;x<img.w;x++){
  img.at(x,y)=low.sample((x+.5f)/q-.5f,(y+.5f)/q-.5f).on(img.at(x,y));
 }
}
