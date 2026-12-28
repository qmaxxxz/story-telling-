#include <cstdio>
#include <cmath>
#include <cstdlib>
#include <algorithm>
#include <vector>
using namespace std;
struct V{float x,y,z;};
V operator+(V a,V b){return{a.x+b.x,a.y+b.y,a.z+b.z};}
V operator-(V a,V b){return{a.x-b.x,a.y-b.y,a.z-b.z};}
V operator*(V a,float s){return{a.x*s,a.y*s,a.z*s};}
float dt(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
float len(V a){return sqrtf(dt(a,a));}
V nz(V a){return a*(1/len(a));}
struct P{V a,b;float ra,rb,k;int m,box;}; P p[3000];int n=0;
V fokusBicara,fokusAku;bool adaBicara;
struct G{V c;float r;int a,b;};G g[80];int ng=0;
void cap(V a,V b,float ra,float rb,int m,float k=.012f){p[n++]={a,b,ra,rb,k,m,0};}
void box(V c,V h,float r,int m){p[n++]={c,h,r,0,0,m,1};}
void disc(V c,float r,float h,int m){p[n++]={c,{0,0,0},r,h,0,m,2};}
float sd(const P&q,V x){
 if(q.box==2){float a=sqrtf((x.x-q.a.x)*(x.x-q.a.x)+(x.z-q.a.z)*(x.z-q.a.z))-q.ra,b=fabsf(x.y-q.a.y)-q.rb;V o={max(a,0.f),max(b,0.f),0};return len(o)+min(max(a,b),0.f)-.01f;}
 if(q.box){V d={fabsf(x.x-q.a.x)-q.b.x,fabsf(x.y-q.a.y)-q.b.y,fabsf(x.z-q.a.z)-q.b.z};
  V o={max(d.x,0.f),max(d.y,0.f),max(d.z,0.f)};return len(o)+min(max(d.x,max(d.y,d.z)),0.f)-q.ra;}
 V pa=x-q.a,ba=q.b-q.a;float l=dt(ba,ba),h=l>0?min(max(dt(pa,ba)/l,0.f),1.f):0;
 return len(pa-ba*h)-(q.ra+(q.rb-q.ra)*h);}

float mapf(V x,int*m){
 float d=x.y;int mm=0;
 for(int j=0;j<ng;j++){float bs=len(x-g[j].c)-g[j].r;
  if(bs>.3f){if(bs<d)d=bs;continue;}
  float c=9;int cm=0;
  for(int i=g[j].a;i<g[j].b;i++){float e=sd(p[i],x);if(e<c)cm=p[i].m;float k=p[i].k;
   if(k>0){float h=max(k-fabsf(c-e),0.f)/k;c=min(c,e)-h*h*k*.25f;}else c=min(c,e);}
  if(c<d){d=c;mm=cm;}}
 if(m)*m=mm;return d;}
void begin(V c,float r){g[ng]={c,r,n,n};}
void done(){g[ng++].b=n;}
struct Who{float x,z,yaw;int shirt;bool cp,sit,walk,carry,talk,sad,laugh;float scale;int pose;};
void person(Who w,float t){
 begin(V{w.x,w.sit?.85f:1.05f,w.z},w.sit?1.05f:1.25f);int s0=n;
 float ph=t*5.2f;float bob=w.walk?fabsf(cosf(ph))*.025f:sinf(t*2+w.x)*.006f;
 if(w.laugh)bob=fabsf(sinf(t*11+w.x))*.03f;
 float dy=w.sit?-.40f:0;V u={0,dy+bob,0};
 for(int sd_=-1;sd_<=1;sd_+=2){float s=sd_;
  V hip={s*.1f,.96f+dy,0},kn,an;
  if(w.sit){kn={s*.14f,.55f,.40f};an={s*.14f,.13f,.40f};}
  else{float q=ph+(s<0?3.14159f:0),sw=w.walk?sinf(q)*.42f:0,bend=w.walk?max(0.f,cosf(q))*.75f:0;
   kn=hip+V{s*.01f,-cosf(sw),sinf(sw)}*.43f;an=kn+V{s*.005f,-cosf(sw-bend),sinf(sw-bend)}*.41f;}
  cap(hip,kn,.09f,.066f,3);cap(kn,an,.064f,.05f,3);cap(an+V{0,.14f,0},an,.064f,.062f,5,0);cap(an,an+V{0,-.03f,.13f},.064f,.052f,5);}
 cap(V{-.06f,.98f,0}+u,V{.06f,.98f,0}+u,.11f,.11f,3,.04f);
 cap(V{0,1.08f,0}+u,V{0,1.34f,.02f}+u,.13f,.15f,w.shirt,.06f);
 cap(V{-.14f,1.38f,.01f}+u,V{.14f,1.38f,.01f}+u,.095f,.095f,w.shirt,.07f);
 cap(V{0,1.44f,.01f}+u,V{0,1.56f,.02f}+u,.05f,.048f,1);
 V h=V{0,1.66f,w.sad?.05f:.025f}+u;if(w.sad)h.y-=.02f;
 if(w.talk){h.y+=.014f*sinf(t*8);h.x+=.01f*sinf(t*3.3f);}
 cap(h+V{0,.015f,0},h+V{0,-.03f,.012f},.108f,.085f,1,.04f);
 bool blink=fmodf(t+w.x*.7f+5,3.1f)<.12f;
 for(int sd_=-1;sd_<=1;sd_+=2){float s=sd_;
  cap(h+V{s*.108f,0,-.005f},h+V{s*.112f,-.02f,-.005f},.022f,.016f,1);
  if(blink)cap(h+V{s*.025f,.008f,.108f},h+V{s*.058f,.008f,.104f},.006f,.006f,8,0);
  else{cap(h+V{s*.04f,.008f,.098f},h+V{s*.04f,.008f,.098f},.018f,.018f,7,0);cap(h+V{s*.04f,.008f,.114f},h+V{s*.04f,.008f,.114f},.0085f,.0085f,8,0);}
  float in=w.sad?.062f:.042f,out=w.sad?.038f:.042f;
  cap(h+V{s*.018f,in,.108f},h+V{s*.065f,out,.097f},.007f,.006f,8,0);}
 cap(h+V{0,0,.105f},h+V{0,-.028f,.122f},.011f,.017f,1);
 float open=(w.talk&&((int)(t*7))%2)||w.laugh?.019f:0;
 if(open>0)cap(h+V{-.008f,-.065f,.092f},h+V{.008f,-.065f,.092f},open,open,9,0);
 else{float e=w.sad?-.077f:-.055f;cap(h+V{-.033f,e,.088f},h+V{0,-.067f,.098f},.0055f,.0055f,9,0);cap(h+V{0,-.067f,.098f},h+V{.033f,e,.088f},.0055f,.0055f,9,0);}
 cap(h+V{0,.065f,-.012f},h+V{0,.07f,-.028f},.112f,.108f,w.cp?6:8,0);
 if(w.cp)cap(h+V{-.085f,.07f,.045f},h+V{.085f,.07f,.045f},.04f,.04f,6);
 for(int sd_=-1;sd_<=1;sd_+=2){float s=sd_;
  V sh=V{s*.22f,1.39f,0}+u,el,wr;
  float gy=.07f*sinf(t*6),gx=.05f*sinf(t*3.7f);
  if(w.pose==7&&s>0){el=V{.29f,1.22f,.14f}+u;wr=V{.16f,1.42f,.22f}+u;V top=V{.05f,2.08f,.05f}+u;cap(wr,top,.012f,.012f,8,0);disc(top,.43f,.015f,11);disc(top+V{0,.055f,0},.31f,.025f,11);disc(top+V{0,.11f,0},.16f,.025f,11);}
  else if(w.pose==8){el={s*.27f,.86f,.22f};wr={s*.13f,.86f+.015f*sinf(t*14+s),.46f};}
  else if(w.pose==9&&s>0){float a=max(0.f,sinf(t*5));el=V{.33f,1.20f,.15f}+u;wr=V{.20f,.95f+.45f*a,.42f}+u;box(wr+V{0,-.03f,.03f},V{.10f,.008f,.08f},.003f,28);}
  else if(w.pose==10){el=V{s*.28f,1.14f,.20f}+u;wr=V{s*.19f,1.12f,.46f}+u;if(s>0){box(V{0,1.12f,.55f}+u,V{.23f,.13f,.06f},.02f,8);box(V{0,1.12f,.62f}+u,V{.03f,.03f,.008f},.006f,23);}}
  else if(w.pose==5&&s>0){el=V{.30f,1.22f,.20f}+u;wr=V{.20f,1.30f+.025f*sinf(t*7),.47f}+u;}
  else if(w.pose==6&&s>0){el=V{.20f,1.12f,.22f}+u;wr=V{.06f,1.10f+.04f*sinf(t*8),.47f}+u;}
  else if(w.pose==3){el=V{s*.36f,1.57f,.06f}+u;wr=V{s*.42f,1.82f+.05f*sinf(t*9+s),.10f}+u;}
  else if(w.pose==4){el=V{s*.27f,1.12f,.20f}+u;wr=V{s*.22f,1.03f,.45f}+u;}
  else if(w.pose==1&&s>0){el=V{.27f,1.17f,.17f}+u;wr=V{.11f,1.33f,.30f}+u;box(wr+V{0,.08f,.02f},V{.045f,.085f,.012f},.01f,8);}
  else if(w.pose==2&&s>0){el={.30f,.84f,.22f};wr={.12f+.045f*sinf(t*11),.83f,.47f+.025f*cosf(t*9)};box(wr+V{0,.04f,.03f},V{.006f,.05f,.006f},.004f,11);}
  else if(w.talk&&!w.carry&&s>0){if(w.sit){el={.32f,.90f,.18f};wr={.31f+gx,1.13f+gy,.34f};}else{el=V{.31f,1.16f,.12f}+u;wr=V{.34f+gx,1.27f+gy,.34f}+u;}}
  else if(w.carry&&s>0){el=V{.34f,1.27f,.13f}+u;wr=V{.29f,1.5f,.17f}+u;}
  else if(w.sit){el={s*.29f,.82f,.20f};wr={s*.14f,.85f,.42f};}
  else{float a=w.walk?sinf(ph)*.45f*-s:0;el=sh+V{s*.06f,-cosf(a),sinf(a)}*.28f;wr=el+V{0,-cosf(a+.25f),sinf(a+.25f)}*.26f;}
  cap(sh,el,.064f,.048f,w.shirt,.03f);cap(el,wr,.044f,.032f,1);cap(wr,wr+V{0,-.045f,.02f},.038f,.03f,1);}
 if(w.carry)box(V{.29f,1.66f,.03f}+u,V{.09f,.075f,.27f},.025f,4);
 float cs=cosf(w.yaw),sn=sinf(w.yaw);
 auto R=[&](V a){return V{a.x*cs+a.z*sn+w.x,a.y,-a.x*sn+a.z*cs+w.z};};
 // rambut panjang: Ibu & Rani (baju 15), Bu Tini (baju 13, berdiri)
 if(w.shirt==15||w.shirt==27||(w.shirt==13&&!w.sit)){int m=w.shirt==13?20:8;
  cap(h+V{0,.04f,-.055f},h+V{0,-.32f,-.10f},.115f,.13f,m,.05f);
  for(int i=-1;i<=1;i+=2){float o=(float)i,ay=.012f*sinf(t*2.5f+o);
   cap(h+V{o*.095f,.05f,-.01f},h+V{o*.135f,-.14f,0},.05f,.052f,m,.03f);
   cap(h+V{o*.135f,-.14f,0},h+V{o*.15f+ay,-.34f,.03f},.052f,.035f,m,.03f);
   cap(h+V{o*.005f,.11f,.06f},h+V{o*.095f,.065f,.055f},.038f,.032f,m,.02f);}}
 float f=w.scale>0?w.scale:1;if(f!=1){for(int i=s0;i<n;i++){p[i].a=p[i].a*f;p[i].b=p[i].b*f;p[i].ra*=f;p[i].rb*=f;p[i].k*=f;}}
 {float ff=w.scale>0?w.scale:1;V head=R(V{0,(1.66f+dy)*ff,.03f});
  if(w.talk){fokusBicara=head;adaBicara=true;} if(w.cp)fokusAku=head;}
 for(int i=s0;i<n;i++){p[i].a=R(p[i].a);if(!p[i].box)p[i].b=R(p[i].b);}
 done();}
void table(float cx,float hx){begin(V{cx,.6f,.55f},hx+.5f);
 box(V{cx,.75f,.56f},V{hx,.025f,.24f},.012f,10);
 for(int s=-1;s<=1;s+=2)box(V{cx+s*(hx-.1f),.37f,.56f},V{.04f,.36f,.18f},.01f,10);
 for(float x=cx-hx+.35f;x<cx+hx;x+=.6f){cap(V{x,.80f,.55f},V{x,.87f,.55f},.035f,.042f,4,0);}
 done();}
#include "latar.cpp"
#include "adegan.cpp"
  for(int i=s0;i<n;i++){p[i].a.y+=j;p[
