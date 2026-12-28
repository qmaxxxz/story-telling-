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
float sd(const P&q,V x){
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
  if(w.pose==5&&s>0){el=V{.30f,1.22f,.20f}+u;wr=V{.20f,1.30f+.025f*sinf(t*7),.47f}+u;}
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
void freezers(){for(int j=0;j<2;j++){begin(V{j?1.25f:-1.25f,.5f,-.3f},1.3f);
  for(int i=0;i<3;i++){float x=(j?1:-1)*(.55f+i*.7f);
   box(V{x,.45f,-.3f},V{.29f,.40f,.28f},.035f,7);box(V{x,.93f,-.3f},V{.30f,.04f,.29f},.02f,14);box(V{x,.93f,.03f},V{.09f,.012f,.015f},.008f,6);}
  done();}}
// ---------- latar tempat ----------
void bola(float x,float y,float z,float r,int m){cap(V{x,y,z},V{x,y,z},r,r,m,0);}
void pot(float x,float z,int bunga,float s){begin(V{x,.45f*s,z},.75f*s);
 cap(V{x,.08f*s,z},V{x,.30f*s,z},.12f*s,.19f*s,21,0);
 bola(x,.46f*s,z,.17f*s,19);bola(x-.12f*s,.56f*s,z,.11f*s,19);bola(x+.12f*s,.54f*s,z,.12f*s,19);
 bola(x-.14f*s,.66f*s,z+.07f*s,.055f*s,bunga);bola(x+.05f*s,.66f*s,z+.11f*s,.055f*s,bunga);bola(x+.17f*s,.62f*s,z+.05f*s,.05f*s,bunga);done();}
void pohon(float x,float z,float s){begin(V{x,1.7f*s,z},2.0f*s);
 cap(V{x,0,z},V{x,1.5f*s,z},.17f*s,.10f*s,20,0);
 bola(x,2.1f*s,z,.75f*s,19);bola(x-.55f*s,1.75f*s,z,.5f*s,19);bola(x+.55f*s,1.8f*s,z,.52f*s,19);bola(x+.1f*s,2.65f*s,z,.48f*s,19);done();}
void jendela(float x,float y,float z){begin(V{x,y,z},.9f);
 box(V{x,y,z},V{.48f,.55f,.04f},.01f,28);box(V{x,y,z+.035f},V{.41f,.48f,.02f},.005f,24);
 box(V{x,y,z+.06f},V{.018f,.48f,.012f},.004f,28);box(V{x,y,z+.06f},V{.41f,.018f,.012f},.004f,28);
 box(V{x-.56f,y,z+.05f},V{.09f,.62f,.03f},.02f,11);box(V{x+.56f,y,z+.05f},V{.09f,.62f,.03f},.02f,11);done();}
void rumah(float x,float z){begin(V{x,1.6f,z},3.6f);
 box(V{x,1.2f,z},V{1.9f,1.2f,.25f},.02f,17);box(V{x,2.55f,z+.1f},V{2.2f,.14f,.55f},.05f,25);box(V{x,2.82f,z},V{1.7f,.14f,.4f},.05f,25);box(V{x,3.07f,z},V{1.1f,.12f,.3f},.05f,25);
 box(V{x,.85f,z+.27f},V{.38f,.85f,.02f},.01f,10);bola(x+.24f,.85f,z+.32f,.035f,23);box(V{x,.04f,z+.5f},V{.6f,.05f,.3f},.02f,31);done();
 jendela(x-1.15f,1.4f,z+.27f);jendela(x+1.15f,1.4f,z+.27f);}
void pagar(float z){begin(V{0,.4f,z},4.5f);
 for(float x=-4;x<=4;x+=.42f)box(V{x,.36f,z},V{.045f,.36f,.025f},.02f,28);
 box(V{0,.52f,z-.03f},V{4.1f,.04f,.02f},.01f,28);done();}
void dalamRumah(bool warung){
 begin(V{0,2.5f,-2.3f},8.f);box(V{0,3.f,-2.3f},V{6.f,3.f,.1f},.01f,warung?27:17);box(V{0,.5f,-2.17f},V{6.f,.5f,.03f},.01f,warung?10:28);done();
 jendela(-1.05f,1.95f,-2.15f);
 if(warung){
  begin(V{.95f,2.0f,-2.15f},.9f);box(V{.95f,2.0f,-2.17f},V{.55f,.42f,.03f},.02f,10);box(V{.95f,2.0f,-2.14f},V{.49f,.36f,.01f},.005f,5);
  for(int i=0;i<4;i++)box(V{.85f,2.22f-i*.14f,-2.11f},V{.3f-.04f*(i%2),.018f,.006f},.004f,i?28:23);done();
  for(int i=-2;i<=2;i++){float x=i*.95f;begin(V{x,2.9f,-1.5f},.7f);cap(V{x,3.4f,-1.5f},V{x,2.9f,-1.5f},.008f,.008f,8,0);bola(x,2.78f,-1.5f,.12f,29);done();}
 }else{
  begin(V{.95f,2.05f,-2.15f},.8f);box(V{.8f,2.05f,-2.17f},V{.27f,.34f,.03f},.02f,10);box(V{.8f,2.05f,-2.13f},V{.21f,.28f,.01f},.005f,24);bola(.8f,2.08f,-2.13f,.085f,1);
  bola(1.45f,2.3f,-2.17f,.19f,28);cap(V{1.45f,2.3f,-1.97f},V{1.45f,2.43f,-1.97f},.012f,.012f,8,0);cap(V{1.45f,2.3f,-1.97f},V{1.54f,2.3f,-1.97f},.012f,.012f,8,0);done();
  begin(V{1.75f,.8f,-1.95f},1.3f);box(V{1.75f,.62f,-1.97f},V{.55f,.62f,.22f},.02f,10);box(V{1.75f,.85f,-1.74f},V{.48f,.012f,.01f},.004f,20);box(V{1.75f,.45f,-1.74f},V{.48f,.012f,.01f},.004f,20);
  cap(V{1.55f,1.3f,-1.95f},V{1.55f,1.48f,-1.95f},.07f,.04f,24,0);bola(1.95f,1.37f,-1.95f,.11f,23);done();
 }
 pot(-1.65f,-1.7f,22,1.5f);pot(1.15f,-1.75f,30,1.0f);pot(-2.6f,-1.4f,23,1.2f);}
void halaman(){rumah(-.3f,-3.6f);pohon(-2.9f,-2.4f,1.15f);pohon(2.7f,-2.8f,1.3f);pohon(4.4f,-4.5f,1.4f);pohon(-4.6f,-4.8f,1.4f);
 pagar(-5.2f);pot(-1.55f,-1.5f,22,1.2f);pot(1.55f,-1.6f,23,1.2f);pot(-2.3f,-.9f,30,1.0f);pot(2.35f,-.8f,22,.9f);pot(.95f,-2.8f,30,1.1f);}
void lapak(float x,float z,int atap){begin(V{x,1.1f,z},1.8f);
 box(V{x,.45f,z},V{.75f,.45f,.3f},.02f,10);for(int s=-1;s<=1;s+=2)cap(V{x+s*.78f,0,z-.2f},V{x+s*.78f,1.95f,z-.2f},.035f,.035f,20,0);
 for(int i=0;i<6;i++)box(V{x-.75f+i*.3f,2.02f,z},V{.15f,.07f,.55f},.02f,(i%2)?28:atap);
 for(int i=0;i<5;i++){bola(x-.55f+i*.27f,.98f,z+.12f,.1f,(i%2)?22:23);bola(x-.42f+i*.24f,.97f,z-.12f,.09f,(i%2)?19:21);}done();}
void pasar(){lapak(-1.55f,-2.4f,11);lapak(.45f,-2.9f,6);lapak(2.4f,-2.4f,13);pohon(-3.6f,-4.f,1.3f);pohon(1.6f,-4.8f,1.5f);pohon(4.3f,-3.8f,1.2f);
 begin(V{0,1.4f,-6.f},7.f);box(V{0,1.2f,-6.f},V{6.f,1.2f,.2f},.02f,17);box(V{0,2.55f,-5.9f},V{6.2f,.14f,.45f},.04f,25);done();
 pot(2.0f,-1.2f,22,.8f);}
int lantai=0;
void latar(int sc){
 if(sc<=3){lantai=1;dalamRumah(true);}
 else if(sc==7||sc==10||sc==13||sc==14){lantai=1;dalamRumah(false);}
 else if(sc==6||sc==11||sc==12||sc==15){lantai=2;pasar();}
 else if(sc==17||sc==20||sc==24||sc==25){lantai=1;dalamRumah(false);}
 else if(sc==19||sc==22){lantai=2;pasar();}
 else if(sc==18){lantai=2;pohon(3.0f,-2.4f,1.2f);pohon(-3.9f,-2.6f,1.3f);pot(1.9f,-.8f,23,.9f);}
 else if(sc==9){lantai=0;pohon(-3.1f,-1.6f,1.2f);pohon(3.2f,-2.0f,1.35f);pagar(-3.2f);pot(-2.0f,-.6f,22,1.0f);pot(2.0f,-.5f,23,1.0f);}
 else{lantai=0;halaman();}
}
void build(int sc,float t,float k,int spk){
 n=0;ng=0;
 bool kt=spk==1,dt_=spk==2;
 Who me={0,0,0,2,true,false,false,false,kt,false,false,1};
 auto other=[&](int shirt,bool talk,float sc_){me.x=.55f;me.yaw=-.45f;person(me,t);person({-.55f,0,.45f,shirt,false,false,false,false,talk,false,false,sc_},t);};
 if(sc==0){me.sit=true;me.sad=true;person(me,t);table(0,.8f);}
 if(sc==1){person({-1.2f,0,.15f,11,0,1,0,0,0,0,0,1},t);person({-.45f,0,0,12,0,1,0,0,dt_,0,0,1},t);person({.3f,0,0,13,0,1,0,0,0,0,0,1},t);me.x=1.5f;me.yaw=-.2f;me.sit=me.sad=true;person(me,t);table(.15f,1.8f);}
 if(sc==2){person({-.6f,0,.35f,12,0,1,0,0,dt_,0,0,1},t);me.x=.6f;me.yaw=-.35f;me.sit=me.sad=true;person(me,t);table(0,1.15f);}
 if(sc==3){person({-.75f,0,.2f,11,0,1,0,0,0,0,1,1},t);person({0,0,0,12,0,1,0,0,dt_,0,1,1},t);person({.75f,0,-.2f,13,0,1,0,0,0,0,1,1},t);table(0,1.3f);}
 if(sc==4||sc==14){me.z=.6f;me.sad=sc==14;person(me,t);freezers();}
 if(sc==5){me.x=-.45f;me.yaw=.25f;me.sad=true;person(me,t);}
 if(sc==6){me.walk=me.carry=true;person(me,t);}
 if(sc==7){other(15,spk==3,.97f);}
 if(sc==8){other(12,dt_,1);}
 if(sc==9){me.x=1.1f;me.z=.9f;me.yaw=-.3f;person(me,t);
  begin(V{-.2f,1.1f,-1.2f},2.4f);box(V{-.2f,1.0f,-1.3f},V{1.7f,1.0f,.4f},.02f,2);box(V{-.2f,2.08f,-1.2f},V{1.9f,.09f,.6f},.03f,11);
  for(int i=-1;i<=1;i++){box(V{-.2f+i*1.1f,.75f,-.89f},V{.25f,.72f,.02f},.01f,10);box(V{-.2f+i*1.1f+.17f,.75f,-.855f},V{.025f,.025f,.02f},.01f,4);}done();}
 if(sc==10){me.sit=true;me.sad=spk==0;person(me,t);table(0,.8f);begin(V{.02f,.9f,.55f},.5f);box(V{.0f,.86f,.6f},V{.11f,.075f,.085f},.02f,11);box(V{.0f,.945f,.6f},V{.118f,.014f,.092f},.008f,14);done();}
 if(sc==11){other(13,spk==5,.97f);}
 if(sc==12){other(16,spk==6,1.03f);}
 if(sc==13){other(15,spk==4,.72f);}
 if(sc==15){Who a={.5f,.1f,0,2,true,false,true,true,kt,false,false,1,0},b={-.5f,-.35f,0,12,false,false,true,true,dt_,true,false,1,0};person(a,t);person(b,t+.55f);}
 if(sc==16){person({.55f,-.1f,-.4f,2,true,false,false,false,kt,false,false,1,0},t);person({-.35f,.4f,.2f,12,false,false,false,false,dt_,false,false,1,1},t);}
 if(sc==17){person({-.55f,0,.25f,12,false,true,false,false,dt_,true,false,1,2},t);person({.55f,0,-.25f,2,true,true,false,false,kt,false,false,1,0},t);table(0,1.1f);
  begin(V{-.3f,.8f,.55f},.4f);box(V{-.38f,.783f,.55f},V{.16f,.006f,.12f},.002f,28);done();}
 if(sc==18){me.x=.8f;me.z=.6f;me.yaw=-.25f;me.sad=true;person(me,t);
  begin(V{-.3f,1.6f,-3.f},3.6f);box(V{-.3f,1.1f,-3.f},V{2.3f,1.1f,.4f},.02f,14);box(V{-.3f,2.28f,-2.9f},V{2.45f,.09f,.55f},.02f,31);
  box(V{-.3f,.6f,-2.58f},V{.55f,.6f,.02f},.01f,5);for(int i=-1;i<=1;i+=2){box(V{-.3f+i*1.45f,1.3f,-2.58f},V{.4f,.3f,.02f},.01f,24);}
  box(V{-.3f,1.78f,-2.55f},V{1.0f,.22f,.03f},.02f,11);for(int i=0;i<5;i++)box(V{-.95f+i*.33f,1.78f,-2.5f},V{.11f,.09f,.01f},.005f,28);done();
  for(int j=0;j<2;j++){float x=-1.6f+j*.9f;begin(V{x,3.3f,-3.2f},1.6f);cap(V{x,2.2f,-3.2f},V{x,3.35f,-3.2f},.17f,.14f,11,0);
   for(int i=0;i<3;i++){float q=fmodf(t*.45f+i*.33f+j*.17f,1.f);bola(x+q*.45f,3.5f+q*1.1f,-3.2f,.1f+q*.18f,28);}done();}}
 if(sc==19){Who a={.55f,-.25f,0,2,true,false,true,false,kt,false,false,1,4},b={-.55f,-.25f,0,12,false,false,true,false,dt_,false,false,1,4};person(a,t);person(b,t+.4f);
  begin(V{0,.8f,.45f},1.3f);box(V{0,.62f,.45f},V{.78f,.22f,.26f},.03f,10);box(V{0,.98f,.22f},V{.8f,.03f,.03f},.02f,20);
  for(int i=0;i<4;i++)box(V{-.51f+i*.34f,.96f,.47f},V{.14f,.12f,.18f},.03f,4);
  for(int s=-1;s<=1;s+=2){bola(s*.55f,.22f,.72f,.20f,8);bola(s*.55f,.22f,.86f,.08f,28);}done();}
 if(sc==20){person({.75f,.2f,-.35f,2,true,false,false,false,kt,false,false,1,0},t);person({-.75f,.1f,.35f,12,false,false,false,false,dt_,false,false,1,0},t);
  begin(V{0,1.65f,-1.f},1.2f);box(V{0,1.65f,-1.f},V{.62f,.45f,.02f},.02f,20);box(V{0,1.65f,-.97f},V{.57f,.40f,.01f},.005f,7);
  cap(V{-.4f,1.42f,-.94f},V{-.12f,1.6f,-.94f},.018f,.018f,13,0);cap(V{-.12f,1.6f,-.94f},V{.08f,1.52f,-.94f},.018f,.018f,13,0);cap(V{.08f,1.52f,-.94f},V{.4f,1.86f,-.94f},.018f,.018f,13,0);
  for(int s=-1;s<=1;s+=2)cap(V{s*.45f,0,-1.f},V{s*.45f,1.25f,-1.f},.025f,.025f,20,0);done();}
 if(sc==21){float j=fabsf(sinf(t*5.5f))*.14f;int s0=n;person({-.55f,0,.2f,12,false,false,false,false,dt_,false,true,1,3},t);
  for(int i=s0;i<n;i++){p[i].a.y+=j;p[i].b.y+=p[i].box?0:j;}g[ng-1].c.y+=j;s0=n;
  person({.55f,0,-.2f,2,true,false,false,false,kt,false,true,1,3},t+.3f);
  for(int i=s0;i<n;i++){p[i].a.y+=j;p[i].b.y+=p[i].box?0:j;}g[ng-1].c.y+=j;}
 if(sc==22){me.shirt=12;me.cp=false;me.talk=dt_;other(13,spk==5,.97f);}
 bool gt=spk==7,st=spk==8;
 if(sc==23){person({-.9f,-.1f,.45f,8,false,false,false,false,gt,false,false,1.05f,gt?5:0},t);person({.15f,.1f,-.15f,12,false,false,false,false,dt_,true,false,1,0},t);person({1.0f,-.1f,-.45f,2,true,false,false,false,kt,false,false,1,0},t);}
 if(sc==24){person({-.55f,0,.45f,27,false,false,false,false,st,true,false,.96f,0},t);person({.55f,0,-.45f,12,false,false,false,false,dt_,true,false,1,0},t);}
 if(sc==25){person({-.85f,0,.2f,8,false,true,false,false,gt,false,false,1.03f,0},t);person({0,0,0,12,false,true,false,false,dt_,true,false,1,2},t);person({.85f,0,-.2f,2,true,true,false,false,kt,false,false,1,0},t);table(0,1.4f);
  begin(V{-.3f,.8f,.55f},1.f);for(int i=-1;i<=1;i++)box(V{i*.5f,.783f,.55f},V{.13f,.006f,.11f},.002f,28);done();}
 if(sc==26){person({-.47f,0,1.5708f,8,false,false,false,false,gt,false,false,1.02f,6},t);person({.47f,0,-1.5708f,12,false,false,false,false,dt_,false,false,1,6},t);person({.2f,-.9f,0,2,true,false,false,false,kt,false,false,1,0},t);}
 latar(sc);
}
V col[]={{.30f,.29f,.30f},{.72f,.46f,.32f},{.80f,.80f,.76f},{.09f,.14f,.24f},{.55f,.82f,.95f},{.05f,.16f,.10f},{.06f,.28f,.65f},{.9f,.9f,.9f},{.03f,.02f,.02f},{.35f,.08f,.07f},{.36f,.17f,.07f},{.6f,.08f,.08f},{.25f,.07f,.35f},{.08f,.35f,.16f},{.45f,.55f,.62f},{.75f,.22f,.38f},{.30f,.20f,.10f},
 {.78f,.62f,.40f},{.13f,.36f,.07f},{.05f,.27f,.06f},{.22f,.12f,.05f},{.55f,.18f,.07f},{.85f,.04f,.08f},{.95f,.68f,.04f},{.30f,.58f,.85f},{.42f,.07f,.04f},{.40f,.23f,.10f},{.12f,.40f,.40f},{.90f,.88f,.82f},{1.f,.82f,.38f},{.92f,.28f,.52f},{.36f,.34f,.31f}};
int main(int argc,char**argv){
 const int W=atoi(argv[1]),H=atoi(argv[2]);std::vector<unsigned char> img(W*H*3);
 int sc,spk;float k,t;
 int zm,pikir;
 while(scanf("%d %f %f %d %d %d",&sc,&k,&t,&spk,&zm,&pikir)==6){adaBicara=false;build(sc,t,k,spk);
  // sudut awal, sudut akhir, jarak, tinggi target, tinggi kamera
  float C[27][5]={{-.4f,.15f,2.8f,1.05f,1.45f},{.1f,-.1f,4.6f,.85f,1.5f},{-.1f,.1f,3.1f,1.0f,1.4f},{.2f,-.2f,3.2f,1.0f,1.4f},{-.25f,.25f,4.8f,.75f,1.8f},{.1f,-.1f,2.6f,1.2f,1.5f},{-.7f,.7f,4.1f,.90f,1.25f},
   {-.2f,.2f,3.7f,.95f,1.4f},{.25f,-.2f,3.7f,.95f,1.4f},{-.3f,.25f,6.0f,.95f,1.7f},{-.15f,.3f,2.3f,.95f,1.55f},{-.25f,.15f,3.7f,.95f,1.4f},{.2f,-.2f,3.7f,.95f,1.4f},{-.15f,.2f,3.5f,.9f,1.35f},{.3f,-.25f,4.6f,.75f,1.7f},{-.45f,.35f,3.9f,.95f,1.35f},{.25f,-.2f,3.4f,1.05f,1.45f},{-.2f,.2f,3.2f,.95f,1.6f},{.2f,-.15f,5.2f,1.2f,1.5f},{-.45f,.35f,4.0f,.9f,1.45f},{.15f,-.2f,3.9f,1.1f,1.45f},{-.2f,.25f,3.8f,1.15f,1.4f},{-.25f,.15f,3.7f,.95f,1.4f},{-.25f,.15f,4.2f,.95f,1.4f},{-.2f,.2f,3.7f,.95f,1.4f},{-.15f,.15f,3.6f,1.0f,1.6f},{-.2f,.2f,3.6f,.95f,1.4f}};
  float an=C[sc][0]+(C[sc][1]-C[sc][0])*k,D=C[sc][2];
  bool tegak=H>W; float unit=tegak?W*1.0f:H*1.0f;
  float Z[27]={1,1.45f,1.08f,1.28f,1.78f,1,1,1,1,1.15f,1,1,1,1,1.78f,1,1,1.08f,1.15f,1.05f,1.05f,1,1,1.1f,1,1.15f,1};if(tegak)D*=Z[sc];V ta={0,C[sc][3],0},ro={sinf(an)*D,C[sc][4],cosf(an)*D};
  // di jeda antar kalimat, kamera tetap di pembicara terakhir
  static V akhir;static int scAkhir=-1;
  if(zm==1&&adaBicara){akhir=fokusBicara;scAkhir=sc;}
  if(zm){V h=(zm==1)?(adaBicara?fokusBicara:(scAkhir==sc?akhir:fokusAku)):fokusAku;
   D=(tegak?2.0f:1.7f)*(1-.08f*k);ta={h.x,h.y-.14f,h.z};ro={h.x+sinf(an*.6f)*D,h.y+.06f,h.z+cosf(an*.6f)*D};}
  if(pikir){ta.y+=.28f;ro.y+=.28f;}
  V fw=nz(ta-ro),rt=nz(V{-fw.z,0,fw.x}),up={rt.y*fw.z-rt.z*fw.y,rt.z*fw.x-rt.x*fw.z,rt.x*fw.y-rt.y*fw.x};
  V L=nz(V{.55f,.65f,.55f});
  
  #pragma omp parallel for schedule(dynamic,4)
  for(int y=0;y<H;y++)for(int x=0;x<W;x++){
   float u=(x-W/2.f)/unit,v=(H/2.f-y)/unit;V rd=nz(fw*1.65f+rt*u+up*v);
   float s=0;int m=0,hit=0;
   for(int i=0;i<150&&s<30;i++){float d=mapf(ro+rd*s,&m);if(d<.0015f){hit=1;break;}s+=d*.9f;}
   float g=max(0.f,1-fabsf(rd.y)*2);V sky={.22f+.55f*g,.46f+.38f*g,.85f+.1f*g};
   if(sc==14)sky={.03f,.04f,.10f}; else if(sc<4||sc==5)sky={.10f+.5f*g,.10f+.2f*g,.28f+.05f*g};V c=sky;
   if(hit&&0){}
   if(hit){V q=ro+rd*s;const float e=.001f;
    V nr=nz(V{mapf(q+V{e,0,0},0)-mapf(q-V{e,0,0},0),mapf(q+V{0,e,0},0)-mapf(q-V{0,e,0},0),mapf(q+V{0,0,e},0)-mapf(q-V{0,0,e},0)});
    float sh=1,z=.02f;for(int i=0;i<40&&z<2.5f;i++){float d=mapf(q+nr*.003f+L*z,0);sh=min(sh,9*d/z);if(sh<.02f)break;z+=max(d,.012f);}
    sh=max(#include <cstdio>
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
float sd(const P&q,V x){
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
  if(w.pose==5&&s>0){el=V{.30f,1.22f,.20f}+u;wr=V{.20f,1.30f+.025f*sinf(t*7),.47f}+u;}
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
void freezers(){for(int j=0;j<2;j++){begin(V{j?1.25f:-1.25f,.5f,-.3f},1.3f);
  for(int i=0;i<3;i++){float x=(j?1:-1)*(.55f+i*.7f);
   box(V{x,.45f,-.3f},V{.29f,.40f,.28f},.035f,7);box(V{x,.93f,-.3f},V{.30f,.04f,.29f},.02f,14);box(V{x,.93f,.03f},V{.09f,.012f,.015f},.008f,6);}
  done();}}
// ---------- latar tempat ----------
void bola(float x,float y,float z,float r,int m){cap(V{x,y,z},V{x,y,z},r,r,m,0);}
void pot(float x,float z,int bunga,float s){begin(V{x,.45f*s,z},.75f*s);
 cap(V{x,.08f*s,z},V{x,.30f*s,z},.12f*s,.19f*s,21,0);
 bola(x,.46f*s,z,.17f*s,19);bola(x-.12f*s,.56f*s,z,.11f*s,19);bola(x+.12f*s,.54f*s,z,.12f*s,19);
 bola(x-.14f*s,.66f*s,z+.07f*s,.055f*s,bunga);bola(x+.05f*s,.66f*s,z+.11f*s,.055f*s,bunga);bola(x+.17f*s,.62f*s,z+.05f*s,.05f*s,bunga);done();}
void pohon(float x,float z,float s){begin(V{x,1.7f*s,z},2.0f*s);
 cap(V{x,0,z},V{x,1.5f*s,z},.17f*s,.10f*s,20,0);
 bola(x,2.1f*s,z,.75f*s,19);bola(x-.55f*s,1.75f*s,z,.5f*s,19);bola(x+.55f*s,1.8f*s,z,.52f*s,19);bola(x+.1f*s,2.65f*s,z,.48f*s,19);done();}
void jendela(float x,float y,float z){begin(V{x,y,z},.9f);
 box(V{x,y,z},V{.48f,.55f,.04f},.01f,28);box(V{x,y,z+.035f},V{.41f,.48f,.02f},.005f,24);
 box(V{x,y,z+.06f},V{.018f,.48f,.012f},.004f,28);box(V{x,y,z+.06f},V{.41f,.018f,.012f},.004f,28);
 box(V{x-.56f,y,z+.05f},V{.09f,.62f,.03f},.02f,11);box(V{x+.56f,y,z+.05f},V{.09f,.62f,.03f},.02f,11);done();}
void rumah(float x,float z){begin(V{x,1.6f,z},3.6f);
 box(V{x,1.2f,z},V{1.9f,1.2f,.25f},.02f,17);box(V{x,2.55f,z+.1f},V{2.2f,.14f,.55f},.05f,25);box(V{x,2.82f,z},V{1.7f,.14f,.4f},.05f,25);box(V{x,3.07f,z},V{1.1f,.12f,.3f},.05f,25);
 box(V{x,.85f,z+.27f},V{.38f,.85f,.02f},.01f,10);bola(x+.24f,.85f,z+.32f,.035f,23);box(V{x,.04f,z+.5f},V{.6f,.05f,.3f},.02f,31);done();
 jendela(x-1.15f,1.4f,z+.27f);jendela(x+1.15f,1.4f,z+.27f);}
void pagar(float z){begin(V{0,.4f,z},4.5f);
 for(float x=-4;x<=4;x+=.42f)box(V{x,.36f,z},V{.045f,.36f,.025f},.02f,28);
 box(V{0,.52f,z-.03f},V{4.1f,.04f,.02f},.01f,28);done();}
void dalamRumah(bool warung){
 begin(V{0,2.5f,-2.3f},8.f);box(V{0,3.f,-2.3f},V{6.f,3.f,.1f},.01f,warung?27:17);box(V{0,.5f,-2.17f},V{6.f,.5f,.03f},.01f,warung?10:28);done();
 jendela(-1.05f,1.95f,-2.15f);
 if(warung){
  begin(V{.95f,2.0f,-2.15f},.9f);box(V{.95f,2.0f,-2.17f},V{.55f,.42f,.03f},.02f,10);box(V{.95f,2.0f,-2.14f},V{.49f,.36f,.01f},.005f,5);
  for(int i=0;i<4;i++)box(V{.85f,2.22f-i*.14f,-2.11f},V{.3f-.04f*(i%2),.018f,.006f},.004f,i?28:23);done();
  for(int i=-2;i<=2;i++){float x=i*.95f;begin(V{x,2.9f,-1.5f},.7f);cap(V{x,3.4f,-1.5f},V{x,2.9f,-1.5f},.008f,.008f,8,0);bola(x,2.78f,-1.5f,.12f,29);done();}
 }else{
  begin(V{.95f,2.05f,-2.15f},.8f);box(V{.8f,2.05f,-2.17f},V{.27f,.34f,.03f},.02f,10);box(V{.8f,2.05f,-2.13f},V{.21f,.28f,.01f},.005f,24);bola(.8f,2.08f,-2.13f,.085f,1);
  bola(1.45f,2.3f,-2.17f,.19f,28);cap(V{1.45f,2.3f,-1.97f},V{1.45f,2.43f,-1.97f},.012f,.012f,8,0);cap(V{1.45f,2.3f,-1.97f},V{1.54f,2.3f,-1.97f},.012f,.012f,8,0);done();
  begin(V{1.75f,.8f,-1.95f},1.3f);box(V{1.75f,.62f,-1.97f},V{.55f,.62f,.22f},.02f,10);box(V{1.75f,.85f,-1.74f},V{.48f,.012f,.01f},.004f,20);box(V{1.75f,.45f,-1.74f},V{.48f,.012f,.01f},.004f,20);
  cap(V{1.55f,1.3f,-1.95f},V{1.55f,1.48f,-1.95f},.07f,.04f,24,0);bola(1.95f,1.37f,-1.95f,.11f,23);done();
 }
 pot(-1.65f,-1.7f,22,1.5f);pot(1.15f,-1.75f,30,1.0f);pot(-2.6f,-1.4f,23,1.2f);}
void halaman(){rumah(-.3f,-3.6f);pohon(-2.9f,-2.4f,1.15f);pohon(2.7f,-2.8f,1.3f);pohon(4.4f,-4.5f,1.4f);pohon(-4.6f,-4.8f,1.4f);
 pagar(-5.2f);pot(-1.55f,-1.5f,22,1.2f);pot(1.55f,-1.6f,23,1.2f);pot(-2.3f,-.9f,30,1.0f);pot(2.35f,-.8f,22,.9f);pot(.95f,-2.8f,30,1.1f);}
void lapak(float x,float z,int atap){begin(V{x,1.1f,z},1.8f);
 box(V{x,.45f,z},V{.75f,.45f,.3f},.02f,10);for(int s=-1;s<=1;s+=2)cap(V{x+s*.78f,0,z-.2f},V{x+s*.78f,1.95f,z-.2f},.035f,.035f,20,0);
 for(int i=0;i<6;i++)box(V{x-.75f+i*.3f,2.02f,z},V{.15f,.07f,.55f},.02f,(i%2)?28:atap);
 for(int i=0;i<5;i++){bola(x-.55f+i*.27f,.98f,z+.12f,.1f,(i%2)?22:23);bola(x-.42f+i*.24f,.97f,z-.12f,.09f,(i%2)?19:21);}done();}
void pasar(){lapak(-1.55f,-2.4f,11);lapak(.45f,-2.9f,6);lapak(2.4f,-2.4f,13);pohon(-3.6f,-4.f,1.3f);pohon(1.6f,-4.8f,1.5f);pohon(4.3f,-3.8f,1.2f);
 begin(V{0,1.4f,-6.f},7.f);box(V{0,1.2f,-6.f},V{6.f,1.2f,.2f},.02f,17);box(V{0,2.55f,-5.9f},V{6.2f,.14f,.45f},.04f,25);done();
 pot(2.0f,-1.2f,22,.8f);}
int lantai=0;
void latar(int sc){
 if(sc<=3){lantai=1;dalamRumah(true);}
 else if(sc==7||sc==10||sc==13||sc==14){lantai=1;dalamRumah(false);}
 else if(sc==6||sc==11||sc==12||sc==15){lantai=2;pasar();}
 else if(sc==17||sc==20||sc==24||sc==25){lantai=1;dalamRumah(false);}
 else if(sc==19||sc==22){lantai=2;pasar();}
 else if(sc==18){lantai=2;pohon(3.0f,-2.4f,1.2f);pohon(-3.9f,-2.6f,1.3f);pot(1.9f,-.8f,23,.9f);}
 else if(sc==9){lantai=0;pohon(-3.1f,-1.6f,1.2f);pohon(3.2f,-2.0f,1.35f);pagar(-3.2f);pot(-2.0f,-.6f,22,1.0f);pot(2.0f,-.5f,23,1.0f);}
 else{lantai=0;halaman();}
}
void build(int sc,float t,float k,int spk){
 n=0;ng=0;
 bool kt=spk==1,dt_=spk==2;
 Who me={0,0,0,2,true,false,false,false,kt,false,false,1};
 auto other=[&](int shirt,bool talk,float sc_){me.x=.55f;me.yaw=-.45f;person(me,t);person({-.55f,0,.45f,shirt,false,false,false,false,talk,false,false,sc_},t);};
 if(sc==0){me.sit=true;me.sad=true;person(me,t);table(0,.8f);}
 if(sc==1){person({-1.2f,0,.15f,11,0,1,0,0,0,0,0,1},t);person({-.45f,0,0,12,0,1,0,0,dt_,0,0,1},t);person({.3f,0,0,13,0,1,0,0,0,0,0,1},t);me.x=1.5f;me.yaw=-.2f;me.sit=me.sad=true;person(me,t);table(.15f,1.8f);}
 if(sc==2){person({-.6f,0,.35f,12,0,1,0,0,dt_,0,0,1},t);me.x=.6f;me.yaw=-.35f;me.sit=me.sad=true;person(me,t);table(0,1.15f);}
 if(sc==3){person({-.75f,0,.2f,11,0,1,0,0,0,0,1,1},t);person({0,0,0,12,0,1,0,0,dt_,0,1,1},t);person({.75f,0,-.2f,13,0,1,0,0,0,0,1,1},t);table(0,1.3f);}
 if(sc==4||sc==14){me.z=.6f;me.sad=sc==14;person(me,t);freezers();}
 if(sc==5){me.x=-.45f;me.yaw=.25f;me.sad=true;person(me,t);}
 if(sc==6){me.walk=me.carry=true;person(me,t);}
 if(sc==7){other(15,spk==3,.97f);}
 if(sc==8){other(12,dt_,1);}
 if(sc==9){me.x=1.1f;me.z=.9f;me.yaw=-.3f;person(me,t);
  begin(V{-.2f,1.1f,-1.2f},2.4f);box(V{-.2f,1.0f,-1.3f},V{1.7f,1.0f,.4f},.02f,2);box(V{-.2f,2.08f,-1.2f},V{1.9f,.09f,.6f},.03f,11);
  for(int i=-1;i<=1;i++){box(V{-.2f+i*1.1f,.75f,-.89f},V{.25f,.72f,.02f},.01f,10);box(V{-.2f+i*1.1f+.17f,.75f,-.855f},V{.025f,.025f,.02f},.01f,4);}done();}
 if(sc==10){me.sit=true;me.sad=spk==0;person(me,t);table(0,.8f);begin(V{.02f,.9f,.55f},.5f);box(V{.0f,.86f,.6f},V{.11f,.075f,.085f},.02f,11);box(V{.0f,.945f,.6f},V{.118f,.014f,.092f},.008f,14);done();}
 if(sc==11){other(13,spk==5,.97f);}
 if(sc==12){other(16,spk==6,1.03f);}
 if(sc==13){other(15,spk==4,.72f);}
 if(sc==15){Who a={.5f,.1f,0,2,true,false,true,true,kt,false,false,1,0},b={-.5f,-.35f,0,12,false,false,true,true,dt_,true,false,1,0};person(a,t);person(b,t+.55f);}
 if(sc==16){person({.55f,-.1f,-.4f,2,true,false,false,false,kt,false,false,1,0},t);person({-.35f,.4f,.2f,12,false,false,false,false,dt_,false,false,1,1},t);}
 if(sc==17){person({-.55f,0,.25f,12,false,true,false,false,dt_,true,false,1,2},t);person({.55f,0,-.25f,2,true,true,false,false,kt,false,false,1,0},t);table(0,1.1f);
  begin(V{-.3f,.8f,.55f},.4f);box(V{-.38f,.783f,.55f},V{.16f,.006f,.12f},.002f,28);done();}
 if(sc==18){me.x=.8f;me.z=.6f;me.yaw=-.25f;me.sad=true;person(me,t);
  begin(V{-.3f,1.6f,-3.f},3.6f);box(V{-.3f,1.1f,-3.f},V{2.3f,1.1f,.4f},.02f,14);box(V{-.3f,2.28f,-2.9f},V{2.45f,.09f,.55f},.02f,31);
  box(V{-.3f,.6f,-2.58f},V{.55f,.6f,.02f},.01f,5);for(int i=-1;i<=1;i+=2){box(V{-.3f+i*1.45f,1.3f,-2.58f},V{.4f,.3f,.02f},.01f,24);}
  box(V{-.3f,1.78f,-2.55f},V{1.0f,.22f,.03f},.02f,11);for(int i=0;i<5;i++)box(V{-.95f+i*.33f,1.78f,-2.5f},V{.11f,.09f,.01f},.005f,28);done();
  for(int j=0;j<2;j++){float x=-1.6f+j*.9f;begin(V{x,3.3f,-3.2f},1.6f);cap(V{x,2.2f,-3.2f},V{x,3.35f,-3.2f},.17f,.14f,11,0);
   for(int i=0;i<3;i++){float q=fmodf(t*.45f+i*.33f+j*.17f,1.f);bola(x+q*.45f,3.5f+q*1.1f,-3.2f,.1f+q*.18f,28);}done();}}
 if(sc==19){Who a={.55f,-.25f,0,2,true,false,true,false,kt,false,false,1,4},b={-.55f,-.25f,0,12,false,false,true,false,dt_,false,false,1,4};person(a,t);person(b,t+.4f);
  begin(V{0,.8f,.45f},1.3f);box(V{0,.62f,.45f},V{.78f,.22f,.26f},.03f,10);box(V{0,.98f,.22f},V{.8f,.03f,.03f},.02f,20);
  for(int i=0;i<4;i++)box(V{-.51f+i*.34f,.96f,.47f},V{.14f,.12f,.18f},.03f,4);
  for(int s=-1;s<=1;s+=2){bola(s*.55f,.22f,.72f,.20f,8);bola(s*.55f,.22f,.86f,.08f,28);}done();}
 if(sc==20){person({.75f,.2f,-.35f,2,true,false,false,false,kt,false,false,1,0},t);person({-.75f,.1f,.35f,12,false,false,false,false,dt_,false,false,1,0},t);
  begin(V{0,1.65f,-1.f},1.2f);box(V{0,1.65f,-1.f},V{.62f,.45f,.02f},.02f,20);box(V{0,1.65f,-.97f},V{.57f,.40f,.01f},.005f,7);
  cap(V{-.4f,1.42f,-.94f},V{-.12f,1.6f,-.94f},.018f,.018f,13,0);cap(V{-.12f,1.6f,-.94f},V{.08f,1.52f,-.94f},.018f,.018f,13,0);cap(V{.08f,1.52f,-.94f},V{.4f,1.86f,-.94f},.018f,.018f,13,0);
  for(int s=-1;s<=1;s+=2)cap(V{s*.45f,0,-1.f},V{s*.45f,1.25f,-1.f},.025f,.025f,20,0);done();}
 if(sc==21){float j=fabsf(sinf(t*5.5f))*.14f;int s0=n;person({-.55f,0,.2f,12,false,false,false,false,dt_,false,true,1,3},t);
  for(int i=s0;i<n;i++){p[i].a.y+=j;p[i].b.y+=p[i].box?0:j;}g[ng-1].c.y+=j;s0=n;
  person({.55f,0,-.2f,2,true,false,false,false,kt,false,true,1,3},t+.3f);
  for(int i=s0;i<n;i++){p[i].a.y+=j;p[i].b.y+=p[i].box?0:j;}g[ng-1].c.y+=j;}
 if(sc==22){me.shirt=12;me.cp=false;me.talk=dt_;other(13,spk==5,.97f);}
 bool gt=spk==7,st=spk==8;
 if(sc==23){person({-.9f,-.1f,.45f,8,false,false,false,false,gt,false,false,1.05f,gt?5:0},t);person({.15f,.1f,-.15f,12,false,false,false,false,dt_,true,false,1,0},t);person({1.0f,-.1f,-.45f,2,true,false,false,false,kt,false,false,1,0},t);}
 if(sc==24){person({-.55f,0,.45f,27,false,false,false,false,st,true,false,.96f,0},t);person({.55f,0,-.45f,12,false,false,false,false,dt_,true,false,1,0},t);}
 if(sc==25){person({-.85f,0,.2f,8,false,true,false,false,gt,false,false,1.03f,0},t);person({0,0,0,12,false,true,false,false,dt_,true,false,1,2},t);person({.85f,0,-.2f,2,true,true,false,false,kt,false,false,1,0},t);table(0,1.4f);
  begin(V{-.3f,.8f,.55f},1.f);for(int i=-1;i<=1;i++)box(V{i*.5f,.783f,.55f},V{.13f,.006f,.11f},.002f,28);done();}
 if(sc==26){person({-.47f,0,1.5708f,8,false,false,false,false,gt,false,false,1.02f,6},t);person({.47f,0,-1.5708f,12,false,false,false,false,dt_,false,false,1,6},t);person({.2f,-.9f,0,2,true,false,false,false,kt,false,false,1,0},t);}
 latar(sc);
}
V col[]={{.30f,.29f,.30f},{.72f,.46f,.32f},{.80f,.80f,.76f},{.09f,.14f,.24f},{.55f,.82f,.95f},{.05f,.16f,.10f},{.06f,.28f,.65f},{.9f,.9f,.9f},{.03f,.02f,.02f},{.35f,.08f,.07f},{.36f,.17f,.07f},{.6f,.08f,.08f},{.25f,.07f,.35f},{.08f,.35f,.16f},{.45f,.55f,.62f},{.75f,.22f,.38f},{.30f,.20f,.10f},
 {.78f,.62f,.40f},{.13f,.36f,.07f},{.05f,.27f,.06f},{.22f,.12f,.05f},{.55f,.18f,.07f},{.85f,.04f,.08f},{.95f,.68f,.04f},{.30f,.58f,.85f},{.42f,.07f,.04f},{.40f,.23f,.10f},{.12f,.40f,.40f},{.90f,.88f,.82f},{1.f,.82f,.38f},{.92f,.28f,.52f},{.36f,.34f,.31f}};
int main(int argc,char**argv){
 const int W=atoi(argv[1]),H=atoi(argv[2]);std::vector<unsigned char> img(W*H*3);
 int sc,spk;float k,t;
 int zm,pikir;
 while(scanf("%d %f %f %d %d %d",&sc,&k,&t,&spk,&zm,&pikir)==6){adaBicara=false;build(sc,t,k,spk);
  // sudut awal, sudut akhir, jarak, tinggi target, tinggi kamera
  float C[27][5]={{-.4f,.15f,2.8f,1.05f,1.45f},{.1f,-.1f,4.6f,.85f,1.5f},{-.1f,.1f,3.1f,1.0f,1.4f},{.2f,-.2f,3.2f,1.0f,1.4f},{-.25f,.25f,4.8f,.75f,1.8f},{.1f,-.1f,2.6f,1.2f,1.5f},{-.7f,.7f,4.1f,.90f,1.25f},
   {-.2f,.2f,3.7f,.95f,1.4f},{.25f,-.2f,3.7f,.95f,1.4f},{-.3f,.25f,6.0f,.95f,1.7f},{-.15f,.3f,2.3f,.95f,1.55f},{-.25f,.15f,3.7f,.95f,1.4f},{.2f,-.2f,3.7f,.95f,1.4f},{-.15f,.2f,3.5f,.9f,1.35f},{.3f,-.25f,4.6f,.75f,1.7f},{-.45f,.35f,3.9f,.95f,1.35f},{.25f,-.2f,3.4f,1.05f,1.45f},{-.2f,.2f,3.2f,.95f,1.6f},{.2f,-.15f,5.2f,1.2f,1.5f},{-.45f,.35f,4.0f,.9f,1.45f},{.15f,-.2f,3.9f,1.1f,1.45f},{-.2f,.25f,3.8f,1.15f,1.4f},{-.25f,.15f,3.7f,.95f,1.4f},{-.25f,.15f,4.2f,.95f,1.4f},{-.2f,.2f,3.7f,.95f,1.4f},{-.15f,.15f,3.6f,1.0f,1.6f},{-.2f,.2f,3.6f,.95f,1.4f}};
  float an=C[sc][0]+(C[sc][1]-C[sc][0])*k,D=C[sc][2];
  bool tegak=H>W; float unit=tegak?W*1.0f:H*1.0f;
  float Z[27]={1,1.45f,1.08f,1.28f,1.78f,1,1,1,1,1.15f,1,1,1,1,1.78f,1,1,1.08f,1.15f,1.05f,1.05f,1,1,1.1f,1,1.15f,1};if(tegak)D*=Z[sc];V ta={0,C[sc][3],0},ro={sinf(an)*D,C[sc][4],cosf(an)*D};
  // di jeda antar kalimat, kamera tetap di pembicara terakhir
  static V akhir;static int scAkhir=-1;
  if(zm==1&&adaBicara){akhir=fokusBicara;scAkhir=sc;}
  if(zm){V h=(zm==1)?(adaBicara?fokusBicara:(scAkhir==sc?akhir:fokusAku)):fokusAku;
   D=(tegak?2.0f:1.7f)*(1-.08f*k);ta={h.x,h.y-.14f,h.z};ro={h.x+sinf(an*.6f)*D,h.y+.06f,h.z+cosf(an*.6f)*D};}
  if(pikir){ta.y+=.28f;ro.y+=.28f;}
  V fw=nz(ta-ro),rt=nz(V{-fw.z,0,fw.x}),up={rt.y*fw.z-rt.z*fw.y,rt.z*fw.x-rt.x*fw.z,rt.x*fw.y-rt.y*fw.x};
  V L=nz(V{.55f,.65f,.55f});
  
  #pragma omp parallel for schedule(dynamic,4)
  for(int y=0;y<H;y++)for(int x=0;x<W;x++){
   float u=(x-W/2.f)/unit,v=(H/2.f-y)/unit;V rd=nz(fw*1.65f+rt*u+up*v);
   float s=0;int m=0,hit=0;
   for(int i=0;i<150&&s<30;i++){float d=mapf(ro+rd*s,&m);if(d<.0015f){hit=1;break;}s+=d*.9f;}
   float g=max(0.f,1-fabsf(rd.y)*2);V sky={.22f+.55f*g,.46f+.38f*g,.85f+.1f*g};
   if(sc==14)sky={.03f,.04f,.10f}; else if(sc<4||sc==5)sky={.10f+.5f*g,.10f+.2f*g,.28f+.05f*g};V c=sky;
   if(hit&&0){}
   if(hit){V q=ro+rd*s;const float e=.001f;
    V nr=nz(V{mapf(q+V{e,0,0},0)-mapf(q-V{e,0,0},0),mapf(q+V{0,e,0},0)-mapf(q-V{0,e,0},0),mapf(q+V{0,0,e},0)-mapf(q-V{0,0,e},0)});
    float sh=1,z=.02f;for(int i=0;i<40&&z<2.5f;i++){float d=mapf(q+nr*.003f+L*z,0);sh=min(sh,9*d/z);if(sh<.02f)break;z+=max(d,.012f);}
    sh=max(#include <cstdio>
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
float sd(const P&q,V x){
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
  if(w.pose==3){el=V{s*.36f,1.57f,.06f}+u;wr=V{s*.42f,1.82f+.05f*sinf(t*9+s),.10f}+u;}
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
 if(w.shirt==15||(w.shirt==13&&!w.sit)){int m=w.shirt==15?8:20;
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
void freezers(){for(int j=0;j<2;j++){begin(V{j?1.25f:-1.25f,.5f,-.3f},1.3f);
  for(int i=0;i<3;i++){float x=(j?1:-1)*(.55f+i*.7f);
   box(V{x,.45f,-.3f},V{.29f,.40f,.28f},.035f,7);box(V{x,.93f,-.3f},V{.30f,.04f,.29f},.02f,14);box(V{x,.93f,.03f},V{.09f,.012f,.015f},.008f,6);}
  done();}}
// ---------- latar tempat ----------
void bola(float x,float y,float z,float r,int m){cap(V{x,y,z},V{x,y,z},r,r,m,0);}
void pot(float x,float z,int bunga,float s){begin(V{x,.45f*s,z},.75f*s);
 cap(V{x,.08f*s,z},V{x,.30f*s,z},.12f*s,.19f*s,21,0);
 bola(x,.46f*s,z,.17f*s,19);bola(x-.12f*s,.56f*s,z,.11f*s,19);bola(x+.12f*s,.54f*s,z,.12f*s,19);
 bola(x-.14f*s,.66f*s,z+.07f*s,.055f*s,bunga);bola(x+.05f*s,.66f*s,z+.11f*s,.055f*s,bunga);bola(x+.17f*s,.62f*s,z+.05f*s,.05f*s,bunga);done();}
void pohon(float x,float z,float s){begin(V{x,1.7f*s,z},2.0f*s);
 cap(V{x,0,z},V{x,1.5f*s,z},.17f*s,.10f*s,20,0);
 bola(x,2.1f*s,z,.75f*s,19);bola(x-.55f*s,1.75f*s,z,.5f*s,19);bola(x+.55f*s,1.8f*s,z,.52f*s,19);bola(x+.1f*s,2.65f*s,z,.48f*s,19);done();}
void jendela(float x,float y,float z){begin(V{x,y,z},.9f);
 box(V{x,y,z},V{.48f,.55f,.04f},.01f,28);box(V{x,y,z+.035f},V{.41f,.48f,.02f},.005f,24);
 box(V{x,y,z+.06f},V{.018f,.48f,.012f},.004f,28);box(V{x,y,z+.06f},V{.41f,.018f,.012f},.004f,28);
 box(V{x-.56f,y,z+.05f},V{.09f,.62f,.03f},.02f,11);box(V{x+.56f,y,z+.05f},V{.09f,.62f,.03f},.02f,11);done();}
void rumah(float x,float z){begin(V{x,1.6f,z},3.6f);
 box(V{x,1.2f,z},V{1.9f,1.2f,.25f},.02f,17);box(V{x,2.55f,z+.1f},V{2.2f,.14f,.55f},.05f,25);box(V{x,2.82f,z},V{1.7f,.14f,.4f},.05f,25);box(V{x,3.07f,z},V{1.1f,.12f,.3f},.05f,25);
 box(V{x,.85f,z+.27f},V{.38f,.85f,.02f},.01f,10);bola(x+.24f,.85f,z+.32f,.035f,23);box(V{x,.04f,z+.5f},V{.6f,.05f,.3f},.02f,31);done();
 jendela(x-1.15f,1.4f,z+.27f);jendela(x+1.15f,1.4f,z+.27f);}
void pagar(float z){begin(V{0,.4f,z},4.5f);
 for(float x=-4;x<=4;x+=.42f)box(V{x,.36f,z},V{.045f,.36f,.025f},.02f,28);
 box(V{0,.52f,z-.03f},V{4.1f,.04f,.02f},.01f,28);done();}
void dalamRumah(bool warung){
 begin(V{0,2.5f,-2.3f},8.f);box(V{0,3.f,-2.3f},V{6.f,3.f,.1f},.01f,warung?27:17);box(V{0,.5f,-2.17f},V{6.f,.5f,.03f},.01f,warung?10:28);done();
 jendela(-1.05f,1.95f,-2.15f);
 if(warung){
  begin(V{.95f,2.0f,-2.15f},.9f);box(V{.95f,2.0f,-2.17f},V{.55f,.42f,.03f},.02f,10);box(V{.95f,2.0f,-2.14f},V{.49f,.36f,.01f},.005f,5);
  for(int i=0;i<4;i++)box(V{.85f,2.22f-i*.14f,-2.11f},V{.3f-.04f*(i%2),.018f,.006f},.004f,i?28:23);done();
  for(int i=-2;i<=2;i++){float x=i*.95f;begin(V{x,2.9f,-1.5f},.7f);cap(V{x,3.4f,-1.5f},V{x,2.9f,-1.5f},.008f,.008f,8,0);bola(x,2.78f,-1.5f,.12f,29);done();}
 }else{
  begin(V{.95f,2.05f,-2.15f},.8f);box(V{.8f,2.05f,-2.17f},V{.27f,.34f,.03f},.02f,10);box(V{.8f,2.05f,-2.13f},V{.21f,.28f,.01f},.005f,24);bola(.8f,2.08f,-2.13f,.085f,1);
  bola(1.45f,2.3f,-2.17f,.19f,28);cap(V{1.45f,2.3f,-1.97f},V{1.45f,2.43f,-1.97f},.012f,.012f,8,0);cap(V{1.45f,2.3f,-1.97f},V{1.54f,2.3f,-1.97f},.012f,.012f,8,0);done();
  begin(V{1.75f,.8f,-1.95f},1.3f);box(V{1.75f,.62f,-1.97f},V{.55f,.62f,.22f},.02f,10);box(V{1.75f,.85f,-1.74f},V{.48f,.012f,.01f},.004f,20);box(V{1.75f,.45f,-1.74f},V{.48f,.012f,.01f},.004f,20);
  cap(V{1.55f,1.3f,-1.95f},V{1.55f,1.48f,-1.95f},.07f,.04f,24,0);bola(1.95f,1.37f,-1.95f,.11f,23);done();
 }
 pot(-1.65f,-1.7f,22,1.5f);pot(1.15f,-1.75f,30,1.0f);pot(-2.6f,-1.4f,23,1.2f);}
void halaman(){rumah(-.3f,-3.6f);pohon(-2.9f,-2.4f,1.15f);pohon(2.7f,-2.8f,1.3f);pohon(4.4f,-4.5f,1.4f);pohon(-4.6f,-4.8f,1.4f);
 pagar(-5.2f);pot(-1.55f,-1.5f,22,1.2f);pot(1.55f,-1.6f,23,1.2f);pot(-2.3f,-.9f,30,1.0f);pot(2.35f,-.8f,22,.9f);pot(.95f,-2.8f,30,1.1f);}
void lapak(float x,float z,int atap){begin(V{x,1.1f,z},1.8f);
 box(V{x,.45f,z},V{.75f,.45f,.3f},.02f,10);for(int s=-1;s<=1;s+=2)cap(V{x+s*.78f,0,z-.2f},V{x+s*.78f,1.95f,z-.2f},.035f,.035f,20,0);
 for(int i=0;i<6;i++)box(V{x-.75f+i*.3f,2.02f,z},V{.15f,.07f,.55f},.02f,(i%2)?28:atap);
 for(int i=0;i<5;i++){bola(x-.55f+i*.27f,.98f,z+.12f,.1f,(i%2)?22:23);bola(x-.42f+i*.24f,.97f,z-.12f,.09f,(i%2)?19:21);}done();}
void pasar(){lapak(-1.55f,-2.4f,11);lapak(.45f,-2.9f,6);lapak(2.4f,-2.4f,13);pohon(-3.6f,-4.f,1.3f);pohon(1.6f,-4.8f,1.5f);pohon(4.3f,-3.8f,1.2f);
 begin(V{0,1.4f,-6.f},7.f);box(V{0,1.2f,-6.f},V{6.f,1.2f,.2f},.02f,17);box(V{0,2.55f,-5.9f},V{6.2f,.14f,.45f},.04f,25);done();
 pot(2.0f,-1.2f,22,.8f);}
int lantai=0;
void latar(int sc){
 if(sc<=3){lantai=1;dalamRumah(true);}
 else if(sc==7||sc==10||sc==13||sc==14){lantai=1;dalamRumah(false);}
 else if(sc==6||sc==11||sc==12||sc==15){lantai=2;pasar();}
 else if(sc==17||sc==20){lantai=1;dalamRumah(false);}
 else if(sc==19||sc==22){lantai=2;pasar();}
 else if(sc==18){lantai=2;pohon(3.0f,-2.4f,1.2f);pohon(-3.9f,-2.6f,1.3f);pot(1.9f,-.8f,23,.9f);}
 else if(sc==9){lantai=0;pohon(-3.1f,-1.6f,1.2f);pohon(3.2f,-2.0f,1.35f);pagar(-3.2f);pot(-2.0f,-.6f,22,1.0f);pot(2.0f,-.5f,23,1.0f);}
 else{lantai=0;halaman();}
}
void build(int sc,float t,float k,int spk){
 n=0;ng=0;
 bool kt=spk==1,dt_=spk==2;
 Who me={0,0,0,2,true,false,false,false,kt,false,false,1};
 auto other=[&](int shirt,bool talk,float sc_){me.x=.55f;me.yaw=-.45f;person(me,t);person({-.55f,0,.45f,shirt,false,false,false,false,talk,false,false,sc_},t);};
 if(sc==0){me.sit=true;me.sad=true;person(me,t);table(0,.8f);}
 if(sc==1){person({-1.2f,0,.15f,11,0,1,0,0,0,0,0,1},t);person({-.45f,0,0,12,0,1,0,0,dt_,0,0,1},t);person({.3f,0,0,13,0,1,0,0,0,0,0,1},t);me.x=1.5f;me.yaw=-.2f;me.sit=me.sad=true;person(me,t);table(.15f,1.8f);}
 if(sc==2){person({-.6f,0,.35f,12,0,1,0,0,dt_,0,0,1},t);me.x=.6f;me.yaw=-.35f;me.sit=me.sad=true;person(me,t);table(0,1.15f);}
 if(sc==3){person({-.75f,0,.2f,11,0,1,0,0,0,0,1,1},t);person({0,0,0,12,0,1,0,0,dt_,0,1,1},t);person({.75f,0,-.2f,13,0,1,0,0,0,0,1,1},t);table(0,1.3f);}
 if(sc==4||sc==14){me.z=.6f;me.sad=sc==14;person(me,t);freezers();}
 if(sc==5){me.x=-.45f;me.yaw=.25f;me.sad=true;person(me,t);}
 if(sc==6){me.walk=me.carry=true;person(me,t);}
 if(sc==7){other(15,spk==3,.97f);}
 if(sc==8){other(12,dt_,1);}
 if(sc==9){me.x=1.1f;me.z=.9f;me.yaw=-.3f;person(me,t);
  begin(V{-.2f,1.1f,-1.2f},2.4f);box(V{-.2f,1.0f,-1.3f},V{1.7f,1.0f,.4f},.02f,2);box(V{-.2f,2.08f,-1.2f},V{1.9f,.09f,.6f},.03f,11);
  for(int i=-1;i<=1;i++){box(V{-.2f+i*1.1f,.75f,-.89f},V{.25f,.72f,.02f},.01f,10);box(V{-.2f+i*1.1f+.17f,.75f,-.855f},V{.025f,.025f,.02f},.01f,4);}done();}
 if(sc==10){me.sit=true;me.sad=spk==0;person(me,t);table(0,.8f);begin(V{.02f,.9f,.55f},.5f);box(V{.0f,.86f,.6f},V{.11f,.075f,.085f},.02f,11);box(V{.0f,.945f,.6f},V{.118f,.014f,.092f},.008f,14);done();}
 if(sc==11){other(13,spk==5,.97f);}
 if(sc==12){other(16,spk==6,1.03f);}
 if(sc==13){other(15,spk==4,.72f);}
 if(sc==15){Who a={.5f,.1f,0,2,true,false,true,true,kt,false,false,1,0},b={-.5f,-.35f,0,12,false,false,true,true,dt_,true,false,1,0};person(a,t);person(b,t+.55f);}
 if(sc==16){person({.55f,-.1f,-.4f,2,true,false,false,false,kt,false,false,1,0},t);person({-.35f,.4f,.2f,12,false,false,false,false,dt_,false,false,1,1},t);}
 if(sc==17){person({-.55f,0,.25f,12,false,true,false,false,dt_,true,false,1,2},t);person({.55f,0,-.25f,2,true,true,false,false,kt,false,false,1,0},t);table(0,1.1f);
  begin(V{-.3f,.8f,.55f},.4f);box(V{-.38f,.783f,.55f},V{.16f,.006f,.12f},.002f,28);done();}
 if(sc==18){me.x=.8f;me.z=.6f;me.yaw=-.25f;me.sad=true;person(me,t);
  begin(V{-.3f,1.6f,-3.f},3.6f);box(V{-.3f,1.1f,-3.f},V{2.3f,1.1f,.4f},.02f,14);box(V{-.3f,2.28f,-2.9f},V{2.45f,.09f,.55f},.02f,31);
  box(V{-.3f,.6f,-2.58f},V{.55f,.6f,.02f},.01f,5);for(int i=-1;i<=1;i+=2){box(V{-.3f+i*1.45f,1.3f,-2.58f},V{.4f,.3f,.02f},.01f,24);}
  box(V{-.3f,1.78f,-2.55f},V{1.0f,.22f,.03f},.02f,11);for(int i=0;i<5;i++)box(V{-.95f+i*.33f,1.78f,-2.5f},V{.11f,.09f,.01f},.005f,28);done();
  for(int j=0;j<2;j++){float x=-1.6f+j*.9f;begin(V{x,3.3f,-3.2f},1.6f);cap(V{x,2.2f,-3.2f},V{x,3.35f,-3.2f},.17f,.14f,11,0);
   for(int i=0;i<3;i++){float q=fmodf(t*.45f+i*.33f+j*.17f,1.f);bola(x+q*.45f,3.5f+q*1.1f,-3.2f,.1f+q*.18f,28);}done();}}
 if(sc==19){Who a={.55f,-.25f,0,2,true,false,true,false,kt,false,false,1,4},b={-.55f,-.25f,0,12,false,false,true,false,dt_,false,false,1,4};person(a,t);person(b,t+.4f);
  begin(V{0,.8f,.45f},1.3f);box(V{0,.62f,.45f},V{.78f,.22f,.26f},.03f,10);box(V{0,.98f,.22f},V{.8f,.03f,.03f},.02f,20);
  for(int i=0;i<4;i++)box(V{-.51f+i*.34f,.96f,.47f},V{.14f,.12f,.18f},.03f,4);
  for(int s=-1;s<=1;s+=2){bola(s*.55f,.22f,.72f,.20f,8);bola(s*.55f,.22f,.86f,.08f,28);}done();}
 if(sc==20){person({.75f,.2f,-.35f,2,true,false,false,false,kt,false,false,1,0},t);person({-.75f,.1f,.35f,12,false,false,false,false,dt_,false,false,1,0},t);
  begin(V{0,1.65f,-1.f},1.2f);box(V{0,1.65f,-1.f},V{.62f,.45f,.02f},.02f,20);box(V{0,1.65f,-.97f},V{.57f,.40f,.01f},.005f,7);
  cap(V{-.4f,1.42f,-.94f},V{-.12f,1.6f,-.94f},.018f,.018f,13,0);cap(V{-.12f,1.6f,-.94f},V{.08f,1.52f,-.94f},.018f,.018f,13,0);cap(V{.08f,1.52f,-.94f},V{.4f,1.86f,-.94f},.018f,.018f,13,0);
  for(int s=-1;s<=1;s+=2)cap(V{s*.45f,0,-1.f},V{s*.45f,1.25f,-1.f},.025f,.025f,20,0);done();}
 if(sc==21){float j=fabsf(sinf(t*5.5f))*.14f;int s0=n;person({-.55f,0,.2f,12,false,false,false,false,dt_,false,true,1,3},t);
  for(int i=s0;i<n;i++){p[i].a.y+=j;p[i].b.y+=p[i].box?0:j;}g[ng-1].c.y+=j;s0=n;
  person({.55f,0,-.2f,2,true,false,false,false,kt,false,true,1,3},t+.3f);
  for(int i=s0;i<n;i++){p[i].a.y+=j;p[i].b.y+=p[i].box?0:j;}g[ng-1].c.y+=j;}
 if(sc==22){me.shirt=12;me.cp=false;me.talk=dt_;other(13,spk==5,.97f);}
 latar(sc);
}
V col[]={{.30f,.29f,.30f},{.72f,.46f,.32f},{.80f,.80f,.76f},{.09f,.14f,.24f},{.55f,.82f,.95f},{.05f,.16f,.10f},{.06f,.28f,.65f},{.9f,.9f,.9f},{.03f,.02f,.02f},{.35f,.08f,.07f},{.36f,.17f,.07f},{.6f,.08f,.08f},{.25f,.07f,.35f},{.08f,.35f,.16f},{.45f,.55f,.62f},{.75f,.22f,.38f},{.30f,.20f,.10f},
 {.78f,.62f,.40f},{.13f,.36f,.07f},{.05f,.27f,.06f},{.22f,.12f,.05f},{.55f,.18f,.07f},{.85f,.04f,.08f},{.95f,.68f,.04f},{.30f,.58f,.85f},{.42f,.07f,.04f},{.40f,.23f,.10f},{.12f,.40f,.40f},{.90f,.88f,.82f},{1.f,.82f,.38f},{.92f,.28f,.52f},{.36f,.34f,.31f}};
int main(int argc,char**argv){
 const int W=atoi(argv[1]),H=atoi(argv[2]);std::vector<unsigned char> img(W*H*3);
 int sc,spk;float k,t;
 int zm,pikir;
 while(scanf("%d %f %f %d %d %d",&sc,&k,&t,&spk,&zm,&pikir)==6){adaBicara=false;build(sc,t,k,spk);
  // sudut awal, sudut akhir, jarak, tinggi target, tinggi kamera
  float C[23][5]={{-.4f,.15f,2.8f,1.05f,1.45f},{.1f,-.1f,4.6f,.85f,1.5f},{-.1f,.1f,3.1f,1.0f,1.4f},{.2f,-.2f,3.2f,1.0f,1.4f},{-.25f,.25f,4.8f,.75f,1.8f},{.1f,-.1f,2.6f,1.2f,1.5f},{-.7f,.7f,4.1f,.90f,1.25f},
   {-.2f,.2f,3.7f,.95f,1.4f},{.25f,-.2f,3.7f,.95f,1.4f},{-.3f,.25f,6.0f,.95f,1.7f},{-.15f,.3f,2.3f,.95f,1.55f},{-.25f,.15f,3.7f,.95f,1.4f},{.2f,-.2f,3.7f,.95f,1.4f},{-.15f,.2f,3.5f,.9f,1.35f},{.3f,-.25f,4.6f,.75f,1.7f},{-.45f,.35f,3.9f,.95f,1.35f},{.25f,-.2f,3.4f,1.05f,1.45f},{-.2f,.2f,3.2f,.95f,1.6f},{.2f,-.15f,5.2f,1.2f,1.5f},{-.45f,.35f,4.0f,.9f,1.45f},{.15f,-.2f,3.9f,1.1f,1.45f},{-.2f,.25f,3.8f,1.15f,1.4f},{-.25f,.15f,3.7f,.95f,1.4f}};
  float an=C[sc][0]+(C[sc][1]-C[sc][0])*k,D=C[sc][2];
  bool tegak=H>W; float unit=tegak?W*1.0f:H*1.0f;
  float Z[23]={1,1.45f,1.08f,1.28f,1.78f,1,1,1,1,1.15f,1,1,1,1,1.78f,1,1,1.08f,1.15f,1.05f,1.05f,1,1};if(tegak)D*=Z[sc];V ta={0,C[sc][3],0},ro={sinf(an)*D,C[sc][4],cosf(an)*D};
  // di jeda antar kalimat, kamera tetap di pembicara terakhir
  static V akhir;static int scAkhir=-1;
  if(zm==1&&adaBicara){akhir=fokusBicara;scAkhir=sc;}
  if(zm){V h=(zm==1)?(adaBicara?fokusBicara:(scAkhir==sc?akhir:fokusAku)):fokusAku;
   D=(tegak?2.0f:1.7f)*(1-.08f*k);ta={h.x,h.y-.14f,h.z};ro={h.x+sinf(an*.6f)*D,h.y+.06f,h.z+cosf(an*.6f)*D};}
  if(pikir){ta.y+=.28f;ro.y+=.28f;}
  V fw=nz(ta-ro),rt=nz(V{-fw.z,0,fw.x}),up={rt.y*fw.z-rt.z*fw.y,rt.z*fw.x-rt.x*fw.z,rt.x*fw.y-rt.y*fw.x};
  V L=nz(V{.55f,.65f,.55f});
  
  #pragma omp parallel for schedule(dynamic,4)
  for(int y=0;y<H;y++)for(int x=0;x<W;x++){
   float u=(x-W/2.f)/unit,v=(H/2.f-y)/unit;V rd=nz(fw*1.65f+rt*u+up*v);
   float s=0;int m=0,hit=0;
   for(int i=0;i<150&&s<30;i++){float d=mapf(ro+rd*s,&m);if(d<.0015f){hit=1;break;}s+=d*.9f;}
   float g=max(0.f,1-fabsf(rd.y)*2);V sky={.22f+.55f*g,.46f+.38f*g,.85f+.1f*g};
   if(sc==14)sky={.03f,.04f,.10f}; else if(sc<4||sc==5)sky={.10f+.5f*g,.10f+.2f*g,.28f+.05f*g};V c=sky;
   if(hit&&0){}
   if(hit){V q=ro+rd*s;const float e=.001f;
    V nr=nz(V{mapf(q+V{e,0,0},0)-mapf(q-V{e,0,0},0),mapf(q+V{0,e,0},0)-mapf(q-V{0,e,0},0),mapf(q+V{0,0,e},0)-mapf(q-V{0,0,e},0)});
    float sh=1,z=.02f;for(int i=0;i<40&&z<2.5f;i++){float d=mapf(q+nr*.003f+L*z,0);sh=min(sh,9*d/z);if(sh<.02f)break;z+=max(d,.012f);}
    sh=max(sh,0.f);
    float ao=min(1.f,.35f+.65f*mapf(q+nr*.06f,0)/.06f);
    float df=max(0.f,dt(nr,L))*sh,am=(.5f+.5f*nr.y)*.45f*ao;
    float rim=powf(1-max(0.f,-dt(nr,rd)),3)*.3f;
    V a=col[m];
    if(m==0){
     if(lantai==1){bool garis=fmodf(q.x+20,.45f)<.015f||fmodf(q.z+20,.9f)<.015f;a=col[26]*(garis?.6f:((((int)floorf((q.x+20)/.45f))&1)?1.1f:.95f));}
     else if(lantai==2){bool petak=(((int)floorf((q.x+20)/.6f)+(int)floorf((q.z+20+((sc==6||sc==15||sc==19)?t*.9f:0))/.6f))&1);a=col[31]*(petak?1.08f:.9f);}
     else{a=col[18]*(.9f+.16f*sinf(q.x*7)*sinf(q.z*9)+.06f*sinf(q.x*31+q.z*17));if(fabsf(q.x)<.75f&&q.z<1.5f&&q.z>-3.2f)a=col[31];}}
    c={a.x*(df*1.25f+am*.8f)+rim*.6f,a.y*(df*1.05f+am*.85f)+rim*.4f,a.z*(df*.85f+am*1.15f)+rim*.3f};
    if(m==4){float sp=powf(max(0.f,dt(nz(L-rd),nr)),40);c=c*.75f+sky*.35f+V{sp,sp,sp};}
    if(m==29)c=a*1.15f;
    if(sc==14&&m!=29)c={c.x*.45f,c.y*.5f,c.z*.75f};
    if(m==0){float fog=1-expf(-max(0.f,s-12)*.12f);c=c*(1-fog)+sky*fog;}}
   unsigned char*px=&img[(y*W+x)*3];px[0]=255*powf(min(c.x,1.f),1/1.9f);px[1]=255*powf(min(c.y,1.f),1/1.9f);px[2]=255*powf(min(c.z,1.f),1/1.9f);}
  fwrite(img.data(),1,img.size(),stdout);fflush(stdout);}
}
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
float sd(const P&q,V x){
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
  if(w.pose==3){el=V{s*.36f,1.57f,.06f}+u;wr=V{s*.42f,1.82f+.05f*sinf(t*9+s),.10f}+u;}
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
 if(w.shirt==15)cap(h+V{0,.08f,-.12f},h+V{0,.08f,-.12f},.07f,.07f,8);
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
void freezers(){for(int j=0;j<2;j++){begin(V{j?1.25f:-1.25f,.5f,-.3f},1.3f);
  for(int i=0;i<3;i++){float x=(j?1:-1)*(.55f+i*.7f);
   box(V{x,.45f,-.3f},V{.29f,.40f,.28f},.035f,7);box(V{x,.93f,-.3f},V{.30f,.04f,.29f},.02f,14);box(V{x,.93f,.03f},V{.09f,.012f,.015f},.008f,6);}
  done();}}
// ---------- latar tempat ----------
void bola(float x,float y,float z,float r,int m){cap(V{x,y,z},V{x,y,z},r,r,m,0);}
void pot(float x,float z,int bunga,float s){begin(V{x,.45f*s,z},.75f*s);
 cap(V{x,.08f*s,z},V{x,.30f*s,z},.12f*s,.19f*s,21,0);
 bola(x,.46f*s,z,.17f*s,19);bola(x-.12f*s,.56f*s,z,.11f*s,19);bola(x+.12f*s,.54f*s,z,.12f*s,19);
 bola(x-.14f*s,.66f*s,z+.07f*s,.055f*s,bunga);bola(x+.05f*s,.66f*s,z+.11f*s,.055f*s,bunga);bola(x+.17f*s,.62f*s,z+.05f*s,.05f*s,bunga);done();}
void pohon(float x,float z,float s){begin(V{x,1.7f*s,z},2.0f*s);
 cap(V{x,0,z},V{x,1.5f*s,z},.17f*s,.10f*s,20,0);
 bola(x,2.1f*s,z,.75f*s,19);bola(x-.55f*s,1.75f*s,z,.5f*s,19);bola(x+.55f*s,1.8f*s,z,.52f*s,19);bola(x+.1f*s,2.65f*s,z,.48f*s,19);done();}
void jendela(float x,float y,float z){begin(V{x,y,z},.9f);
 box(V{x,y,z},V{.48f,.55f,.04f},.01f,28);box(V{x,y,z+.035f},V{.41f,.48f,.02f},.005f,24);
 box(V{x,y,z+.06f},V{.018f,.48f,.012f},.004f,28);box(V{x,y,z+.06f},V{.41f,.018f,.012f},.004f,28);
 box(V{x-.56f,y,z+.05f},V{.09f,.62f,.03f},.02f,11);box(V{x+.56f,y,z+.05f},V{.09f,.62f,.03f},.02f,11);done();}
void rumah(float x,float z){begin(V{x,1.6f,z},3.6f);
 box(V{x,1.2f,z},V{1.9f,1.2f,.25f},.02f,17);box(V{x,2.55f,z+.1f},V{2.2f,.14f,.55f},.05f,25);box(V{x,2.82f,z},V{1.7f,.14f,.4f},.05f,25);box(V{x,3.07f,z},V{1.1f,.12f,.3f},.05f,25);
 box(V{x,.85f,z+.27f},V{.38f,.85f,.02f},.01f,10);bola(x+.24f,.85f,z+.32f,.035f,23);box(V{x,.04f,z+.5f},V{.6f,.05f,.3f},.02f,31);done();
 jendela(x-1.15f,1.4f,z+.27f);jendela(x+1.15f,1.4f,z+.27f);}
void pagar(float z){begin(V{0,.4f,z},4.5f);
 for(float x=-4;x<=4;x+=.42f)box(V{x,.36f,z},V{.045f,.36f,.025f},.02f,28);
 box(V{0,.52f,z-.03f},V{4.1f,.04f,.02f},.01f,28);done();}
void dalamRumah(bool warung){
 begin(V{0,2.5f,-2.3f},8.f);box(V{0,3.f,-2.3f},V{6.f,3.f,.1f},.01f,warung?27:17);box(V{0,.5f,-2.17f},V{6.f,.5f,.03f},.01f,warung?10:28);done();
 jendela(-1.05f,1.95f,-2.15f);
 if(warung){
  begin(V{.95f,2.0f,-2.15f},.9f);box(V{.95f,2.0f,-2.17f},V{.55f,.42f,.03f},.02f,10);box(V{.95f,2.0f,-2.14f},V{.49f,.36f,.01f},.005f,5);
  for(int i=0;i<4;i++)box(V{.85f,2.22f-i*.14f,-2.11f},V{.3f-.04f*(i%2),.018f,.006f},.004f,i?28:23);done();
  for(int i=-2;i<=2;i++){float x=i*.95f;begin(V{x,2.9f,-1.5f},.7f);cap(V{x,3.4f,-1.5f},V{x,2.9f,-1.5f},.008f,.008f,8,0);bola(x,2.78f,-1.5f,.12f,29);done();}
 }else{
  begin(V{.95f,2.05f,-2.15f},.8f);box(V{.8f,2.05f,-2.17f},V{.27f,.34f,.03f},.02f,10);box(V{.8f,2.05f,-2.13f},V{.21f,.28f,.01f},.005f,24);bola(.8f,2.08f,-2.13f,.085f,1);
  bola(1.45f,2.3f,-2.17f,.19f,28);cap(V{1.45f,2.3f,-1.97f},V{1.45f,2.43f,-1.97f},.012f,.012f,8,0);cap(V{1.45f,2.3f,-1.97f},V{1.54f,2.3f,-1.97f},.012f,.012f,8,0);done();
  begin(V{1.75f,.8f,-1.95f},1.3f);box(V{1.75f,.62f,-1.97f},V{.55f,.62f,.22f},.02f,10);box(V{1.75f,.85f,-1.74f},V{.48f,.012f,.01f},.004f,20);box(V{1.75f,.45f,-1.74f},V{.48f,.012f,.01f},.004f,20);
  cap(V{1.55f,1.3f,-1.95f},V{1.55f,1.48f,-1.95f},.07f,.04f,24,0);bola(1.95f,1.37f,-1.95f,.11f,23);done();
 }
 pot(-1.65f,-1.7f,22,1.5f);pot(1.15f,-1.75f,30,1.0f);pot(-2.6f,-1.4f,23,1.2f);}
void halaman(){rumah(-.3f,-3.6f);pohon(-2.9f,-2.4f,1.15f);pohon(2.7f,-2.8f,1.3f);pohon(4.4f,-4.5f,1.4f);pohon(-4.6f,-4.8f,1.4f);
 pagar(-5.2f);pot(-1.55f,-1.5f,22,1.2f);pot(1.55f,-1.6f,23,1.2f);pot(-2.3f,-.9f,30,1.0f);pot(2.35f,-.8f,22,.9f);pot(.95f,-2.8f,30,1.1f);}
void lapak(float x,float z,int atap){begin(V{x,1.1f,z},1.8f);
 box(V{x,.45f,z},V{.75f,.45f,.3f},.02f,10);for(int s=-1;s<=1;s+=2)cap(V{x+s*.78f,0,z-.2f},V{x+s*.78f,1.95f,z-.2f},.035f,.035f,20,0);
 for(int i=0;i<6;i++)box(V{x-.75f+i*.3f,2.02f,z},V{.15f,.07f,.55f},.02f,(i%2)?28:atap);
 for(int i=0;i<5;i++){bola(x-.55f+i*.27f,.98f,z+.12f,.1f,(i%2)?22:23);bola(x-.42f+i*.24f,.97f,z-.12f,.09f,(i%2)?19:21);}done();}
void pasar(){lapak(-1.55f,-2.4f,11);lapak(.45f,-2.9f,6);lapak(2.4f,-2.4f,13);pohon(-3.6f,-4.f,1.3f);pohon(1.6f,-4.8f,1.5f);pohon(4.3f,-3.8f,1.2f);
 begin(V{0,1.4f,-6.f},7.f);box(V{0,1.2f,-6.f},V{6.f,1.2f,.2f},.02f,17);box(V{0,2.55f,-5.9f},V{6.2f,.14f,.45f},.04f,25);done();
 pot(2.0f,-1.2f,22,.8f);}
int lantai=0;
void latar(int sc){
 if(sc<=3){lantai=1;dalamRumah(true);}
 else if(sc==7||sc==10||sc==13||sc==14){lantai=1;dalamRumah(false);}
 else if(sc==6||sc==11||sc==12||sc==15){lantai=2;pasar();}
 else if(sc==17||sc==20){lantai=1;dalamRumah(false);}
 else if(sc==19||sc==22){lantai=2;pasar();}
 else if(sc==18){lantai=2;pohon(3.0f,-2.4f,1.2f);pohon(-3.9f,-2.6f,1.3f);pot(1.9f,-.8f,23,.9f);}
 else if(sc==9){lantai=0;pohon(-3.1f,-1.6f,1.2f);pohon(3.2f,-2.0f,1.35f);pagar(-3.2f);pot(-2.0f,-.6f,22,1.0f);pot(2.0f,-.5f,23,1.0f);}
 else{lantai=0;halaman();}
}
void build(int sc,float t,float k,int spk){
 n=0;ng=0;
 bool kt=spk==1,dt_=spk==2;
 Who me={0,0,0,2,true,false,false,false,kt,false,false,1};
 auto other=[&](int shirt,bool talk,float sc_){me.x=.55f;me.yaw=-.45f;person(me,t);person({-.55f,0,.45f,shirt,false,false,false,false,talk,false,false,sc_},t);};
 if(sc==0){me.sit=true;me.sad=true;person(me,t);table(0,.8f);}
 if(sc==1){person({-1.2f,0,.15f,11,0,1,0,0,0,0,0,1},t);person({-.45f,0,0,12,0,1,0,0,dt_,0,0,1},t);person({.3f,0,0,13,0,1,0,0,0,0,0,1},t);me.x=1.5f;me.yaw=-.2f;me.sit=me.sad=true;person(me,t);table(.15f,1.8f);}
 if(sc==2){person({-.6f,0,.35f,12,0,1,0,0,dt_,0,0,1},t);me.x=.6f;me.yaw=-.35f;me.sit=me.sad=true;person(me,t);table(0,1.15f);}
 if(sc==3){person({-.75f,0,.2f,11,0,1,0,0,0,0,1,1},t);person({0,0,0,12,0,1,0,0,dt_,0,1,1},t);person({.75f,0,-.2f,13,0,1,0,0,0,0,1,1},t);table(0,1.3f);}
 if(sc==4||sc==14){me.z=.6f;me.sad=sc==14;person(me,t);freezers();}
 if(sc==5){me.x=-.45f;me.yaw=.25f;me.sad=true;person(me,t);}
 if(sc==6){me.walk=me.carry=true;person(me,t);}
 if(sc==7){other(15,spk==3,.97f);}
 if(sc==8){other(12,dt_,1);}
 if(sc==9){me.x=1.1f;me.z=.9f;me.yaw=-.3f;person(me,t);
  begin(V{-.2f,1.1f,-1.2f},2.4f);box(V{-.2f,1.0f,-1.3f},V{1.7f,1.0f,.4f},.02f,2);box(V{-.2f,2.08f,-1.2f},V{1.9f,.09f,.6f},.03f,11);
  for(int i=-1;i<=1;i++){box(V{-.2f+i*1.1f,.75f,-.89f},V{.25f,.72f,.02f},.01f,10);box(V{-.2f+i*1.1f+.17f,.75f,-.855f},V{.025f,.025f,.02f},.01f,4);}done();}
 if(sc==10){me.sit=true;me.sad=spk==0;person(me,t);table(0,.8f);begin(V{.02f,.9f,.55f},.5f);box(V{.0f,.86f,.6f},V{.11f,.075f,.085f},.02f,11);box(V{.0f,.945f,.6f},V{.118f,.014f,.092f},.008f,14);done();}
 if(sc==11){other(13,spk==5,.97f);}
 if(sc==12){other(16,spk==6,1.03f);}
 if(sc==13){other(15,spk==4,.72f);}
 if(sc==15){Who a={.5f,.1f,0,2,true,false,true,true,kt,false,false,1,0},b={-.5f,-.35f,0,12,false,false,true,true,dt_,true,false,1,0};person(a,t);person(b,t+.55f);}
 if(sc==16){person({.55f,-.1f,-.4f,2,true,false,false,false,kt,false,false,1,0},t);person({-.35f,.4f,.2f,12,false,false,false,false,dt_,false,false,1,1},t);}
 if(sc==17){person({-.55f,0,.25f,12,false,true,false,false,dt_,true,false,1,2},t);person({.55f,0,-.25f,2,true,true,false,false,kt,false,false,1,0},t);table(0,1.1f);
  begin(V{-.3f,.8f,.55f},.4f);box(V{-.38f,.783f,.55f},V{.16f,.006f,.12f},.002f,28);done();}
 if(sc==18){me.x=.8f;me.z=.6f;me.yaw=-.25f;me.sad=true;person(me,t);
  begin(V{-.3f,1.6f,-3.f},3.6f);box(V{-.3f,1.1f,-3.f},V{2.3f,1.1f,.4f},.02f,14);box(V{-.3f,2.28f,-2.9f},V{2.45f,.09f,.55f},.02f,31);
  box(V{-.3f,.6f,-2.58f},V{.55f,.6f,.02f},.01f,5);for(int i=-1;i<=1;i+=2){box(V{-.3f+i*1.45f,1.3f,-2.58f},V{.4f,.3f,.02f},.01f,24);}
  box(V{-.3f,1.78f,-2.55f},V{1.0f,.22f,.03f},.02f,11);for(int i=0;i<5;i++)box(V{-.95f+i*.33f,1.78f,-2.5f},V{.11f,.09f,.01f},.005f,28);done();
  for(int j=0;j<2;j++){float x=-1.6f+j*.9f;begin(V{x,3.3f,-3.2f},1.6f);cap(V{x,2.2f,-3.2f},V{x,3.35f,-3.2f},.17f,.14f,11,0);
   for(int i=0;i<3;i++){float q=fmodf(t*.45f+i*.33f+j*.17f,1.f);bola(x+q*.45f,3.5f+q*1.1f,-3.2f,.1f+q*.18f,28);}done();}}
 if(sc==19){Who a={.55f,-.25f,0,2,true,false,true,false,kt,false,false,1,4},b={-.55f,-.25f,0,12,false,false,true,false,dt_,false,false,1,4};person(a,t);person(b,t+.4f);
  begin(V{0,.8f,.45f},1.3f);box(V{0,.62f,.45f},V{.78f,.22f,.26f},.03f,10);box(V{0,.98f,.22f},V{.8f,.03f,.03f},.02f,20);
  for(int i=0;i<4;i++)box(V{-.51f+i*.34f,.96f,.47f},V{.14f,.12f,.18f},.03f,4);
  for(int s=-1;s<=1;s+=2){bola(s*.55f,.22f,.72f,.20f,8);bola(s*.55f,.22f,.86f,.08f,28);}done();}
 if(sc==20){person({.75f,.2f,-.35f,2,true,false,false,false,kt,false,false,1,0},t);person({-.75f,.1f,.35f,12,false,false,false,false,dt_,false,false,1,0},t);
  begin(V{0,1.65f,-1.f},1.2f);box(V{0,1.65f,-1.f},V{.62f,.45f,.02f},.02f,20);box(V{0,1.65f,-.97f},V{.57f,.40f,.01f},.005f,7);
  cap(V{-.4f,1.42f,-.94f},V{-.12f,1.6f,-.94f},.018f,.018f,13,0);cap(V{-.12f,1.6f,-.94f},V{.08f,1.52f,-.94f},.018f,.018f,13,0);cap(V{.08f,1.52f,-.94f},V{.4f,1.86f,-.94f},.018f,.018f,13,0);
  for(int s=-1;s<=1;s+=2)cap(V{s*.45f,0,-1.f},V{s*.45f,1.25f,-1.f},.025f,.025f,20,0);done();}
 if(sc==21){float j=fabsf(sinf(t*5.5f))*.14f;int s0=n;person({-.55f,0,.2f,12,false,false,false,false,dt_,false,true,1,3},t);
  for(int i=s0;i<n;i++){p[i].a.y+=j;p[i].b.y+=p[i].box?0:j;}g[ng-1].c.y+=j;s0=n;
  person({.55f,0,-.2f,2,true,false,false,false,kt,false,true,1,3},t+.3f);
  for(int i=s0;i<n;i++){p[i].a.y+=j;p[i].b.y+=p[i].box?0:j;}g[ng-1].c.y+=j;}
 if(sc==22){me.shirt=12;me.cp=false;me.talk=dt_;other(13,spk==5,.97f);}
 latar(sc);
}
V col[]={{.30f,.29f,.30f},{.72f,.46f,.32f},{.80f,.80f,.76f},{.09f,.14f,.24f},{.55f,.82f,.95f},{.05f,.16f,.10f},{.06f,.28f,.65f},{.9f,.9f,.9f},{.03f,.02f,.02f},{.35f,.08f,.07f},{.36f,.17f,.07f},{.6f,.08f,.08f},{.25f,.07f,.35f},{.08f,.35f,.16f},{.45f,.55f,.62f},{.75f,.22f,.38f},{.30f,.20f,.10f},
 {.78f,.62f,.40f},{.13f,.36f,.07f},{.05f,.27f,.06f},{.22f,.12f,.05f},{.55f,.18f,.07f},{.85f,.04f,.08f},{.95f,.68f,.04f},{.30f,.58f,.85f},{.42f,.07f,.04f},{.40f,.23f,.10f},{.12f,.40f,.40f},{.90f,.88f,.82f},{1.f,.82f,.38f},{.92f,.28f,.52f},{.36f,.34f,.31f}};
int main(int argc,char**argv){
 const int W=atoi(argv[1]),H=atoi(argv[2]);std::vector<unsigned char> img(W*H*3);
 int sc,spk;float k,t;
 int zm,pikir;
 while(scanf("%d %f %f %d %d %d",&sc,&k,&t,&spk,&zm,&pikir)==6){adaBicara=false;build(sc,t,k,spk);
  // sudut awal, sudut akhir, jarak, tinggi target, tinggi kamera
  float C[23][5]={{-.4f,.15f,2.8f,1.05f,1.45f},{.1f,-.1f,4.6f,.85f,1.5f},{-.1f,.1f,3.1f,1.0f,1.4f},{.2f,-.2f,3.2f,1.0f,1.4f},{-.25f,.25f,4.8f,.75f,1.8f},{.1f,-.1f,2.6f,1.2f,1.5f},{-.7f,.7f,4.1f,.90f,1.25f},
   {-.2f,.2f,3.7f,.95f,1.4f},{.25f,-.2f,3.7f,.95f,1.4f},{-.3f,.25f,6.0f,.95f,1.7f},{-.15f,.3f,2.3f,.95f,1.55f},{-.25f,.15f,3.7f,.95f,1.4f},{.2f,-.2f,3.7f,.95f,1.4f},{-.15f,.2f,3.5f,.9f,1.35f},{.3f,-.25f,4.6f,.75f,1.7f},{-.45f,.35f,3.9f,.95f,1.35f},{.25f,-.2f,3.4f,1.05f,1.45f},{-.2f,.2f,3.2f,.95f,1.6f},{.2f,-.15f,5.2f,1.2f,1.5f},{-.45f,.35f,4.0f,.9f,1.45f},{.15f,-.2f,3.9f,1.1f,1.45f},{-.2f,.25f,3.8f,1.15f,1.4f},{-.25f,.15f,3.7f,.95f,1.4f}};
  float an=C[sc][0]+(C[sc][1]-C[sc][0])*k,D=C[sc][2];
  bool tegak=H>W; float unit=tegak?W*1.0f:H*1.0f;
  float Z[23]={1,1.45f,1.08f,1.28f,1.78f,1,1,1,1,1.15f,1,1,1,1,1.78f,1,1,1.08f,1.15f,1.05f,1.05f,1,1};if(tegak)D*=Z[sc];V ta={0,C[sc][3],0},ro={sinf(an)*D,C[sc][4],cosf(an)*D};
  // di jeda antar kalimat, kamera tetap di pembicara terakhir
  static V akhir;static int scAkhir=-1;
  if(zm==1&&adaBicara){akhir=fokusBicara;scAkhir=sc;}
  if(zm){V h=(zm==1)?(adaBicara?fokusBicara:(scAkhir==sc?akhir:fokusAku)):fokusAku;
   D=(tegak?2.0f:1.7f)*(1-.08f*k);ta={h.x,h.y-.14f,h.z};ro={h.x+sinf(an*.6f)*D,h.y+.06f,h.z+cosf(an*.6f)*D};}
  if(pikir){ta.y+=.28f;ro.y+=.28f;}
  V fw=nz(ta-ro),rt=nz(V{-fw.z,0,fw.x}),up={rt.y*fw.z-rt.z*fw.y,rt.z*fw.x-rt.x*fw.z,rt.x*fw.y-rt.y*fw.x};
  V L=nz(V{.55f,.65f,.55f});
  
  #pragma omp parallel for schedule(dynamic,4)
  for(int y=0;y<H;y++)for(int x=0;x<W;x++){
   float u=(x-W/2.f)/unit,v=(H/2.f-y)/unit;V rd=nz(fw*1.65f+rt*u+up*v);
   float s=0;int m=0,hit=0;
   for(int i=0;i<150&&s<30;i++){float d=mapf(ro+rd*s,&m);if(d<.0015f){hit=1;break;}s+=d*.9f;}
   float g=max(0.f,1-fabsf(rd.y)*2);V sky={.22f+.55f*g,.46f+.38f*g,.85f+.1f*g};
   if(sc==14)sky={.03f,.04f,.10f}; else if(sc<4||sc==5)sky={.10f+.5f*g,.10f+.2f*g,.28f+.05f*g};V c=sky;
   if(hit&&0){}
   if(hit){V q=ro+rd*s;const float e=.001f;
    V nr=nz(V{mapf(q+V{e,0,0},0)-mapf(q-V{e,0,0},0),mapf(q+V{0,e,0},0)-mapf(q-V{0,e,0},0),mapf(q+V{0,0,e},0)-mapf(q-V{0,0,e},0)});
    float sh=1,z=.02f;for(int i=0;i<40&&z<2.5f;i++){float d=mapf(q+nr*.003f+L*z,0);sh=min(sh,9*d/z);if(sh<.02f)break;z+=max(d,.012f);}
    sh=max(sh,0.f);
    float ao=min(1.f,.35f+.65f*mapf(q+nr*.06f,0)/.06f);
    float df=max(0.f,dt(nr,L))*sh,am=(.5f+.5f*nr.y)*.45f*ao;
    float rim=powf(1-max(0.f,-dt(nr,rd)),3)*.3f;
    V a=col[m];
    if(m==0){
     if(lantai==1){bool garis=fmodf(q.x+20,.45f)<.015f||fmodf(q.z+20,.9f)<.015f;a=col[26]*(garis?.6f:((((int)floorf((q.x+20)/.45f))&1)?1.1f:.95f));}
     else if(lantai==2){bool petak=(((int)floorf((q.x+20)/.6f)+(int)floorf((q.z+20+((sc==6||sc==15||sc==19)?t*.9f:0))/.6f))&1);a=col[31]*(petak?1.08f:.9f);}
     else{a=col[18]*(.9f+.16f*sinf(q.x*7)*sinf(q.z*9)+.06f*sinf(q.x*31+q.z*17));if(fabsf(q.x)<.75f&&q.z<1.5f&&q.z>-3.2f)a=col[31];}}
    c={a.x*(df*1.25f+am*.8f)+rim*.6f,a.y*(df*1.05f+am*.85f)+rim*.4f,a.z*(df*.85f+am*1.15f)+rim*.3f};
    if(m==4){float sp=powf(max(0.f,dt(nz(L-rd),nr)),40);c=c*.75f+sky*.35f+V{sp,sp,sp};}
    if(m==29)c=a*1.15f;
    if(sc==14&&m!=29)c={c.x*.45f,c.y*.5f,c.z*.75f};
    if(m==0){float fog=1-expf(-max(0.f,s-12)*.12f);c=c*(1-fog)+sky*fog;}}
   unsigned char*px=&img[(y*W+x)*3];px[0]=255*powf(min(c.x,1.f),1/1.9f);px[1]=255*powf(min(c.y,1.f),1/1.9f);px[2]=255*powf(min(c.z,1.f),1/1.9f);}
  fwrite(img.data(),1,img.size(),stdout);fflush(stdout);}
}
