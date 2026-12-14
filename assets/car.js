// Aluminium commuter-car emblems, passenger silhouettes, glazing and enamel liveries.
const fs=require('fs');
const rect=(x,y,w,h,c,r=0,stroke='',sw=1,op=1)=>'<rect x="'+x+'" y="'+y+'" width="'+w+'" height="'+h+'" rx="'+r+'" fill="'+c+'"'+(stroke?' stroke="'+stroke+'" stroke-width="'+sw+'"':'')+' opacity="'+op+'"/>';
const path=(d,fill,st='',sw=1,op=1)=>'<path d="'+d+'" fill="'+fill+'" '+(st?'stroke="'+st+'" stroke-width="'+sw+'"':'')+' opacity="'+op+'"/>';
const circle=(x,y,r,c,st='',sw=1)=>'<circle cx="'+x+'" cy="'+y+'" r="'+r+'" fill="'+c+'" '+(st?'stroke="'+st+'" stroke-width="'+sw+'"':'')+'/>';
const text=(x,y,h,c,str,w='bold')=>'<text x="'+x+'" y="'+y+'" text-anchor="middle" font-family="Noto Sans CJK JP, sans-serif" font-weight="'+w+'" font-size="'+h+'" fill="'+c+'">'+str+'</text>';
const group=(x,y,s,inner)=>'<g transform="translate('+x+' '+y+') scale('+s+')">'+inner+'</g>';
const linear=(id,cols,dir=true)=>'<linearGradient id="'+id+'" '+(dir?'x2="0" y2="1"':'x2="1" y2="0"')+'>'+cols.map((s,i)=>'<stop offset="'+(i/(cols.length-1))+'" stop-color="'+s+'"/>').join('')+'</linearGradient>';
const header=(w,h)=>'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 '+w+' '+h+'" width="'+w*2+'" height="'+h*2+'"><defs>'+
  linear('red',['#93203b','#db1d29','#f53a21','#ef2721','#e31720','#ca1734','#a1193b'])+
  linear('cream',['#a78076','#fdd39a','#fff4cb','#fff9dd','#fff1cf','#fadaac','#ffefcf'])+
  linear('glass',['#132139','#153861','#327496','#57b6c8','#226091','#12335d'])+
  linear('dark',['#141c36','#211d39','#383754','#32253b','#201b30'])+
  linear('steel',['#363b4b','#929c9c','#e2d7bd','#878686','#ccc7ae','#555173'])+
  linear('side',['#532139','#d25033','#ee3f26','#d81626','#8f1437'],false)+
  linear('glare',['#22558b','#6accf4','#fff2dd','#62ecfd','#225b95'])+
  linear('roof',['#523846','#b2a89f','#c6bbb2','#878b99','#424568','#352e48'])+'</defs>';
const icon=path('M-42 9 Q-24 -5 -3 1 Q5 -20 43 -23 Q18 -18 6 -5 Q22 -8 34 -6 Q9 -2 3 13 Q-11 3 -42 9Z','#fff9e8')+path('M-37 17 Q-11 9 2 17 Q10 7 28 6 Q6 19 4 24 Q-11 16 -37 17Z','#ffda8d');
let seed=4685;
function u(){seed=(seed*16807)%2147483647;return seed/2147483647}
function passenger(){
 let longhair=u()<.43;
 let hair=longhair?'M-10 13 Q-18 -8 -8 -12 Q11 -18 12 -2 L15 20Z':'M-12 3 Q-14 -14 0 -13 Q14 -14 11 1 Q2 -6 -12 3';
 return path('M-20 34 Q-19 12 -7 12 L-4 8 L6 6 L8 12 Q18 12 20 32Z',u()<.45?'#3e5068':'#273653')+
 circle(0,0,10,'#56445c')+path(hair,'#1b2947');
}
function pane(x,y,w,h,n=0){
 let out=rect(x-4,y-4,w+8,h+8,'#fff6d5',9,'#6c4957',1.6)+
 rect(x-3,y-3,w+6,h+6,'#38405c',8,'#d9946b',1.6)+rect(x,y,w,h,'url(#glass)',6,'#181d36',3);
 const mx=x+w/2;
 out+=rect(x+3,y+4,w-6,h-8,'#0b1d3b',5,'',0,.34);
 out+=rect(x+4,y+9,w-8,4,'#d8deb5',1,'',1,.69)+rect(x+6,y+21,w-12,2,'#9adbf1',1,'',0,.48);
 for(let j=0;j<Math.floor(w/23);j++){
  let U=x+12+j*22;
  if(u()>.32)out+=path('M'+U+' '+(y+12)+'v15 l-4 5 h8 l-4 -5','none','#8aaec0',1.6,.48);
 }
 let p=Math.floor(u()*3.7);
 if(n===0){
  out+=rect(x+6,y+40,w-12,4,'#e2e9ca',1,'',1,.41);
  for(let j=0;j<p;j++)out+=group(x+17+u()*(w-34),y+h-25-u()*7,.81+u()*.16,passenger());
 }
 if(n===1)out+=group(x+w*.57,y+h-31,1.02,passenger());
 if(n===3)out+=group(x+w*.55,y+h-38,1.25,passenger());
 out+=path('M'+(x+4)+' '+(y+5)+' h'+(w*.57)+' l-'+w*.55+' '+(h-10)+'Z','#83e6ff','',0,.16);
 out+=path('M'+(x+w*.7)+' '+(y+2)+' h'+(w*.14)+' l-'+w*.5+' '+(h-7)+' h-'+(w*.14)+'Z','#a3efff','',0,.13);
 if(n===0)out+=rect(x+1,y+h*.28,w-2,4,'#121f3a')+rect(x+2,y+h*.28,w-4,1.9,'#b6ced6');
 out+=rect(x+2,y+h-3,w-4,3,'#20243b')+rect(x+1,y+h+2,w-2,2,'#d2b495')+rect(x-5,y+h+5,w+10,3,'#503f51',1,'',1,.58);
 return out;
}
const W=1660,H=292;
for(let k=0;k<2;k++){
 let s=header(W,H)+rect(0,0,W,H,'url(#red)')+rect(0,40,W,152,'url(#cream)')+rect(0,10,W,11,'#ff6332')+
 rect(0,6,W,4,'#ffac5a')+rect(0,33,W,3,'#f89a40')+rect(0,187,W,3,'#fff9de')+rect(0,196,W,3,'#ffe6a3')+
 rect(0,204,W,2,'#94283b')+rect(0,264,W,2,'#ff9342')+rect(0,282,W,10,'#7d1538')+rect(0,283,W,3,'#fe5b37');
 s+=rect(0,1,W,6,'#482948')+rect(0,3,W,2,'#ffbe79');
 // Left-hand marine railway logo.
 for(let j=0;j<27;j++){
  let x=10+j*63.15;
  s+=rect(x,207,1.2,74,'#7d2842',0,'',1,.44);
  s+=circle(x+2,210,.95,'#f88549')+circle(x+2,279,.95,'#da915e');
 }
 for(let j=0;j<2;j++){
  let x=228+j*667;
  for(let m=0;m<6;m++)s+=pane(x+91*m,62,78,111);
  if(j===0)s+=group(x+282,236,.92,icon);
  if(j===1)s+=text(x+279,223,8,'#fcf1de','')+text(x+434,240,22,'#fff9d0',k===0?'308':'307','normal');
  if(j===1)s+=rect(x+53,22,149,29,'#2f354a',4,'#e29664',2);
  if(j===1)s+=text(x+127,45,21,'#fff6be','普通　夏 浦');
  if(j===1)s+=rect(x+203,27,8,14,'#b41322',3,'#fffccf',1.5);
 }
 for(let m=0;m<3;m++){
  let x=99+m*667;
  s+=rect(x-4,44,123,244,'#241d38',2,'#ffa477',2)+rect(x-6,38,128,5,'#99877a',1,'#fae8ca');
  for(let n=0;n<2;n++){
   let a=x+n*57.5;
   s+=rect(a,48,56,230,'url(#red)',0,'#721339')+rect(a,48,56,144,'url(#cream)')+rect(a,197,56,3,'#ffe6a3')+
   pane(a+10,69,36,94,2)+rect(a+4,216,48,48,'#781e39',4,'#fd8950',1.8,.39)+rect(a+6,219,44,44,'#ea2325',3)+rect(a+8,221,40,2,'#ff4a37');
   s+=rect(a+(n?3:48),178,4,25,'url(#steel)',2,'#53233a');
   s+=rect(a+(n?46:6),51,6,130,'#fff5db',1,'',0,.25);
  }
  s+=rect(x-2,280,120,6,'url(#steel)')+rect(x-4,288,123,4,'#262542')+rect(x-16,26,9,18,'#ff8136',2,'#912f32')+circle(x-11,33,2.7,'#ffe2a0');
 }
 for(let z=0;z<2;z++){
  let x=z===0?3:W-99;
  s+=rect(x-1,7,97,275,'#451e3c',0,'',0,.31);
  s+=rect(x+6,29,69,251,'url(#red)',3,'#551e3f',2)+rect(x+7,40,67,151,'url(#cream)')+rect(x+7,196,67,3,'#fddaa0');
  s+=pane(x+15,61,51,105,z?1:2)+rect(x+49,187,9,22,'#21213c',1,'#d2b894',2)+rect(x+45,186,13,7,'url(#steel)');
  s+=rect(x+13,51,53,6,'#fff6dd',2)+rect(x+17,217,39,32,'#69213b',3,'#ed5545',1.2,.45);
  for(let j=0;j<4;j++)s+=rect(x+13,171+j*6,38,3,'#a9988c');
  s+=rect(x+76,16,19,260,'url(#side)')+rect(x+81,58,5,156,'#d6af8b',1);
 }
 for(let j=0;j<2;j++)s+=rect(220+j*1221,218,28,27,'#224987',3)+group(234+j*1221,232,.87,circle(-4,-10,3.5,'#efedbf')+path('M-4 -6 L-1 3 L6 3 L9 9 L13 8 M-1 -1 L6 -1 M-6 -3 A8 8 0 1 0 3 7','none','#fff3de',2.3));
 s+='</svg>';
 fs.writeFileSync('assets/side'+k+'.svg',s);
}
let f=header(280,H)+rect(0,0,280,H,'url(#red)')+rect(0,40,280,152,'url(#cream)')+
     rect(0,188,280,4,'#fffaed')+rect(0,197,280,3,'#ffe7a4')+rect(0,263,280,2,'#ffa452')+
     rect(0,281,280,7,'#711535')+rect(0,285,280,3,'#c38a70');
f+=rect(0,6,280,4,'#ff864d')+rect(92,11,96,267,'#b52a2d',6,'#64213d',3)+rect(99,45,82,145,'url(#cream)')+rect(99,194,82,4,'#ffe3ae')+
  rect(100,16,80,31,'#3d2d42',4,'#e7976a',2)+rect(104,20,72,23,'#fff3c3',2)+text(140,39,20,'#152748','夏 浦')+
  pane(110,62,60,104,2)+rect(108,211,64,48,'#c61928',3,'#7b163e',2)+rect(108,212,64,2,'#f46935')+
  group(140,233,.69,icon);
for(let n=0;n<2;n++){
 let x=11+188*n;
 f+=pane(x,56,70,116,n==1?3:2);
 f+=path('M'+(x+12)+' 172l42 -51M'+(x+20)+' 161l39 -47','none','#1a2242',3);
 f+=rect(x-6,44,81,7,'#fff5d9',4,'#633d4a',1.3);
 f+=rect(x-7,206,81,37,'#652242',13,'#fc7d58',2);
 f+=rect(x-6,206,79,33,'url(#dark)',12,'#d1b18b',1.5);
 for(let j=0;j<2;j++){
  let center=x+17+33*j;
  f+=circle(center,222,14,'#201631','#edd1a5',1.5)+circle(center,222,10,'#fff3c0')+circle(center,221,7,'#ffffff');
 }
 f+=rect(x+16,250,39,16,'#581329',6,'#e77151')+rect(x+19,252,33,10,'#f73423',3);
 f+=rect(x+4,26,62,8,'#8d1637',4)+rect(x+8,22,55,9,'#ff5c31',4);
 f+=rect(x+9,177,56,3,'#673d4a');
}
f+=path('M91 31v231M188 31v231','none','#fdbf7d',3)+rect(90,278,100,9,'url(#steel)');
fs.writeFileSync("assets/face.svg",f+'</svg>');
