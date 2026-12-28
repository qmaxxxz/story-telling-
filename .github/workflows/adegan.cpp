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
 bool ht=spk==9,ot=spk==10;
 if(sc==27){float m=k>.55f?0:.0f;bool lari=dt_==false&&spk==0;person({-.85f,-.1f+m,.45f,8,false,false,false,false,gt,false,false,1.04f,7},t);
  person({.2f,lari?-.2f-.5f*k:-.2f,-.1f,12,false,false,false,false,dt_,true,false,1,0},t);person({1.05f,.05f,-.4f,2,true,false,false,false,kt,false,false,1,0},t);
  begin(V{-.6f,.7f,-1.5f},1.3f);box(V{-.6f,.55f,-1.5f},V{.6f,.22f,.25f},.03f,10);for(int i=0;i<3;i++)box(V{-.95f+i*.35f,.9f,-1.5f},V{.14f,.12f,.18f},.03f,4);for(int s=-1;s<=1;s+=2)bola(-.6f+s*.45f,.2f,-1.22f,.18f,8);done();}
 if(sc==28){person({-.55f,.55f,.2f,27,false,true,false,false,st,false,false,.98f,st?0:8},t);person({.6f,0,-.45f,12,false,false,false,false,dt_,true,false,1,0},t);}
 if(sc==29){person({-.95f,0,.25f,8,false,true,false,false,gt,false,false,1.02f,0},t);person({0,-.05f,0,16,false,true,false,false,ht,false,false,1.03f,0},t);person({.95f,0,-.25f,12,false,true,false,false,dt_,true,false,1,0},t);
  person({1.75f,.15f,-.6f,2,true,false,false,false,kt,false,false,1,kt?9:0},t);table(0,1.5f);begin(V{0,.8f,.55f},1.3f);for(int i=-1;i<=1;i++)box(V{i*.55f,.783f,.55f},V{.14f,.006f,.11f},.002f,28);done();}
 if(sc==30){person({-.42f,0,0,12,false,false,true,false,dt_,false,false,1,0},t);person({.42f,0,0,2,true,false,true,false,kt,false,false,1,0},t+.6f);}
 if(sc==31){person({-.6f,0,.4f,8,false,false,false,false,ot,false,false,1.07f,10},t);person({.65f,0,-.45f,2,true,false,false,false,kt,true,false,1,0},t);}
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
  float C[32][5]={{-.4f,.15f,2.8f,1.05f,1.45f},{.1f,-.1f,4.6f,.85f,1.5f},{-.1f,.1f,3.1f,1.0f,1.4f},{.2f,-.2f,3.2f,1.0f,1.4f},{-.25f,.25f,4.8f,.75f,1.8f},{.1f,-.1f,2.6f,1.2f,1.5f},{-.7f,.7f,4.1f,.90f,1.25f},
   {-.2f,.2f,3.7f,.95f,1.4f},{.25f,-.2f,3.7f,.95f,1.4f},{-.3f,.25f,6.0f,.95f,1.7f},{-.15f,.3f,2.3f,.95f,1.55f},{-.25f,.15f,3.7f,.95f,1.4f},{.2f,-.2f,3.7f,.95f,1.4f},{-.15f,.2f,3.5f,.9f,1.35f},{.3f,-.25f,4.6f,.75f,1.7f},{-.45f,.35f,3.9f,.95f,1.35f},{.25f,-.2f,3.4f,1.05f,1.45f},{-.2f,.2f,3.2f,.95f,1.6f},{.2f,-.15f,5.2f,1.2f,1.5f},{-.45f,.35f,4.0f,.9f,1.45f},{.15f,-.2f,3.9f,1.1f,1.45f},{-.2f,.25f,3.8f,1.15f,1.4f},{-.25f,.15f,3.7f,.95f,1.4f},{-.25f,.15f,4.2f,.95f,1.4f},{-.2f,.2f,3.7f,.95f,1.4f},{-.15f,.15f,3.6f,1.0f,1.6f},{-.2f,.2f,3.6f,.95f,1.4f},{-.12f,.1f,4.3f,.95f,1.45f},{-.2f,.12f,3.6f,.95f,1.5f},{-.1f,.14f,4.4f,.95f,1.65f},{-.12f,.12f,3.7f,.95f,1.5f},{-.15f,.2f,3.6f,.95f,1.4f}};
  float an=C[sc][0]+(C[sc][1]-C[sc][0])*k,D=C[sc][2];
  bool tegak=H>W; float unit=tegak?W*1.0f:H*1.0f;
  float Z[32]={1,1.45f,1.08f,1.28f,1.78f,1,1,1,1,1.15f,1,1,1,1,1.78f,1,1,1.08f,1.15f,1.05f,1.05f,1,1,1.1f,1,1.15f,1,1.1f,1,1.3f,1,1};if(tegak)D*=Z[sc];V ta={0,C[sc][3],0},ro={sinf(an)*D,C[sc][4],cosf(an)*D};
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
   if(sc==14)sky={.03f,.04f,.10f}; else if(sc<4||sc==5)sky={.10f+.5f*g,.10f+.2f*g,.28f+.05f*g};if(sc==27)sky={.22f+.1f*g,.27f+.1f*g,.34f+.12f*g};if(sc==30)sky={.35f+.62f*g,.22f+.28f*g,.42f-.22f*g};V c=sky;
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
     else if(lantai==3){bool g2=fmodf(q.x+20,.5f)<.02f||fmodf(q.z+20,.5f)<.02f;a=col[31]*(g2?.35f:.55f+.25f*powf(max(0.f,sinf(q.x*2.3f)*sinf(q.z*1.7f)),2));}
     else if(lantai==4){bool p2=(((int)floorf((q.x+20)/.5f)+(int)floorf((q.z+20)/.5f))&1);a=col[28]*(p2?.8f:.55f);}
     else if(lantai==5){if(fabsf(q.x)<1.4f){float z=q.z+20+t*.75f;a=col[10]*(fmodf(z,.3f)<.025f?.5f:1.f+.15f*(((int)(z/.3f))&1));}else{a=col[18]*(fmodf(q.x+20,.35f)<.12f?1.6f:.9f);a.x*=1.2f;}}
     else if(lantai==6){a=col[14]*(fmodf(q.x+20,1.f)<.03f||fmodf(q.z+20,1.f)<.03f?.4f:.65f);}
     else{a=col[18]*(.9f+.16f*sinf(q.x*7)*sinf(q.z*9)+.06f*sinf(q.x*31+q.z*17));if(fabsf(q.x)<.75f&&q.z<1.5f&&q.z>-3.2f)a=col[31];}}
    c={a.x*(df*1.25f+am*.8f)+rim*.6f,a.y*(df*1.05f+am*.85f)+rim*.4f,a.z*(df*.85f+am*1.15f)+rim*.3f};
    if(m==4){float sp=powf(max(0.f,dt(nz(L-rd),nr)),40);c=c*.75f+sky*.35f+V{sp,sp,sp};}
    if(m==29)c=a*1.15f;
    if(sc==14&&m!=29)c={c.x*.45f,c.y*.5f,c.z*.75f};
    if(m==0){float fog=1-expf(-max(0.f,s-12)*.12f);c=c*(1-fog)+sky*fog;}}
   unsigned char*px=&img[(y*W+x)*3];px[0]=255*powf(min(c.x,1.f),1/1.9f);px[1]=255*powf(min(c.y,1.f),1/1.9f);px[2]=255*powf(min(c.z,1.f),1/1.9f);}
  fwrite(img.data(),1,img.size(),stdout);fflush(stdout);}
}
