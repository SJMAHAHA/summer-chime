#include "light.hpp"
#include "garden.hpp"
#include "rail.hpp"
#include "sky.hpp"
#include "birds.hpp"
#include "bell.hpp"

RGB one(int width,float t){
 int height=width*9/16;
 Cam cam(width,height,t);
 RGB image(width,height); Layer layer(width,height);
 Canvas cn(layer,cam);
 sky(image,cam);
 oceanStars(cn);
 seabirds(cn);
 Garden garden(cn);garden.trees(true);
 Railway rail(cn);rail.render();
 garden.trees(false);
 composite(image,layer);
 layer.clear();
 lens(image,cam.shutter*cam.scale);
 garden.flowers(); garden.vines(false);
 softcomposite(image,layer,cam.scale*mix(10.7f,1.29f,cam.focus)); layer.clear();
 garden.vines(true);softcomposite(image,layer,cam.scale*(3.9f+cam.focus*6.1f));layer.clear();
 if(t<2.86f){
   Bell wind(cam);
   wind.render(cn,image);
   softcomposite(image,layer,cam.scale*cam.focus*13.8f);
   layer.clear();
 }
 glissade(cn);composite(image,layer);
 return image;
}
int main(int argc,char **argv){
 omp_set_num_threads(4);
 int w=argc>1?atoi(argv[1]):1280;
 int ss=argc>2?atoi(argv[2]):1;
 int ns=argc>3?atoi(argv[3]):1;
 int fps=argc>4?atoi(argv[4]):30;
 int beg=argc>5?atoi(argv[5]):0;
 int end=argc>6?atoi(argv[6]):beg;
 int step=argc>7?atoi(argv[7]):1;
 string path=argc>8?argv[8]:"proofs/f";
 int bits=argc>9?atoi(argv[9]):8;
 background_assets();
 bell_assets();
 train_assets();
 for(int n=beg;n<=end;n+=step){
  auto a=omp_get_wtime();
  RGB final(w,w*9/16);
  for(int m=0;m<ns;m++){
   float t=(n+.41f*((m+.5f)/ns-.5f))/fps;
   auto high=one(w*ss,t);
   auto img=halfsize(high,ss);
   for(int j=0;j<w*(w*9/16);j++)final.data[j]+=img.data[j]*(1.f/ns);
  }
  expose(final,n/float(fps),n);
  char file[300];snprintf(file,sizeof(file),"%s%04d.ppm",path.c_str(),n);
  writePPM(final,file,bits);
  fprintf(stderr,"%s  %.2fs\n",file,omp_get_wtime()-a);
 }
}
