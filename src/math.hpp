#pragma once
#include <algorithm>
#include <utility>
#include <cstdio>
#include <cmath>
#include <array>
#include <vector>
#include <string>
#include <cstdint>
#include <cstring>
#include <cstdlib>
#include <cassert>
#include <chrono>
#include <omp.h>
using namespace std;
using uint=uint32_t;
constexpr float pi=3.14159265359f, tau=2*pi;
inline float sat(float x) {return min(1.f,max(x,0.f));}
inline float sq(float x){return x*x;}
inline float cube(float x){return x*x*x;}
inline float stepf(float lo,float hi,float value){return sat((value-lo)/(hi-lo));}
inline float sm(float lo,float hi,float value){const float f=stepf(lo,hi,value); return f*f*(3-2*f);}
inline float ease(float lo,float hi,float value){const float f=stepf(lo,hi,value); return f*f*f*(10+f*(6*f-15));}
inline float gauss(float x) {return expf(-x*x);}
inline float bell(float x,float a,float w) {return gauss((x-a)/w);}
inline float frac(float x){return x-floorf(x);}
template<typename T> inline T mix(T a, T b, float u){return a+(b-a)*u;}
inline float pow2(float x){return x*x;}
inline float p4(float x){return sq(sq(x));}
inline float p8(float x){return sq(p4(x));}
inline float p16(float x){return sq(p8(x));}
inline float p32(float x){return sq(p16(x));}
inline float p64(float x){return sq(p32(x));}
inline float p128(float x){return sq(p64(x));}
inline float p256(float x){return sq(p128(x));}
inline uint pcg(uint n){n=n*747796405u+2891336453u;uint word=((n>>((n>>28u)+4u))^n)*277803737u;return(word>>22u)^word;}
inline float rn(uint i){return (pcg(i)>>8)*(1.f/16777216.f);}
struct Rand{
 uint s=19; inline float r(){return rn(s++);}
 inline float rf(float a,float b){return mix(a,b,r());}
 inline int ri(int n){return int(n*r());}
 inline float bi(){return r()*2-1;}
 inline float n(){return (r()+r()+r()+r()-2)*1.73f;}
};
struct V2 {
 float x=0,y=0;
 constexpr V2()=default;
 constexpr V2(float x,float y):x(x),y(y){}
 inline V2 operator+(V2 b) const{return {x+b.x,y+b.y};}
 inline V2 operator-(V2 b) const{return {x-b.x,y-b.y};}
 inline V2 operator-() const{return {-x,-y};}
 inline V2 operator*(float f)const{return{x*f,y*f};}
 inline V2 operator*(V2 b) const{return{x*b.x,y*b.y};}
 inline V2 operator/(float f)const{return *this*(1/f);}
 inline V2& operator+=(V2 b){x+=b.x;y+=b.y;return *this;}
 inline V2 perp() const{return{-y,x};}
};
inline V2 operator*(float a,V2 b){return b*a;}
inline float dot(V2 a,V2 b){return a.x*b.x+a.y*b.y;}
inline float cross(V2 a,V2 b){return a.x*b.y-a.y*b.x;}
inline float len2(V2 a){return dot(a,a);}
inline float len(V2 a){return sqrtf(len2(a));}
inline V2 norm(V2 a){return a/sqrtf(len2(a)+1e-20f);}
inline V2 dir(float a){return V2(cosf(a),sinf(a));}
inline V2 rot(V2 v,float a) {V2 u=dir(a);return v.x*u+v.y*u.perp();}
inline float distseg(V2 p,V2 a,V2 b){V2 d=b-a;return len((p-a)-d*sat(dot(p-a,d)/(len2(d)+1e-20f)));}
struct V {
 float x=0,y=0,z=0;
 constexpr V()=default;
 constexpr explicit V(float x):x(x),y(x),z(x){}
 constexpr V(float x,float y,float z):x(x),y(y),z(z){}
 inline V2 xy() const{return{x,y};}
 inline V operator+(V b)const{return{x+b.x,y+b.y,z+b.z};}
 inline V operator-(V b)const{return{x-b.x,y-b.y,z-b.z};}
 inline V operator-()const{return{-x,-y,-z};}
 inline V operator*(V b)const{return{x*b.x,y*b.y,z*b.z};}
 inline V operator*(float f)const{return{x*f,y*f,z*f};}
 inline V operator/(float f)const{return *this*(1/f);}
 inline V operator/(V b)const{return {x/b.x,y/b.y,z/b.z};}
 inline V& operator+=(V b){x+=b.x;y+=b.y;z+=b.z;return *this;}
 inline V& operator-=(V b){x-=b.x;y-=b.y;z-=b.z;return *this;}
 inline V& operator*=(float f){x*=f;y*=f;z*=f;return *this;}
 inline V& operator*=(V f){x*=f.x;y*=f.y;z*=f.z;return *this;}
};
inline V operator*(float a,V b){return b*a;}
inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
inline float len2(V p){return dot(p,p);}
inline float len(V p){return sqrtf(len2(p));}
inline V norm(V p){return p/sqrtf(len2(p)+1e-25f);}
inline V ref(V d,V n){return d-n*(2*dot(d,n));}
inline V rotX(V p,float a){V2 u=rot({p.y,p.z},a);return {p.x,u.x,u.y};}
inline V rotY(V p,float a){V2 u=rot({p.z,p.x},a);return {u.y,p.y,u.x};}
inline V rotZ(V p,float a){V2 u=rot(p.xy(),a);return {u.x,u.y,p.z};}
inline V max0(V p){return {max(0.f,p.x),max(0.f,p.y),max(0.f,p.z)};}
inline V min1(V p){return {min(1.f,p.x),min(1.f,p.y),min(1.f,p.z)};}
inline V sat(V p){return min1(max0(p));}
inline V c(int rgb){return V((rgb>>16)&255,(rgb>>8)&255,rgb&255)*(1/255.f);}
inline float lum(V p){return .2126f*p.x+.7152f*p.y+.0722f*p.z;}
inline float big(V p){return max(p.x,max(p.y,p.z));}
inline V screen(V a,V b){return a+(V(1)-min1(a))*b;}
inline V tint(V a,V b,float w){return mix(a,a*b,w);}
inline float nhash(int ix,int iy){return rn(uint(ix)*0x1984916du+uint(iy)*0x71153825u);}
inline float noise(float x,float y){
 int ix=floorf(x),iy=floorf(y);x-=ix;y-=iy;x=x*x*(3-2*x);y=y*y*(3-2*y);
 return mix(mix(nhash(ix,iy),nhash(ix+1,iy),x),mix(nhash(ix,iy+1),nhash(ix+1,iy+1),x),y);
}
inline float noise(V2 p){return noise(p.x,p.y);}
inline float fnoise(float x,float y){return .56f*noise(x,y)+.28f*noise(x*2.09f+1,y*2.09f)+.16f*noise(x*4.16f,y*4.16f);}
inline float fnoise(V2 x){return fnoise(x.x,x.y);}
struct RGBA{
 V rgb; float a=0;
 inline RGBA operator+(RGBA b)const{return{rgb+b.rgb,a+b.a};}
 inline RGBA operator-(RGBA b)const{return{rgb-b.rgb,a-b.a};}
 inline RGBA operator*(float f)const{return{rgb*f,a*f};}
 inline RGBA& operator+=(RGBA b){rgb+=b.rgb;a+=b.a;return *this;}
 inline RGBA& operator-=(RGBA b){rgb-=b.rgb;a-=b.a;return *this;}
 inline void blend(V col,float alpha){rgb=mix(rgb,col,alpha);a+=(1-a)*alpha;}
 inline void over(RGBA o){rgb=rgb*(1-o.a)+o.rgb;a=a*(1-o.a)+o.a;}
 inline V on(V bg)const{return bg*(1-a)+rgb;}
};
inline RGBA pre(V col,float a){return{col*a,a};}
template<typename T>struct Img{
 int w=0,h=0;
 vector<T> data;
 Img(int w=0,int h=0):w(w),h(h),data(size_t(w)*h){}
 inline T* line(int y){return data.data()+w*y;}
 inline const T* line(int y)const{return data.data()+w*y;}
 inline T& at(int x,int y){return data[y*w+x];}
 inline const T& at(int x,int y)const{return data[y*w+x];}
 inline T sample(float x,float y)const{
  x=clamp(x,0.f,float(w-1)-.001f);y=clamp(y,0.f,float(h-1)-.001f);
  int u=int(x),v=int(y);const T *p=data.data()+v*w+u;
  return mix(mix(p[0],p[1],x-u),mix(p[w],p[w+1],x-u),y-v);
 }
 inline T sample(V2 p)const{return sample(p.x,p.y);}
 inline T uv(float s,float t)const{return sample(s*(w-1),t*(h-1));}
 void clear(){fill(data.begin(),data.end(),T());}
};
using RGB=Img<V>;
using Layer=Img<RGBA>;
template<typename T>void boxblur(const Img<T>& src,Img<T>& dst,int r,bool vert) {
 int w=vert?src.h:src.w,h=vert?src.w:src.h,di=vert?src.w:1,dj=vert?1:src.w;
 float f=1.f/(r*2+1);
 #pragma omp parallel for schedule(static)
 for(int j=0;j<h;j++){
  const T* in=src.data.data()+j*dj; T* out=dst.data.data()+j*dj;
  T s=in[0]*float(r+1);
  for(int i=1;i<=r;i++)s+=in[di*min(w-1,i)];
  for(int i=0;i<w;i++){
   out[i*di]=s*f;
   s+=in[di*min(w-1,i+r+1)]-in[di*max(0,i-r)];
  }
 }
}
template<typename T> void gaussblur(Img<T> &src,float sigma,int steps=3) {
 if(sigma<.4f)return;
 int r=max(0,int(floorf(.5f*sqrtf(12*sigma*sigma/steps+1)-.5f)));
 int b=int(roundf((3*sigma*sigma-steps*r*(r+1))/(2*r+2)));
 Img<T> tmp(src.w,src.h);
 for(int i=0;i<steps;i++)if(int k=r+(i<b)){boxblur(src,tmp,k,false);boxblur(tmp,src,k,true);}
}
template<typename T> Img<T> halfsize(const Img<T>& src,int q) {
 if(q<=1)return src;
 int w=src.w/q,h=src.h/q;
 Img<T> dst(w,h);
 #pragma omp parallel for schedule(static)
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
  T s{};
  for(int j=0;j<q;j++)for(int i=0;i<q;i++)s+=src.at(x*q+i,y*q+j);
  dst.at(x,y)=s*(1.f/(q*q));
 }
 return dst;
}
inline void read_rgb(RGB& img,string file,int w,int h){
 img=RGB(w,h);
 FILE *f=fopen(file.c_str(),"rb"); if(!f){perror(file.c_str());exit(2);}
 vector<unsigned char> buf(w*h*3); auto got=fread(buf.data(),1,buf.size(),f); assert(got==buf.size());fclose(f);
 for(int i=0;i<w*h;i++)img.data[i]=V(buf[3*i],buf[3*i+1],buf[3*i+2])/255;
}
inline void read_rgba(Layer& img,string file,int w,int h){
 img=Layer(w,h);FILE *f=fopen(file.c_str(),"rb");if(!f){perror(file.c_str());exit(2);}
 vector<unsigned char> buf(w*h*4);auto got=fread(buf.data(),1,buf.size(),f); assert(got==buf.size());fclose(f);
 for(int i=0;i<w*h;i++)img.data[i]=pre(V(buf[4*i],buf[4*i+1],buf[4*i+2])/255,buf[4*i+3]/255.f);
}
inline void writePPM(const RGB& img,string file,int bits=8){
 FILE *f=fopen(file.c_str(),"wb");if(!f){perror(file.c_str());exit(2);}
 fprintf(f,"P6\n%d %d\n%d\n",img.w,img.h,bits==8?255:65535);
 vector<unsigned char> buf(img.w*3*bits/8);
 for(int y=0;y<img.h;y++){
  for(int x=0;x<img.w;x++){
   V u=sat(img.at(x,y));
   if(bits==8){
    buf[3*x]=int(.5f+255*u.x);buf[3*x+1]=int(.5f+255*u.y);buf[3*x+2]=int(.5f+255*u.z);
   }else{
    int r=int(.5f+65535*u.x),g=int(.5f+65535*u.y),b=int(.5f+65535*u.z);
    buf[6*x]=r>>8;buf[6*x+1]=r;buf[6*x+2]=g>>8;buf[6*x+3]=g;buf[6*x+4]=b>>8;buf[6*x+5]=b;
   }
  }
  fwrite(buf.data(),1,buf.size(),f);
 }
 fclose(f);
}
