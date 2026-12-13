// SPDX-License-Identifier: Apache-2.0
#include "Scene.h"
namespace world {
constexpr float L=config::TrackLength;
static_assert(L>600,"Allow space for traffic");
static float bend(float z) {
    return .66f*sinf(z*37.699112f/L)+.34f*cosf(z*62.83185f/L);
}
static float hill(float z) {
    return 7*sinf(z*31.415926f/L)+3*cosf(z*56.548668f/L);
}
bool Scene::begin(int w,int h) {
    if(!init(w,h)) return false;
    reset(); draw();
    return true;
}
void Scene::reset() {
    speed_=22; distance_=lane_=0; steer_=flash_=0;
    carry_=ms_=0; bot_=release_=false;
    for(int i=0;i<12;i++)
        rivals_[i]={float(i<3?22+i*34:110+(i-3)*(L-110)/9),float(i%3-1)*.59f,float(27+i%5*4)};
}
int Scene::lap() const { return limit(1+int(distance_/L),1,3); }
void Scene::steer(int direction) {
    bot_=false;
    if(finished()) {
        if(!direction) release_=true;
        else if(release_) reset();
    } else steer_=limit(direction,-1,1);
}
void Scene::step() {
    if(finished()) return;
    ms_+=10;
    float turn=bend(distance_);
    float input=float(steer_);
    if(bot_) {
        float aim=.44f*sinf(distance_*.019f);
        for(auto b:rivals_) {
            float gap=b.distance-distance_;
            if(gap>0 && gap<68 && fabsf(aim-b.lane)<.39f)
                aim=b.lane>0?-.44f:.45f;
        }
        input=bound(3*(aim-lane_)+turn*.6f,-1,1);
    }
    lane_=bound(lane_+.018f*input-.00015f*speed_*turn,-1.43f,1.43f);
    speed_=bound(speed_+(fabsf(lane_)>1?-.7f:.24f),15,72);
    distance_+=speed_*.01f;
    if(flash_) --flash_;
    for(auto& b:rivals_) {
        b.distance+=b.speed*.01f;
        if(b.distance<distance_-15) b.distance+=L;
        float z=b.distance-distance_;
        if(!flash_ && fabsf(z)<4 && fabsf(lane_-b.lane)<.33f) {
            speed_=18; flash_=80;
            lane_=bound(lane_+(lane_>b.lane?.31f:-.31f),-1.43f,1.43f);
        }
    }
}
void Scene::update(uint32_t dt) {
    carry_+=dt>1000?1000:dt;
    while(carry_>=10) { carry_-=10; step(); }
    draw();
}
void Scene::car(int x,int y,int r,Color paint) {
    // Mirrored rear elevation. Keep the wide tyres, louvres and twin lamps
    // legible even when the sprite is scaled down for an approaching car.
    static const char* half[]={
        "hhhhhhhhhhhhhh",
        "rrrrrrrrrrrrrrrh",
        "gggggggggggwwgrrh",
        "bbbbbbbbbbbbbbgrrh",
        "gggggggggggggwggrrh",
        "bbbbbbbbbbbbbbbbsrrh..hh",
        "ggggggggggggggggssrrh.dk",
        "sssssssssssssssrrrrrrhk",
        "hhhhhrrrrrrrrrrrrhhhhh",
        "rrrrrrrrrrrrrrrrrrrrrr",
        "dddddddddddddddddddddd",
        "kkkkkkkkkkktttkktttkkd",
        "ssssssssssktytkktytkkd",
        "kkkkkkkkkkktttkktttkkd",
        "dddddddddddddddddddddd",
        "rrrrrrrrrrrrrrrrrrrrrr",
        "pppppddddddddddddddddd",
        "pkkkpddddddddddddddddk",
        "pppppkkkkkkkkkkkkkkkkk",
        "kkkkkkkwwkwwkkkkkbkkbk",
        ".....kkbbkbbkk..kkkkkk",
        "................kkkkkk"
    };
    Color dark=rgb(15,9,29);
    oval(x,y,r+3,r/6,dark);
    if(r<6) {
        box(x-r,y-r,2*r+1,r,paint);
        box(x-r+1,y-r-1,2*r-1,2,dark);
        dot(x-r,y-1,65535); dot(x+r,y-1,65535);
        return;
    }
    const Color colors[]={paint,mix(paint,65535,141),mix(paint,dark,123),
        rgb(39,23,54),dark,rgb(97,105,159),rgb(38,34,72),
        rgb(255,45,29),rgb(255,217,93),rgb(255,231,173),rgb(155,164,188)};
    const char* keys="rhdskgbtypw";
    int height=r+1;
    for(int j=0;j<height;j++) {
        const char* row=half[j*22/height];
        int length=int(strlen(row));
        for(int i=0;i<=(r*23)/21;i++) {
            int u=i*21/r;
            if(u>=length || row[u]=='.') continue;
            Color c=colors[strchr(keys,row[u])-keys];
            dot(x-i,y-height+1+j,c);
            dot(x+i,y-height+1+j,c);
        }
    }
}
void Scene::palm(int x,int y,int h) {
    for(int j=0;j<h;j++) {
        int a=x+j*j/(h*6);
        box(a,y-j,1+h/18,1,j%5?rgb(56,24,66):rgb(89,39,81));
    }
    x+=h/6;
    for(int i=-3;i<=3;i++) {
        int dx=i*h/6;
        for(int j=0;j<=12;j++) {
            int v=y-h-j*h/34+j*j*h*(abs(i)+1)/1200;
            box(x+dx*j/12,v,1+h/14,1+h/13,rgb(20,37+i*4,63));
        }
    }
}
void Scene::draw() {
    Color sunset=rgb(255,136,99);
    for(int y=0;y<77;y++) box(0,y,W,1,mix(rgb(67,35,147),sunset,5*y));
    int sx=160-int(bend(distance_)*35);
    for(int j=-19;j<=19;j++) if(j<2 || j%4) {
        int r=int(sqrtf(float(361-j*j)));
        box(sx-r,31+j,2*r+1,1,rgb(255,213-3*j,119));
    }
    for(int x=0;x<W;x++) {
        float u=x+50*bend(distance_);
        int y=43+int(6*sinf(u*.067f)+3*sinf(u*.18f));
        box(x,y,1,85-y,rgb(138,58,136));
        y=49+int(5*sinf(u*.109f)+2*sinf(u*.31f));
        box(x,y,1,85-y,rgb(65,40,107));
    }
    // Project successive strips and retain the nearest visible crest.
    int previousX=120,previousR=108,previousY=140;
    int clip=H,centres[182],tops[182],widths[182];
    float base=hill(distance_),curve=0,slope=0;
    for(int z=0;z<=180;z++) {
        float scale=1080.f/(z+10);
        slope+=bend(distance_+z)*.0023f;
        curve+=slope;
        int centre=120+int((curve-lane_)*scale);
        int y=54+int((.80f+(base-hill(distance_+z))*.054f)*scale);
        int halfWidth=int(scale);
        centres[z]=centre; widths[z]=halfWidth; tops[z]=y<=clip?y:-1;
        bool stripe=(int(distance_+z)/10)%2;
        for(int j=clip-1;j>=y && j>=0;j--) {
            int height=previousY>y?previousY-y:1;
            int x=centre+(previousX-centre)*(j-y)/height;
            int r=halfWidth+(previousR-halfWidth)*(j-y)/height;
            box(0,j,W,1,stripe?rgb(81,34,104):rgb(96,40,113));
            box(x-r-r/7,j,2*(r+r/7)+1,1,stripe?rgb(255,62,107):rgb(255,208,156));
            box(x-r,j,2*r+1,1,stripe?rgb(50,45,77):rgb(55,49,82));
            for(int s:{-1,1}) {
                box(x+s*(r-r/15),j,1+r/45,1,rgb(250,173,149));
                if(stripe) box(x+s*r/3,j,1+r/45,1,rgb(255,229,182));
            }
            if(fmodf(distance_+z,L)<3)
                for(int k=-10;k<10;k++)
                    box(x+k*r/10,j,r/10+1,1,(k+j/3)%2?65535:0);
        }
        previousX=centre; previousR=halfWidth; previousY=y;
        if(y<clip) clip=y;
    }
    for(int z=180;z>=0;z--) {
        int y=tops[z],x=centres[z],r=widths[z];
        if(y<0) continue;
        if(int(z+distance_)%26==0)
            for(int s:{-1,1}) palm(x+s*r*14/10,y,3+r*2/3);
        for(int i=0;i<12;i++) {
            auto b=rivals_[i];
            if(int(b.distance-distance_)!=z) continue;
            const Color cars[]={rgb(255,182,32),rgb(47,203,231),rgb(202,132,255)};
            car(x+int(r*b.lane),y,r/5+1,cars[i%3]);
        }
    }
    car(120,124,21,flash_ && flash_%14<7?65535:rgb(255,39,69));
    box(3,3,61,11,rgb(27,16,57)); box(175,3,62,11,rgb(27,16,57));
    char s[32];
    snprintf(s,sizeof(s),"LAP %d-3",lap()); text(8,6,s,65535);
    snprintf(s,sizeof(s),"%03d KMH",int(speed_*3.6f)); text(181,6,s,rgb(255,220,110));
    box(218,6,14,5,rgb(56,43,86)); box(218,6,int(speed_/5),5,rgb(66,237,228));
    snprintf(s,sizeof(s),"%02u:%02u",unsigned(ms_/60000),unsigned(ms_/1000%60));
    text(95,5,s,65535,2);
    if(finished()) {
        box(67,47,106,32,rgb(25,15,53));
        text(97,53,"FINISH",65535,2); text(78,69,"A OR B TO RACE AGAIN",rgb(255,196,86));
    }
}
}
