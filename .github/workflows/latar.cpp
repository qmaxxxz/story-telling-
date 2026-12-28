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
bool latarBaru(int sc){
 if(sc==27){lantai=3;for(int s=-1;s<=1;s+=2){begin(V{s*2.5f,1.6f,-2.2f},4.2f);box(V{s*2.55f,1.6f,-2.2f},V{.2f,1.6f,3.f},.02f,s<0?27:26);box(V{s*2.35f,3.25f,-2.2f},V{.45f,.08f,3.1f},.03f,25);
    for(int i=0;i<3;i++)box(V{s*2.33f,1.5f,-.6f-i*1.6f},V{.03f,.38f,.35f},.01f,24);done();}
   begin(V{0,1.4f,-5.6f},3.6f);box(V{0,1.3f,-5.6f},V{2.4f,1.3f,.2f},.02f,31);box(V{.6f,.85f,-5.37f},V{.4f,.85f,.02f},.01f,10);done();
   pot(-1.95f,-1.3f,23,.9f);pot(1.95f,-2.4f,22,.9f);return true;}
 if(sc==28){lantai=1;begin(V{0,2.5f,-2.3f},8.f);box(V{0,3.f,-2.3f},V{6.f,3.f,.1f},.01f,15);box(V{0,.5f,-2.17f},V{6.f,.5f,.03f},.01f,28);done();
   jendela(-1.3f,1.95f,-2.15f);
   begin(V{.9f,2.0f,-2.05f},1.3f);for(int j=0;j<3;j++){box(V{.9f,1.55f+j*.4f,-2.08f},V{.8f,.02f,.14f},.008f,10);for(int i=0;i<4;i++){float x=.3f+i*.4f;int m[]={11,13,23,6,12};cap(V{x,1.66f+j*.4f,-2.08f},V{x+.2f,1.66f+j*.4f,-2.08f},.09f,.09f,m[(i+j)%5],0);}}done();
   begin(V{-.55f,.9f,1.0f},.9f);box(V{-.55f,.72f,.98f},V{.48f,.025f,.22f},.01f,10);for(int s=-1;s<=1;s+=2)cap(V{-.55f+s*.42f,.72f,.98f},V{-.55f+s*.42f,0,.98f},.025f,.025f,8,0);
   box(V{-.55f,.77f,1.02f},V{.24f,.03f,.09f},.015f,8);box(V{-.73f,.90f,1.02f},V{.045f,.12f,.06f},.02f,8);box(V{-.57f,1.0f,1.02f},V{.20f,.04f,.05f},.025f,8);cap(V{-.40f,.98f,1.02f},V{-.40f,.83f,1.02f},.022f,.008f,14,0);box(V{-.35f,.755f,1.1f},V{.2f,.008f,.14f},.004f,30);done();
   pot(1.7f,-1.6f,30,1.2f);return true;}
 if(sc==29){lantai=4;begin(V{0,2.5f,-2.6f},8.f);box(V{0,3.f,-2.6f},V{6.f,3.f,.1f},.01f,28);box(V{0,.55f,-2.47f},V{6.f,.55f,.03f},.01f,13);done();
   begin(V{0,2.35f,-2.45f},1.2f);box(V{0,2.5f,-2.46f},V{.55f,.17f,.02f},.005f,11);box(V{0,2.16f,-2.46f},V{.55f,.17f,.02f},.005f,7);box(V{0,1.72f,-2.45f},V{.8f,.13f,.02f},.01f,10);
   for(int i=0;i<6;i++)box(V{-.55f+i*.22f,1.72f,-2.42f},V{.075f,.05f,.006f},.003f,23);done();
   for(int s=-1;s<=1;s+=2){begin(V{s*2.1f,1.6f,-2.35f},1.2f);box(V{s*2.1f,1.9f,-2.45f},V{.45f,.6f,.04f},.01f,24);box(V{s*2.1f,1.9f,-2.40f},V{.02f,.6f,.01f},.004f,10);done();pot(s*1.9f,-1.8f,s<0?22:23,1.2f);}return true;}
 if(sc==30){lantai=5;for(int s=-1;s<=1;s+=2){begin(V{s*1.35f,.6f,-3.f},5.5f);for(int i=0;i<8;i++)cap(V{s*1.35f,0,1.f-i*1.1f},V{s*1.35f,.85f,1.f-i*1.1f},.05f,.045f,26,0);
    cap(V{s*1.35f,.85f,1.3f},V{s*1.35f,.85f,-7.f},.045f,.045f,10,0);cap(V{s*1.35f,.48f,1.3f},V{s*1.35f,.48f,-7.f},.03f,.03f,10,0);done();}
   begin(V{-1.5f,2.f,-16.f},6.f);bola(-3.5f,-2.2f,-16.f,4.6f,19);done();begin(V{3.f,1.5f,-17.f},6.f);bola(3.6f,-2.6f,-17.f,4.8f,13);done();
   begin(V{.9f,3.3f,-14.f},1.f);bola(.9f,3.3f,-14.f,.75f,29);done();pohon(-3.3f,-5.f,1.2f);pohon(3.4f,-6.f,1.3f);return true;}
 if(sc==31){lantai=6;begin(V{0,2.5f,-4.f},9.f);box(V{0,3.f,-4.f},V{7.f,3.f,.15f},.02f,14);box(V{0,3.6f,-3.8f},V{7.f,.12f,.05f},.02f,23);done();
   for(int s=-1;s<=1;s+=2){begin(V{s*1.9f,.8f,-2.3f},1.8f);for(int j=0;j<4;j++)for(int i=0;i<3-j/2;i++)box(V{s*(1.45f+i*.55f+(j%2)*.12f),.2f+j*.38f,-2.3f},V{.25f,.17f,.3f},.03f,4);done();
    begin(V{s*1.2f,2.6f,-3.6f},3.f);cap(V{s*.55f,0,-3.7f},V{s*.55f,3.f,-3.7f},.11f,.11f,28,0);cap(V{s*.55f,3.f,-3.7f},V{s*3.5f,3.f,-3.7f},.11f,.11f,28,0);cap(V{s*.55f,1.5f,-3.7f},V{s*.55f,1.56f,-3.7f},.17f,.17f,11,0);done();}
   for(int i=-1;i<=1;i++){begin(V{i*1.3f,3.2f,-1.8f},.8f);cap(V{i*1.3f,3.9f,-1.8f},V{i*1.3f,3.25f,-1.8f},.012f,.012f,8,0);disc(V{i*1.3f,3.22f,-1.8f},.22f,.05f,8);bola(i*1.3f,3.12f,-1.8f,.09f,29);done();}return true;}
 return false;}
void latar(int sc){
 if(latarBaru(sc))return;
 if(sc<=3){lantai=1;dalamRumah(true);}
 else if(sc==7||sc==10||sc==13||sc==14){lantai=1;dalamRumah(false);}
 else if(sc==6||sc==11||sc==12||sc==15){lantai=2;pasar();}
 else if(sc==17||sc==20||sc==24||sc==25){lantai=1;dalamRumah(false);}
 else if(sc==19||sc==22){lantai=2;pasar();}
 else if(sc==18){lantai=2;pohon(3.0f,-2.4f,1.2f);pohon(-3.9f,-2.6f,1.3f);pot(1.9f,-.8f,23,.9f);}
 else if(sc==9){lantai=0;pohon(-3.1f,-1.6f,1.2f);pohon(3.2f,-2.0f,1.35f);pagar(-3.2f);pot(-2.0f,-.6f,22,1.0f);pot(2.0f,-.5f,23,1.0f);}
 else{lantai=0;halaman();}
}
