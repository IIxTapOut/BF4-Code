// BF4 External 0.9.9 - Kettensuche
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <psapi.h>
#include <tlhelp32.h>
#include <winhttp.h>
#include <bcrypt.h>
#include <cstdint>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
#include <cctype>
#include <vector>
#include <string>
#include <map>
#include <algorithm>

#pragma comment(lib,"user32.lib")
#pragma comment(lib,"gdi32.lib")
#pragma comment(lib,"psapi.lib")
#pragma comment(lib,"winhttp.lib")
#pragma comment(lib,"bcrypt.lib")
#pragma comment(lib,"advapi32.lib")

#ifndef WDA_EXCLUDEFROMCAPTURE
#define WDA_EXCLUDEFROMCAPTURE 0x00000011
#endif

using uptr=uintptr_t;
struct V3{float x,y,z;};
struct M4{float m[4][4];};
constexpr float PI=3.14159265f;
inline float Len(const V3&v){return sqrtf(v.x*v.x+v.y*v.y+v.z*v.z);}
inline float Dst(const V3&a,const V3&b){return Len({a.x-b.x,a.y-b.y,a.z-b.z});}
inline float maxf(float a,float b){return a>b?a:b;}
inline float minf(float a,float b){return a<b?a:b;}
inline float Wrap(float a){while(a>PI)a-=2*PI;while(a<-PI)a+=2*PI;return a;}
inline float Rnd(){return (rand()%1000)/1000.f;}

struct Ball{float spd=600.f,grv=9.81f;bool ok=false;};
int Classify(const Ball&b);
COLORREF ClassColor(int cls);

// Version fuer die Buildmarke (Stufe C9)
static const char kVer[]="0.9.9";

float HsR();
bool RayVis(V3 from,V3 to,float tol);
bool GroundSnap(V3&p,float maxDrop);

struct Offs{
uptr CGC=0x68,GR=0x90,PM_Local=0x08,PM_Players=0x8C0,CP_SP=0x58,CP_Ctl=0x580;
uptr CP_Vis=0x1B0,CP_Spawn=0x1B4,CP_Kills=0x1A0;
uptr SP_Soldier=0xBC8,SP_Team=0x13CC,SE_Tf=0x30,SE_Vel=0x250,SE_Ang=0x0A0;
uptr SE_HP=0x140,SE_Bones=0x2B0,SE_Wep=0x578,SW_Wep=0x38,SW_Muzzle=0x510,WE_Proj=0x40;
uptr HC_HP=0x20,HC_Max=0x24,GR_VP=0xD30,PD_Spd=0x120,PD_Grv=0x124;
uptr CE_Tf=0x30,CE_HP=0x140,CE_Ang=0x0A0;
uptr WE_DmgMin=0x2D0,WE_DmgMax=0x2D4,WE_Zoom=0x330;
// B1: Rueckstoss und Streuung jetzt in der Offset-Tabelle, damit der Prueflauf sie sieht
uptr WE_Rec1=0x2B0,WE_Rec2=0x2B4,WE_Spr1=0x2C0,WE_Spr2=0x2C4,WE_Spr3=0x2C8;
// Kandidaten ab Block 8, alle ungeprueft
uptr CP_Name=0x1D0,WE_Ammo=0x2E0,WE_AmmoMax=0x2E4;
uptr SE_Mat=0x4A0,MAT_Base=0x28,CE_Type=0x1C0;
};
Offs O;

// ---------------- Log ----------------
enum{L_INFO,L_WARN,L_ERR};
char gToast[160]="";DWORD gToastAt=0;int gLogLevel=1;
void Log(int l,const char*fmt,...){
    if(l==L_INFO&&gLogLevel<2)return;
    if(l==L_WARN&&gLogLevel<1)return;
    WIN32_FILE_ATTRIBUTE_DATA d;
    if(GetFileAttributesExA("bf_log.txt",GetFileExInfoStandard,&d)&&d.nFileSizeLow>262144)
        MoveFileExA("bf_log.txt","bf_log.old",MOVEFILE_REPLACE_EXISTING);
    FILE*f=nullptr;if(fopen_s(&f,"bf_log.txt","a"))return;
    SYSTEMTIME t;GetLocalTime(&t);
    fprintf(f,"[%02d:%02d:%02d] %s ",t.wHour,t.wMinute,t.wSecond,l==L_ERR?"ERR":l==L_WARN?"WARN":"INFO");
    va_list a;va_start(a,fmt);vfprintf(f,fmt,a);va_end(a);fputc('\n',f);fclose(f);
    if(l!=L_INFO){snprintf(gToast,sizeof gToast,"%s",fmt);gToastAt=GetTickCount();}
}
void Toast(const char*fmt,...){
    va_list a;va_start(a,fmt);vsnprintf(gToast,sizeof gToast,fmt,a);va_end(a);gToastAt=GetTickCount();
}

// ---------------- Config ----------------
struct Cfg{
    bool esp=true,radar=true,self=true,team=true,aim=true,vis=false,spawnF=false,skipVeh=false;
    bool worldEsp=false,spot=false,hitSnd=false,specAuto=true,warmup=true,streamproof=false;
    bool writeAuto=true,recOn=true,sprOn=true,muzzle=true;
    bool vehAim=false,vehInf=true;
    bool dmgOn=false,qs=false,rec=false;
    bool espName=false,espSkel=false,espIcon=false,espHpNum=false,espScale=false,espTeam=false,arrows=false;
    bool radarHeight=false,radarRings=false,radarAir=false;
    bool trig=false,ammoGuard=true,recComp=false,fitts=false,fatigue=false,visTol=false;
    bool cham=false,vehEsp=false,vehRocket=false,vehBoat=false,vehAir=false;
    bool specSuspend=false,fly=false,kpm=false,report=true,losStrict=true;
    bool autoProf=false,trend=true,dmgSafe=true;
    bool threat=false,gadget=false,ghost=false;
    bool autoUpd=true;
    int aimMode=2,writeMode=1,ctx=0,fireMode=0,boxStyle=0,boneSel=0,frameHz=0;
    float fov=110.f,smooth=8.f,maxDist=400.f,jitter=1.5f,blendIdle=0.9f,blendMove=0.5f;
    float rayTol=1.2f,radarRange=80.f,radarZoom=1.f,dmg=1.5f,recFix=0.25f,sprFix=0.55f;
    float vehFov=25.f,vehRate=90.f,vehSpd=350.f,vehAirRate=220.f,rakSpd=180.f;
    float overshoot=0.35f,recAmt=1.f,fatigueMin=45.f,flySpd=1200.f;
    float clsRec[3]={0.25f,0.25f,0.25f},clsSpr[3]={0.55f,0.55f,0.55f};
    int react=120,headPct=40,kills=0,hs=0,trigDelay=60,trigPx=8,shots=0;
    int aimKey=VK_XBUTTON1,panicKey=VK_CAPITAL,menuKey=VK_INSERT,edc=0,prof=0,logLvl=1;
    int tpKey=VK_F6,flyKey=VK_F5;
    int ovX=0,ovY=0,ovFont=13,cls=1;
};
Cfg cfg;
DWORD gSession=0,gStarted=0;
bool Warmup(){return cfg.warmup&&gSession&&GetTickCount()-gSession<600000;}
float Fatigue(){
    if(!cfg.fatigue||!gSession)return 0.f;
    float m=(GetTickCount()-gSession)/60000.f;
    return minf(1.f,m/maxf(cfg.fatigueMin,1.f));
}
void Clamp(){
    cfg.smooth=std::clamp(cfg.smooth,1.f,20.f);cfg.fov=std::clamp(cfg.fov,20.f,600.f);
    cfg.maxDist=std::clamp(cfg.maxDist,20.f,1200.f);cfg.jitter=std::clamp(cfg.jitter,0.f,5.f);
    cfg.headPct=std::clamp(cfg.headPct,0,100);cfg.rayTol=std::clamp(cfg.rayTol,0.4f,2.5f);
    cfg.recFix=std::clamp(cfg.recFix,0.05f,0.60f);cfg.sprFix=std::clamp(cfg.sprFix,0.20f,0.90f);
    cfg.vehFov=std::clamp(cfg.vehFov,5.f,90.f);cfg.vehRate=std::clamp(cfg.vehRate,10.f,400.f);
    cfg.vehSpd=std::clamp(cfg.vehSpd,50.f,1500.f);cfg.vehAirRate=std::clamp(cfg.vehAirRate,10.f,400.f);
    cfg.rakSpd=std::clamp(cfg.rakSpd,50.f,1500.f);
    cfg.dmg=std::clamp(cfg.dmg,1.f,4.f);
    cfg.logLvl=std::clamp(cfg.logLvl,0,2);
    cfg.ovX=std::clamp(cfg.ovX,-600,600);cfg.ovY=std::clamp(cfg.ovY,-600,600);
    cfg.ovFont=std::clamp(cfg.ovFont,8,28);
    cfg.cls=std::clamp(cfg.cls,1,3);
    cfg.boxStyle=std::clamp(cfg.boxStyle,0,2);
    cfg.radarRange=std::clamp(cfg.radarRange,10.f,400.f);
    cfg.radarZoom=std::clamp(cfg.radarZoom,0.3f,3.f);
    cfg.boneSel=std::clamp(cfg.boneSel,0,3);
    cfg.frameHz=std::clamp(cfg.frameHz,0,360);
    cfg.overshoot=std::clamp(cfg.overshoot,0.f,1.f);
    cfg.recAmt=std::clamp(cfg.recAmt,0.f,2.f);
    cfg.fatigueMin=std::clamp(cfg.fatigueMin,5.f,240.f);
    cfg.trigDelay=std::clamp(cfg.trigDelay,0,400);
    cfg.trigPx=std::clamp(cfg.trigPx,1,60);
    cfg.flySpd=std::clamp(cfg.flySpd,50.f,5000.f);
    for(int i=0;i<3;++i){cfg.clsRec[i]=std::clamp(cfg.clsRec[i],0.05f,0.60f);cfg.clsSpr[i]=std::clamp(cfg.clsSpr[i],0.20f,0.90f);}
    if(!cfg.aimKey)cfg.aimKey=VK_XBUTTON1;
    if(!cfg.panicKey)cfg.panicKey=VK_CAPITAL;
    if(!cfg.menuKey)cfg.menuKey=VK_INSERT;
}
float RecFixS(){return cfg.recFix;}
float SprFixS(){return cfg.sprFix;}
const char*ProfFile(int i){static char b[16];sprintf_s(b,"bf_p%d.ini",i%3);return b;}
const char*ClsFile(int i){static char b[16];sprintf_s(b,"bf_cls%d.ini",i);return b;}
const char*EdcName(int v){return v==0?"SICHER":v==1?"AUSGEW":v==2?"MASSIV":"?";}
const char*LogName(int v){return v==0?"STILL":v==1?"NORMAL":v==2?"ALLES":"?";}
const char*BoxName(int v){return v==0?"ECKEN":v==1?"VOLL":v==2?"UMRISS":"?";}
const char*BoneName(int v){return v==0?"AUTO":v==1?"KOPF":v==2?"BRUST":"BECKEN";}
const char*ClsTag(int v){return v==1?"SMG":v==2?"AR":v==3?"SR":"--";}
static const int kAimKeys[]={VK_XBUTTON1,VK_XBUTTON2,VK_MENU,VK_SHIFT,VK_CONTROL,'E'};
static const int kPanicKeys[]={VK_CAPITAL,VK_F7,VK_F8,VK_F9,VK_F10};
static const int kMenuKeys[]={VK_INSERT,VK_DELETE,VK_HOME,VK_F1,VK_F2};
const char*KeyName(int v){
    static char buf[32];
    switch(v){
    case VK_XBUTTON1:return "MAUS4";case VK_XBUTTON2:return "MAUS5";
    case VK_MENU:return "ALT";case VK_SHIFT:return "SHIFT";case VK_CONTROL:return "STRG";
    case 'E':return "E";case VK_CAPITAL:return "FESTSTELL";case VK_SPACE:return "LEER";
    case VK_LBUTTON:return "MAUS1";case VK_RBUTTON:return "MAUS2";case VK_MBUTTON:return "MAUS3";
    case VK_F1:return "F1";case VK_F2:return "F2";case VK_F3:return "F3";case VK_F4:return "F4";
    case VK_F5:return "F5";case VK_F6:return "F6";case VK_F7:return "F7";
    case VK_F8:return "F8";case VK_F9:return "F9";case VK_F10:return "F10";
    case VK_F11:return "F11";case VK_F12:return "F12";
    case VK_INSERT:return "EINFG";case VK_DELETE:return "ENTF";case VK_HOME:return "POS1";
    case VK_END:return "ENDE";case VK_PRIOR:return "BILD AUF";case VK_NEXT:return "BILD AB";
    case VK_TAB:return "TAB";case VK_RETURN:return "ENTER";case VK_ESCAPE:return "ESC";
    default:break;
    }
    if(v>='0'&&v<='9'){sprintf_s(buf,"%c",(char)v);return buf;}
    if(v>='A'&&v<='Z'){sprintf_s(buf,"%c",(char)v);return buf;}
    UINT sc=MapVirtualKeyA((UINT)v,MAPVK_VK_TO_VSC);
    if(sc){LONG lp=(LONG)(sc<<16);if(GetKeyNameTextA(lp,buf,sizeof buf)&&buf[0])return buf;}
    sprintf_s(buf,"VK%02X",v);
    return buf;
}
void CycleKey(int*cur,const int*list,int n,int d){
    int i=0;for(int j=0;j<n;++j)if(list[j]==*cur){i=j;break;}
    i=(i+d+n*2)%n;*cur=list[i];
}
void ApplyPreset(){
    switch(cfg.edc){
    case 0:
        cfg.fov=90.f;cfg.smooth=10.f;cfg.headPct=32;cfg.jitter=2.2f;cfg.react=160;
        cfg.recOn=true;cfg.sprOn=true;cfg.writeAuto=true;cfg.dmgOn=false;cfg.qs=false;
        cfg.fireMode=0;cfg.blendIdle=0.75f;cfg.blendMove=0.42f;
        break;
    case 1:
        cfg.fov=110.f;cfg.smooth=8.f;cfg.headPct=40;cfg.jitter=1.5f;cfg.react=120;
        cfg.recOn=true;cfg.sprOn=true;cfg.writeAuto=true;cfg.dmgOn=false;
        cfg.fireMode=0;cfg.blendIdle=0.9f;cfg.blendMove=0.5f;
        break;
    default:
        cfg.fov=150.f;cfg.smooth=5.f;cfg.headPct=55;cfg.jitter=0.8f;cfg.react=70;
        cfg.recOn=true;cfg.sprOn=true;cfg.writeAuto=true;cfg.dmgOn=true;cfg.dmg=1.6f;
        cfg.fireMode=2;cfg.blendIdle=1.f;cfg.blendMove=0.75f;
        break;
    }
    Clamp();
}
void SaveCfgTo(const char*path){
    FILE*f=nullptr;if(fopen_s(&f,path,"w"))return;
    fprintf(f,"esp=%d\nradar=%d\nself=%d\nteam=%d\nvis=%d\nspawn=%d\nworld=%d\nspot=%d\nhit=%d\nspec=%d\nwarm=%d\nsp=%d\naim=%d\nmode=%d\nwm=%d\nctx=%d\nfm=%d\nfov=%.1f\nsm=%.1f\ndist=%.1f\njit=%.1f\nreact=%d\nhead=%d\nauto=%d\nrec=%.2f\nspr=%.2f\nron=%d\nson=%d\ndmg=%.2f\nmuz=%d\nedc=%d\nveh=%d\nvfov=%.1f\nvrate=%.1f\nvspd=%.1f\nvinf=%d\ndmgon=%d\nqs=%d\nprof=%d\nak=%d\npk=%d\nmk=%d\nlog=%d\novx=%d\novy=%d\novf=%d\ncls=%d\nrecr=%d\nnm=%d\nsk=%d\nic=%d\nhpn=%d\nscl=%d\ntm=%d\nar=%d\nrh=%d\nrr=%d\nra=%d\nbs=%d\nrz=%.2f\nrdr=%.1f\ntr=%d\ntrd=%d\ntrp=%d\nag=%d\nrc=%d\nrcamt=%.2f\nft=%d\nfao=%.2f\nfat=%d\nfatm=%.1f\nvt=%d\nbsel=%d\nfhz=%d\ncr1=%.2f\ncr2=%.2f\ncr3=%.2f\ncs1=%.2f\ncs2=%.2f\ncs3=%.2f\nch=%d\nvesp=%d\nvrk=%d\nvb=%d\nvair=%d\nvairr=%.1f\nrspd=%.1f\nsus=%d\nfly=%d\nflk=%d\nfls=%.0f\ntpk=%d\nkpm=%d\nrep=%d\nlst=%d\nap=%d\ntrn=%d\ndms=%d\nthr=%d\ngdg=%d\ngho=%d\naup=%d\n",
        cfg.esp,cfg.radar,cfg.self,cfg.team,cfg.vis,cfg.spawnF,cfg.worldEsp,cfg.spot,cfg.hitSnd,
        cfg.specAuto,cfg.warmup,cfg.streamproof,cfg.aim,cfg.aimMode,cfg.writeMode,cfg.ctx,cfg.fireMode,
        cfg.fov,cfg.smooth,cfg.maxDist,cfg.jitter,cfg.react,cfg.headPct,cfg.writeAuto,
        RecFixS(),SprFixS(),cfg.recOn,cfg.sprOn,cfg.dmg,cfg.muzzle,cfg.edc,
        cfg.vehAim,cfg.vehFov,cfg.vehRate,cfg.vehSpd,cfg.vehInf,cfg.dmgOn,cfg.qs,cfg.prof,
        cfg.aimKey,cfg.panicKey,cfg.menuKey,cfg.logLvl,cfg.ovX,cfg.ovY,cfg.ovFont,cfg.cls,cfg.rec,
        cfg.espName,cfg.espSkel,cfg.espIcon,cfg.espHpNum,cfg.espScale,cfg.espTeam,cfg.arrows,
        cfg.radarHeight,cfg.radarRings,cfg.radarAir,cfg.boxStyle,cfg.radarZoom,cfg.radarRange,
        cfg.trig,cfg.trigDelay,cfg.trigPx,cfg.ammoGuard,cfg.recComp,cfg.recAmt,cfg.fitts,
        cfg.overshoot,cfg.fatigue,cfg.fatigueMin,cfg.visTol,cfg.boneSel,cfg.frameHz,
        cfg.clsRec[0],cfg.clsRec[1],cfg.clsRec[2],cfg.clsSpr[0],cfg.clsSpr[1],cfg.clsSpr[2],
        cfg.cham,cfg.vehEsp,cfg.vehRocket,cfg.vehBoat,cfg.vehAir,cfg.vehAirRate,cfg.rakSpd,
        cfg.specSuspend,cfg.fly,cfg.flyKey,cfg.flySpd,cfg.tpKey,cfg.kpm,cfg.report,cfg.losStrict,
        cfg.autoProf,cfg.trend,cfg.dmgSafe,cfg.threat,cfg.gadget,cfg.ghost,cfg.autoUpd);
    fclose(f);
}
void SaveCfg(){SaveCfgTo(ProfFile(cfg.prof));}
void LoadCfgFrom(const char*path){
    FILE*f=nullptr;if(fopen_s(&f,path,"r"))return;
    char k[24];float v;
    while(fscanf_s(f,"%23[^=]=%f\n",k,(unsigned)sizeof k,&v)==2){
        if(!strcmp(k,"esp"))cfg.esp=v;else if(!strcmp(k,"radar"))cfg.radar=v;
        else if(!strcmp(k,"self"))cfg.self=v;else if(!strcmp(k,"team"))cfg.team=v;
        else if(!strcmp(k,"vis"))cfg.vis=v;else if(!strcmp(k,"spawn"))cfg.spawnF=v;
        else if(!strcmp(k,"world"))cfg.worldEsp=v;else if(!strcmp(k,"spot"))cfg.spot=v;
        else if(!strcmp(k,"hit"))cfg.hitSnd=v;else if(!strcmp(k,"spec"))cfg.specAuto=v;
        else if(!strcmp(k,"warm"))cfg.warmup=v;else if(!strcmp(k,"sp"))cfg.streamproof=v;
        else if(!strcmp(k,"aim"))cfg.aim=v;else if(!strcmp(k,"mode"))cfg.aimMode=(int)v;
        else if(!strcmp(k,"wm"))cfg.writeMode=(int)v;else if(!strcmp(k,"ctx"))cfg.ctx=(int)v;
        else if(!strcmp(k,"fm"))cfg.fireMode=(int)v;else if(!strcmp(k,"fov"))cfg.fov=v;
        else if(!strcmp(k,"sm"))cfg.smooth=v;else if(!strcmp(k,"dist"))cfg.maxDist=v;
        else if(!strcmp(k,"jit"))cfg.jitter=v;else if(!strcmp(k,"react"))cfg.react=(int)v;
        else if(!strcmp(k,"head"))cfg.headPct=(int)v;else if(!strcmp(k,"auto"))cfg.writeAuto=v;
        else if(!strcmp(k,"rec"))cfg.recFix=v;else if(!strcmp(k,"spr"))cfg.sprFix=v;
        else if(!strcmp(k,"ron"))cfg.recOn=v;else if(!strcmp(k,"son"))cfg.sprOn=v;
        else if(!strcmp(k,"dmg"))cfg.dmg=v;else if(!strcmp(k,"muz"))cfg.muzzle=v;
        else if(!strcmp(k,"edc"))cfg.edc=(int)v;
        else if(!strcmp(k,"va"))cfg.vehAim=v;else if(!strcmp(k,"vf"))cfg.vehFov=v;
        else if(!strcmp(k,"vr"))cfg.vehRate=v;else if(!strcmp(k,"vs"))cfg.vehSpd=v;
        else if(!strcmp(k,"vi"))cfg.vehInf=v;
        else if(!strcmp(k,"dmgon"))cfg.dmgOn=v;else if(!strcmp(k,"qs"))cfg.qs=v;
        else if(!strcmp(k,"prof"))cfg.prof=(int)v;
        else if(!strcmp(k,"ak"))cfg.aimKey=(int)v;else if(!strcmp(k,"pk"))cfg.panicKey=(int)v;
        else if(!strcmp(k,"mk"))cfg.menuKey=(int)v;else if(!strcmp(k,"log"))cfg.logLvl=(int)v;
        else if(!strcmp(k,"ovx"))cfg.ovX=(int)v;else if(!strcmp(k,"ovy"))cfg.ovY=(int)v;
        else if(!strcmp(k,"ovf"))cfg.ovFont=(int)v;else if(!strcmp(k,"cls"))cfg.cls=(int)v;
        else if(!strcmp(k,"recr"))cfg.rec=v;
        else if(!strcmp(k,"nm"))cfg.espName=v;else if(!strcmp(k,"sk"))cfg.espSkel=v;
        else if(!strcmp(k,"ic"))cfg.espIcon=v;else if(!strcmp(k,"hpn"))cfg.espHpNum=v;
        else if(!strcmp(k,"scl"))cfg.espScale=v;else if(!strcmp(k,"tm"))cfg.espTeam=v;
        else if(!strcmp(k,"ar"))cfg.arrows=v;
        else if(!strcmp(k,"rh"))cfg.radarHeight=v;else if(!strcmp(k,"rr"))cfg.radarRings=v;
        else if(!strcmp(k,"ra"))cfg.radarAir=v;else if(!strcmp(k,"bs"))cfg.boxStyle=(int)v;
        else if(!strcmp(k,"rz"))cfg.radarZoom=v;else if(!strcmp(k,"rdr"))cfg.radarRange=v;
        else if(!strcmp(k,"tr"))cfg.trig=v;else if(!strcmp(k,"trd"))cfg.trigDelay=(int)v;
        else if(!strcmp(k,"trp"))cfg.trigPx=(int)v;else if(!strcmp(k,"ag"))cfg.ammoGuard=v;
        else if(!strcmp(k,"rc"))cfg.recComp=v;else if(!strcmp(k,"rcamt"))cfg.recAmt=v;
        else if(!strcmp(k,"ft"))cfg.fitts=v;else if(!strcmp(k,"fao"))cfg.overshoot=v;
        else if(!strcmp(k,"fat"))cfg.fatigue=v;else if(!strcmp(k,"fatm"))cfg.fatigueMin=v;
        else if(!strcmp(k,"vt"))cfg.visTol=v;else if(!strcmp(k,"bsel"))cfg.boneSel=(int)v;
        else if(!strcmp(k,"fhz"))cfg.frameHz=(int)v;
        else if(!strcmp(k,"cr1"))cfg.clsRec[0]=v;else if(!strcmp(k,"cr2"))cfg.clsRec[1]=v;
        else if(!strcmp(k,"cr3"))cfg.clsRec[2]=v;else if(!strcmp(k,"cs1"))cfg.clsSpr[0]=v;
        else if(!strcmp(k,"cs2"))cfg.clsSpr[1]=v;else if(!strcmp(k,"cs3"))cfg.clsSpr[2]=v;
        else if(!strcmp(k,"ch"))cfg.cham=v;else if(!strcmp(k,"vesp"))cfg.vehEsp=v;
        else if(!strcmp(k,"vrk"))cfg.vehRocket=v;else if(!strcmp(k,"vb"))cfg.vehBoat=v;
        else if(!strcmp(k,"vair"))cfg.vehAir=v;else if(!strcmp(k,"vairr"))cfg.vehAirRate=v;
        else if(!strcmp(k,"rspd"))cfg.rakSpd=v;
        else if(!strcmp(k,"sus"))cfg.specSuspend=v;else if(!strcmp(k,"fly"))cfg.fly=v;
        else if(!strcmp(k,"flk"))cfg.flyKey=(int)v;else if(!strcmp(k,"fls"))cfg.flySpd=v;
        else if(!strcmp(k,"tpk"))cfg.tpKey=(int)v;else if(!strcmp(k,"kpm"))cfg.kpm=v;
        else if(!strcmp(k,"rep"))cfg.report=v;else if(!strcmp(k,"lst"))cfg.losStrict=v;
        else if(!strcmp(k,"ap"))cfg.autoProf=v;else if(!strcmp(k,"trn"))cfg.trend=v;
        else if(!strcmp(k,"dms"))cfg.dmgSafe=v;
        else if(!strcmp(k,"thr"))cfg.threat=v;else if(!strcmp(k,"gdg"))cfg.gadget=v;
        else if(!strcmp(k,"gho"))cfg.ghost=v;else if(!strcmp(k,"aup"))cfg.autoUpd=v;
    }
    fclose(f);Clamp();
}
void LoadCfg(){
    const char*p=ProfFile(cfg.prof);FILE*t=nullptr;
    if(fopen_s(&t,p,"r"))LoadCfgFrom("bf.ini");
    else{fclose(t);LoadCfgFrom(p);}
}
void SwitchProf(int d){
    cfg.prof=(cfg.prof+d+3)%3;
    LoadCfgFrom(ProfFile(cfg.prof));
    Toast("Profil %d geladen",cfg.prof+1);
}
void SaveCls(){
    FILE*f=nullptr;if(fopen_s(&f,ClsFile(cfg.cls),"w")){Toast("Preset nicht schreibbar");return;}
    fprintf(f,"fov=%.1f\nsm=%.1f\nreact=%d\nhead=%d\njit=%.1f\nrec=%.2f\nspr=%.2f\nbi=%.2f\nbm=%.2f\n",
        cfg.fov,cfg.smooth,cfg.react,cfg.headPct,cfg.jitter,cfg.recFix,cfg.sprFix,cfg.blendIdle,cfg.blendMove);
    fclose(f);Toast("Preset %d gespeichert",cfg.cls);
}
void LoadCls(){
    FILE*f=nullptr;if(fopen_s(&f,ClsFile(cfg.cls),"r")){Toast("Preset %d leer",cfg.cls);return;}
    char k[24];float v;
    while(fscanf_s(f,"%23[^=]=%f\n",k,(unsigned)sizeof k,&v)==2){
        if(!strcmp(k,"fov"))cfg.fov=v;else if(!strcmp(k,"sm"))cfg.smooth=v;
        else if(!strcmp(k,"react"))cfg.react=(int)v;else if(!strcmp(k,"head"))cfg.headPct=(int)v;
        else if(!strcmp(k,"jit"))cfg.jitter=v;else if(!strcmp(k,"rec"))cfg.recFix=v;
        else if(!strcmp(k,"spr"))cfg.sprFix=v;else if(!strcmp(k,"bi"))cfg.blendIdle=v;
        else if(!strcmp(k,"bm"))cfg.blendMove=v;
    }
    fclose(f);Clamp();Toast("Preset %d geladen",cfg.cls);
}
void ExportCfg(){
    SYSTEMTIME t;GetLocalTime(&t);
    char p[64];sprintf_s(p,"bf_export_%04d%02d%02d_%02d%02d.txt",t.wYear,t.wMonth,t.wDay,t.wHour,t.wMinute);
    SaveCfgTo(p);Toast("Export: %s",p);
}
void ImportCfg(){
    WIN32_FIND_DATAA fd;HANDLE h=FindFirstFileA("bf_export_*.txt",&fd);
    char best[MAX_PATH]="";
    if(h!=INVALID_HANDLE_VALUE){
        do{if(strcmp(fd.cFileName,best)>0)strcpy_s(best,fd.cFileName);}while(FindNextFileA(h,&fd));
        FindClose(h);
    }
    if(!best[0]){Toast("kein Export vorhanden");return;}
    LoadCfgFrom(best);Toast("Import: %s",best);
}

// ---------------- Memory ----------------
HANDLE gH=nullptr;DWORD gPid=0;uptr gBase=0,gSize=0,gCGC=0;
HWND gGame=nullptr,gOver=nullptr,gMenu=nullptr;
bool gReady=false,gPanic=false,gRayOk=false,gAngleOk=true;
int gSw=1920,gSh=1080,gSpec=0;DWORD gSpecSeen=0;
RECT gMon{0,0,1920,1080};
uptr gLS=0;
int gVisOk=0,gVisAll=0;
bool gAmmoOk=true,gSuspend=false;
V3 gAimPos{};
char gSpecName[3][32]={};
int gSpecNames=0;
int gRayFail=0;
bool gDmgAuto=false;
float gLastPix=9999.f;
bool gShotHead=false;
float gRecAcc=0.f;
int gLastShots=0;
DWORD gLostAt=0;
V3 gFlyPos{};

// B1: Merker aus dem Prueflauf, 1 = Rueckstoss verdaechtig, 2 = Streuung verdaechtig
int gWrBad=0;
// B5: Handwert am Kopfanteil gesetzt, Governor haelt still
bool gGovHold=false;
// B6: Spectator, der uns im Blick hat
int gSpecSoldier=0;bool gSpecOnUs=false;DWORD gSpecOnUsAt=0;
// B3: Fahrzeugtyp mit verdrehtem Turm
int gVehSuspect=-1;

template<class T>T RD(uptr a){T v{};ReadProcessMemory(gH,(LPCVOID)a,&v,sizeof(T),nullptr);return v;}
template<class T>void WR(uptr a,T v){WriteProcessMemory(gH,(LPVOID)a,&v,sizeof(T),nullptr);}
inline bool Valid(uptr a){return a>0x10000&&a<0x7FFFFFFFFFFFULL;}
inline bool VObj(uptr o){if(!Valid(o))return false;uptr vt=RD<uptr>(o);return vt>=gBase&&vt<gBase+gSize;}

struct Saved{uptr a;float v;};std::vector<Saved>gSaved;uptr gLastWep=0;

// Stufe C1: Dirty-Marke, damit ein harter Kill nicht still Werte stehen laesst
void DirtySave(){
    if(gSaved.empty()){DeleteFileA("bf_dirty.txt");return;}
    FILE*f=nullptr;if(fopen_s(&f,"bf_dirty.txt","w"))return;
    fprintf(f,"base=%p ver=%s\n",(void*)gBase,kVer);
    for(auto&s:gSaved)fprintf(f,"%llX %.6f\n",(unsigned long long)(s.a-gBase),s.v);
    fclose(f);
}
void DirtyLoad(){
    if(!gBase)return;
    FILE*f=nullptr;if(fopen_s(&f,"bf_dirty.txt","r"))return;
    char ln[80];unsigned long long off;float v;
    if(!fgets(ln,sizeof ln,f)){fclose(f);return;}
    unsigned long long b=0;char ver[32]="";
    if(sscanf_s(ln,"base=%llX ver=%31s",&b,ver,(unsigned)sizeof ver)!=2){fclose(f);return;}
    if(b!=(unsigned long long)gBase){fclose(f);Log(L_WARN,"Dirty-Marke passt nicht zum Modul");return;}
    int n=0;
    while(fscanf_s(f,"%llX %f\n",&off,&v)==2){WR<float>((uptr)(gBase+off),v);++n;}
    fclose(f);
    if(n)Log(L_WARN,"%d alte Werte aus Dirty-Marke zurueckgeschrieben",n);
}

void RestoreAll(){for(auto&s:gSaved)WR<float>(s.a,s.v);gSaved.clear();gLastWep=0;DirtySave();}

std::map<uptr,uint32_t>gCham;
void ChamRestore(){
    for(auto&kv:gCham)WR<uint32_t>(kv.first+O.MAT_Base,kv.second);
    gCham.clear();
}

void ReportTrend();
void ReportSession(){
    if(!cfg.report||!gStarted)return;
    float min=(GetTickCount()-gStarted)/60000.f;
    FILE*f=nullptr;if(fopen_s(&f,"bf_session.txt","a"))return;
    SYSTEMTIME t;GetLocalTime(&t);
    fprintf(f,"%04d-%02d-%02d %02d:%02d  %.1f min  %d kills  %d kopf  %.1f%% hs  %.1f kpm  %d schuss\n",
        t.wYear,t.wMonth,t.wDay,t.wHour,t.wMinute,min,cfg.kills,cfg.hs,HsR(),
        min>0.1f?cfg.kills/min:0.f,cfg.shots);
    fclose(f);
    if(cfg.trend)ReportTrend();
}

// Stufe C8: Auswertung des Sitzungsberichts statt Rohdatei
void ReportTrend(){
    FILE*f=nullptr;if(fopen_s(&f,"bf_session.txt","r"))return;
    float hs[6]={},kp[6]={};int n=0;char line[256];
    while(fgets(line,sizeof line,f)){
        float mi=0,h=0,k=0;int ki=0;
        if(sscanf_s(line,"%*d-%*d-%*d %*d:%*d %f min %d kills %*d kopf %f%% hs %f kpm",&mi,&ki,&h,&k)!=4)continue;
        if(n<6){hs[n]=h;kp[n]=k;++n;}
        else{for(int i=1;i<6;++i){hs[i-1]=hs[i];kp[i-1]=kp[i];}hs[5]=h;kp[5]=k;}
    }
    fclose(f);
    if(n<3)return;
    float ah=0,ak=0;int m=n<6?n:6;
    for(int i=0;i<m-1;++i){ah+=hs[i];ak+=kp[i];}
    ah/=(float)(m-1);ak/=(float)(m-1);
    FILE*o=nullptr;if(fopen_s(&o,"bf_trend.txt","w"))return;
    fprintf(o,"Runden: %d\nSchnitt HS %.1f%%  KPM %.2f\nLetzte HS %.1f%%  KPM %.2f\n",m,ah,ak,hs[m-1],kp[m-1]);
    if(hs[m-1]>ah+8.f)fprintf(o,"WARNUNG HS-Rate steigt, Governor und Damage pruefen\n");
    if(kp[m-1]<ak*0.7f&&ak>0.2f)fprintf(o,"WARNUNG KPM faellt, Reaktion und Totzone pruefen\n");
    if(hs[m-1]<ah-8.f)fprintf(o,"Hinweis HS-Rate faellt, Kopfanteil zu niedrig\n");
    fclose(o);
}

LONG WINAPI CrashFilter(EXCEPTION_POINTERS*ep){
    DWORD code=(ep&&ep->ExceptionRecord)?ep->ExceptionRecord->ExceptionCode:0;
    Log(L_ERR,"Absturz 0x%08lX, Werte zurueck (%d)",code,(int)gSaved.size());
    RestoreAll();ChamRestore();
    return EXCEPTION_EXECUTE_HANDLER;
}

void UpdateScreen(){
    HMONITOR m=MonitorFromWindow(gGame?gGame:GetForegroundWindow(),MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{};mi.cbSize=sizeof mi;
    if(m&&GetMonitorInfoA(m,&mi))gMon=mi.rcMonitor;
    else{gMon={0,0,GetSystemMetrics(SM_CXSCREEN),GetSystemMetrics(SM_CYSCREEN)};}
    int w=gMon.right-gMon.left,h=gMon.bottom-gMon.top;
    if(w<320||h<240)return;
    gSw=w;gSh=h;
    if(gOver){
        SetWindowPos(gOver,HWND_TOPMOST,gMon.left,gMon.top,w,h,SWP_NOACTIVATE|SWP_NOZORDER);
        if(cfg.streamproof)SetWindowDisplayAffinity(gOver,WDA_EXCLUDEFROMCAPTURE);
    }
}

bool ResolveMod(){
    HANDLE s=CreateToolhelp32Snapshot(TH32CS_SNAPMODULE|TH32CS_SNAPMODULE32,gPid);
    if(s==INVALID_HANDLE_VALUE)return false;
    MODULEENTRY32 me{};me.dwSize=sizeof me;bool ok=false;
    if(Module32First(s,&me)){gBase=(uptr)me.modBaseAddr;gSize=me.modBaseSize;ok=true;}
    CloseHandle(s);return ok;
}
uptr Scan(const char*sig){
    if(!gSize)return 0;
    std::vector<BYTE>img(gSize);
    if(!ReadProcessMemory(gH,(LPCVOID)gBase,img.data(),gSize,nullptr))return 0;
    std::vector<BYTE>p;std::vector<bool>w;
    for(const char*c=sig;*c;){if(*c==' '){++c;continue;}
        if(*c=='?'){p.push_back(0);w.push_back(true);++c;}
        else{p.push_back((BYTE)strtoul(std::string(c,2).c_str(),nullptr,16));w.push_back(false);c+=2;}}
    for(size_t i=0;i+p.size()<gSize;++i){bool ok=true;
        for(size_t j=0;j<p.size();++j)if(!w[j]&&img[i+j]!=p[j]){ok=false;break;}
        if(ok)return gBase+i;}
    return 0;
}
DWORD BuildStamp(){
    if(!gBase)return 0;
    DWORD pe=RD<DWORD>(gBase+0x3C);
    if(pe<0x40||pe>0x2000)return 0;
    return RD<DWORD>(gBase+pe+8);
}
bool gBuildChanged=false;DWORD gBuild=0;
void CheckBuild(){
    gBuild=BuildStamp();
    FILE*f=nullptr;char ver[32]="";DWORD old=0;
    if(!fopen_s(&f,"bf_build.txt","r")){
        if(fscanf_s(f,"%31s %lu",ver,(unsigned)sizeof ver,&old)!=2)old=0;
        fclose(f);
    }
    if(!old||!gBuild)return;
    if(old!=gBuild){gBuildChanged=true;Log(L_WARN,"Spielbuild geaendert, Offsets pruefen");}
    else if(ver[0]&&strcmp(ver,kVer)){gBuildChanged=true;Log(L_WARN,"Andere Cheatversion markiert (%s gegen %s)",ver,kVer);}
}
void StoreBuild(){
    FILE*f=nullptr;if(fopen_s(&f,"bf_build.txt","w"))return;
    fprintf(f,"%s %lu\n",kVer,BuildStamp());fclose(f);gBuildChanged=false;
}
// B1: Pruefergebnis fuer Rueckstoss und Streuung lesen
void ReadWrFlags(){
    FILE*f=nullptr;if(fopen_s(&f,"bf_wr.txt","r"))return;
    int a=0,b=0;if(fscanf_s(f,"%d %d",&a,&b)==2)gWrBad=(a?1:0)|(b?2:0);
    fclose(f);
    if(gWrBad)Log(L_WARN,"Rueckstoss/Streuung als verdaechtig markiert, Faktor 1.0");
}
static const char*kCgcSigs[]={
    "48 8B 0D ? ? ? ? 48 8B 01 FF 50 20",
    "48 8B 0D ? ? ? ? 48 8B D9 E8 ? ? ? ?",
    "48 8B 0D ? ? ? ? 48 85 C9 74",
};
bool RayInit(uptr fn,uptr world);
uptr gSigHit=0;
bool Attach(){
    gGame=FindWindowA("Battlefield 4",nullptr);if(!gGame)return false;
    GetWindowThreadProcessId(gGame,&gPid);if(!gPid)return false;
    gH=OpenProcess(PROCESS_QUERY_INFORMATION|PROCESS_VM_READ|PROCESS_VM_WRITE|PROCESS_VM_OPERATION,FALSE,gPid);
    if(!gH)return false;
    if(!ResolveMod())return false;
    uptr hit=0;for(auto s:kCgcSigs){hit=Scan(s);if(hit)break;}
    if(!hit){Log(L_ERR,"CGC-Pattern nicht gefunden");return false;}
    gSigHit=hit;
    int32_t rel=RD<int32_t>(hit+3);gCGC=RD<uptr>(hit+3+4+rel);
    if(!Valid(gCGC)){Log(L_ERR,"CGC ungueltig");return false;}
    CheckBuild();ReadWrFlags();
    uptr rs=Scan("40 53 48 83 EC 20 48 8B D9 48 8B 49 08 E8");
    if(rs&&RayInit(rs,gCGC))Log(L_INFO,"Raycast initialisiert");
    else Log(L_WARN,"Raycast nicht gefunden, Sichtpruefung passiv");
    return true;
}

// ---------------- HWID ----------------
void NewGuid(char*out,size_t n){
    unsigned r[4];
    for(int i=0;i<4;++i)r[i]=(unsigned)(rand()*0x10000u+rand())^(GetTickCount()*7u);
    sprintf_s(out,n,"%08X-%04X-%04X-%04X-%08X%04X",
        r[0],(unsigned short)(r[1]&0xFFFF),(unsigned short)(r[2]&0xFFFF),
        (unsigned short)(r[3]&0xFFFF),r[0]^r[2],(unsigned short)(r[1]&0xFFFF));
}
bool ReadGuid(char*out,DWORD n){
    HKEY k;
    if(RegOpenKeyExA(HKEY_LOCAL_MACHINE,"SOFTWARE\\Microsoft\\Cryptography",0,KEY_READ|KEY_WOW64_64KEY,&k))return false;
    DWORD sz=n,ty=0;
    LONG r=RegQueryValueExA(k,"MachineGuid",nullptr,&ty,(LPBYTE)out,&sz);
    RegCloseKey(k);return r==ERROR_SUCCESS;
}
bool WriteGuid(const char*g){
    HKEY k;
    if(RegOpenKeyExA(HKEY_LOCAL_MACHINE,"SOFTWARE\\Microsoft\\Cryptography",0,KEY_SET_VALUE|KEY_WOW64_64KEY,&k))return false;
    LONG r=RegSetValueExA(k,"MachineGuid",0,REG_SZ,(const BYTE*)g,(DWORD)strlen(g)+1);
    RegCloseKey(k);return r==ERROR_SUCCESS;
}
int RunHwid(int mode){
    char guid[64]="";char vol[64]="";
    DWORD vsn=0;GetVolumeInformationA("C:\\",vol,64,&vsn,nullptr,nullptr,nullptr,0);
    if(!ReadGuid(guid,sizeof guid))strcpy_s(guid,"?");
    char host[64]="";DWORD hn=64;GetComputerNameA(host,&hn);
    printf("Computer   %s\nVolume C:  %08lX\nMachineGuid %s\n\n",host,vsn,guid);
    if(mode==0)return 0;
    FILE*f=nullptr;
    if(fopen_s(&f,"bf_hwid.txt","a"))return 2;
    fprintf(f,"%08lX %s\n",vsn,guid);
    fclose(f);
    if(mode==1){printf("gesichert in bf_hwid.txt\n");return 0;}
    char ng[64];NewGuid(ng,sizeof ng);
    if(!WriteGuid(ng)){printf("Schreiben fehlgeschlagen, Adminrechte?\n");return 3;}
    printf("neu %s\nWindows neu anmelden.\n",ng);
    return 0;
}

// ---------------- Quelle holen ----------------
// Holt die aktuelle bf4.cpp von GitHub, prueft die Pruefsumme und legt sie ab.
// Gebaut wird danach mit build.bat, damit kein laufendes Programm getauscht wird.
static const wchar_t kUpdHost[]=L"raw.githubusercontent.com";
static const wchar_t kUpdVer[]=L"/IIxTapOut/BF4-Code/main/bin/latest.txt";
static const wchar_t kUpdSrc[]=L"/IIxTapOut/BF4-Code/main/src/bf4.cpp";
bool gUpdBusy=false;

int CmpVer(const char*a,const char*b){
    int i=0,j=0;
    while(a[i]||b[j]){
        int x=0,y=0;
        while(a[i]>='0'&&a[i]<='9')x=x*10+(a[i++]-'0');
        while(b[j]>='0'&&b[j]<='9')y=y*10+(b[j++]-'0');
        if(x!=y)return x<y?-1:1;
        while(a[i]&&(a[i]<'0'||a[i]>'9'))++i;
        while(b[j]&&(b[j]<'0'||b[j]>'9'))++j;
    }
    return 0;
}
bool HttpGet(const wchar_t*path,std::string&out,size_t maxBytes){
    out.clear();
    HINTERNET s=WinHttpOpen(L"BF4-Updater/1.0",WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,
        WINHTTP_NO_PROXY_NAME,WINHTTP_NO_PROXY_BYPASS,0);
    if(!s)return false;
    WinHttpSetTimeouts(s,5000,5000,8000,8000);
    HINTERNET c=WinHttpConnect(s,kUpdHost,INTERNET_DEFAULT_HTTPS_PORT,0);
    if(!c){WinHttpCloseHandle(s);return false;}
    HINTERNET r=WinHttpOpenRequest(c,L"GET",path,nullptr,WINHTTP_NO_REFERER,
        WINHTTP_DEFAULT_ACCEPT_TYPES,WINHTTP_FLAG_SECURE);
    if(!r){WinHttpCloseHandle(c);WinHttpCloseHandle(s);return false;}
    bool ok=false;
    if(WinHttpSendRequest(r,WINHTTP_NO_ADDITIONAL_HEADERS,0,nullptr,0,0,0)&&
       WinHttpReceiveResponse(r,nullptr)){
        DWORD code=0,sz=sizeof code;
        WinHttpQueryHeaders(r,WINHTTP_QUERY_STATUS_CODE|WINHTTP_QUERY_FLAG_NUMBER,
            WINHTTP_HEADER_NAME_BY_INDEX,&code,&sz,WINHTTP_NO_HEADER_INDEX);
        if(code==200){
            ok=true;
            DWORD got=0;char buf[8192];
            while(WinHttpReadData(r,buf,sizeof buf,&got)&&got>0){
                out.append(buf,got);
                if(out.size()>maxBytes){ok=false;break;}
            }
        }
    }
    WinHttpCloseHandle(r);WinHttpCloseHandle(c);WinHttpCloseHandle(s);
    return ok;
}
bool Sha256File(const char*p,char*hex){
    FILE*f=nullptr;if(fopen_s(&f,p,"rb"))return false;
    BCRYPT_ALG_HANDLE hA=nullptr;BCRYPT_HASH_HANDLE hH=nullptr;
    DWORD cb=0,hl=0;bool ok=false;
    if(BCryptOpenAlgorithmProvider(&hA,BCRYPT_SHA256_ALGORITHM,nullptr,0)==0){
        BCryptGetProperty(hA,BCRYPT_OBJECT_LENGTH,(PUCHAR)&hl,sizeof hl,&cb,0);
        std::vector<BYTE>obj(hl?hl:1);
        if(BCryptCreateHash(hA,&hH,obj.data(),hl,nullptr,0,0)==0){
            BYTE buf[16384];size_t n;
            while((n=fread(buf,1,sizeof buf,f))>0)BCryptHashData(hH,buf,(ULONG)n,0);
            BYTE dig[32];
            if(BCryptFinishHash(hH,dig,32,0)==0){
                for(int i=0;i<32;++i)sprintf_s(hex+i*2,3,"%02x",dig[i]);
                ok=true;
            }
            BCryptDestroyHash(hH);
        }
        BCryptCloseAlgorithmProvider(hA,0);
    }
    fclose(f);return ok;
}
void UpdNote(const char*fmt,...){
    char b[160];va_list a;va_start(a,fmt);vsnprintf(b,sizeof b,fmt,a);va_end(a);
    Log(L_WARN,"%s",b);Toast("%s",b);
}
bool DoUpdate(bool quiet){
    if(gUpdBusy)return false;
    gUpdBusy=true;
    std::string txt;
    if(!HttpGet(kUpdVer,txt,4096)){
        if(!quiet)UpdNote("Update: Abruf fehlgeschlagen");
        gUpdBusy=false;return false;
    }
    char ver[32]="",hash[80]="";
    if(sscanf_s(txt.c_str(),"%31s %79s",ver,(unsigned)sizeof ver,hash,(unsigned)sizeof hash)<2){
        UpdNote("Update: Marke unlesbar");gUpdBusy=false;return false;
    }
    if(CmpVer(ver,kVer)<=0){
        if(!quiet)Toast("Update: %s ist aktuell",kVer);
        gUpdBusy=false;return false;
    }
    UpdNote("Update: %s verfuegbar, lade Quelle",ver);
    std::string src;
    if(!HttpGet(kUpdSrc,src,2u*1024u*1024u)||src.size()<20000){
        UpdNote("Update: Download fehlgeschlagen");gUpdBusy=false;return false;
    }
    FILE*f=nullptr;
    if(fopen_s(&f,"bf4.cpp.new","wb")){UpdNote("Update: bf4.cpp.new nicht schreibbar");gUpdBusy=false;return false;}
    fwrite(src.data(),1,src.size(),f);fclose(f);
    char dig[80]="";
    if(!Sha256File("bf4.cpp.new",dig)){
        UpdNote("Update: Pruefsumme nicht berechenbar");
        DeleteFileA("bf4.cpp.new");gUpdBusy=false;return false;
    }
    if(_stricmp(dig,hash)){
        UpdNote("Update: Pruefsumme falsch, verworfen");
        DeleteFileA("bf4.cpp.new");gUpdBusy=false;return false;
    }
    if(!MoveFileExA("bf4.cpp","bf4.cpp.old",MOVEFILE_REPLACE_EXISTING)||
       !MoveFileExA("bf4.cpp.new","bf4.cpp",MOVEFILE_REPLACE_EXISTING)){
        UpdNote("Update: Quelle liegt als bf4.cpp.new bereit");
        gUpdBusy=false;return false;
    }
    FILE*u=nullptr;
    if(!fopen_s(&u,"bf_update.txt","a")){
        SYSTEMTIME t;GetLocalTime(&t);
        fprintf(u,"%04d-%02d-%02d %02d:%02d  Quelle %s -> %s\n",
            t.wYear,t.wMonth,t.wDay,t.wHour,t.wMinute,kVer,ver);
        fclose(u);
    }
    Log(L_WARN,"Quelle auf %s geholt, Neubau noetig",ver);
    Toast("Quelle %s geholt, build.bat ausfuehren",ver);
    gUpdBusy=false;
    return true;
}
DWORD WINAPI UpdThread(LPVOID){Sleep(4000);DoUpdate(true);return 0;}

// ---------------- Game ----------------
struct Ctx{uptr cgc,pm,lp,ls;M4 vp;int team;V3 eye;};
inline float FovY(const M4&vp){return 2.f*atanf(1.f/maxf(vp.m[1][1],0.0001f));}
inline float Zoom(const M4&vp){float z=tanf(1.05f*0.5f)/tanf(FovY(vp)*0.5f);return std::clamp(z,0.5f,12.f);}
inline V3 Dir(const M4&vp){V3 d{vp.m[2][0],vp.m[2][1],vp.m[2][2]};float l=maxf(Len(d),0.001f);return{-d.x/l,-d.y/l,-d.z/l};}
inline bool W2S(const V3&w,const M4&vp,int sw,int sh,POINT&o){
    float x=w.x*vp.m[0][0]+w.y*vp.m[1][0]+w.z*vp.m[2][0]+vp.m[3][0];
    float y=w.x*vp.m[0][1]+w.y*vp.m[1][1]+w.z*vp.m[2][1]+vp.m[3][1];
    float ww=w.x*vp.m[0][3]+w.y*vp.m[1][3]+w.z*vp.m[2][3]+vp.m[3][3];
    if(ww<0.001f)return false;
    o.x=(LONG)((sw*0.5f)*(x/ww)+sw*0.5f);o.y=(LONG)(-(sh*0.5f)*(y/ww)+sh*0.5f);return true;
}
bool Fetch(Ctx&c){
    c.cgc=RD<uptr>(gCGC);if(!Valid(c.cgc))return false;
    c.pm=RD<uptr>(c.cgc+O.PM_Players);if(!Valid(c.pm))return false;
    uptr gr=RD<uptr>(c.cgc+O.GR);if(!Valid(gr))return false;
    c.vp=RD<M4>(gr+O.GR_VP);
    c.lp=RD<uptr>(c.pm+O.PM_Local);if(!Valid(c.lp))return false;
    uptr sp=RD<uptr>(c.lp+O.CP_SP);if(!Valid(sp))return false;
    c.ls=RD<uptr>(sp+O.SP_Soldier);if(!Valid(c.ls))return false;
    gLS=c.ls;
    c.team=RD<int>(sp+O.SP_Team);
    V3 t=RD<V3>(c.ls+O.SE_Tf+0x30);V3 d=Dir(c.vp);
    c.eye={t.x+d.x*0.1f,t.y+d.y*0.1f,t.z+d.z*0.1f};
    return true;
}
inline V3 Bone(uptr s,int b){M4 m=RD<M4>(s+O.SE_Bones+b*64);return{m.m[3][0],m.m[3][1],m.m[3][2]};}
inline V3 Feet(uptr s){return RD<V3>(s+O.SE_Tf+0x30);}
inline bool InVehicle(const Ctx&c){uptr v=RD<uptr>(c.lp+O.CP_Ctl);return VObj(v);}
V3 MuzzleOrigin(const Ctx&c){
    if(!cfg.muzzle)return c.eye;
    uptr sw=RD<uptr>(c.ls+O.SE_Wep);if(!VObj(sw))return c.eye;
    V3 m=RD<V3>(sw+O.SW_Muzzle);
    if(Len(m)>100.f&&Dst(m,c.eye)<3.f)return m;
    return c.eye;
}
int WeaponClassOf(uptr sol){
    uptr sw=RD<uptr>(sol+O.SE_Wep);if(!VObj(sw))return 0;
    uptr wep=RD<uptr>(sw+O.SW_Wep);if(!VObj(wep))return 0;
    uptr pd=RD<uptr>(wep+O.WE_Proj);if(!VObj(pd))return 0;
    Ball b;b.spd=RD<float>(pd+O.PD_Spd);b.ok=b.spd>30.f&&b.spd<3000.f;
    return Classify(b);
}
bool ReadName(uptr cp,char*out,int n){
    uptr p=RD<uptr>(cp+O.CP_Name);if(!Valid(p))return false;
    char buf[40]{};if(!ReadProcessMemory(gH,(LPCVOID)p,buf,n,nullptr))return false;
    int w=0;
    if(buf[0]&&buf[1]==0){
        for(int i=0;i+1<n&&buf[i];i+=2)if((unsigned char)buf[i]>=32&&(unsigned char)buf[i]<127)out[w++]=buf[i];
    }else{
        for(int i=0;i<n&&buf[i];++i)if((unsigned char)buf[i]>=32&&(unsigned char)buf[i]<127)out[w++]=buf[i];
    }
    out[w]=0;return w>0;
}
// A3: zwei Stufen, verdeckt gedaempft, sichtbar voll
void ChamApply(uptr s,int cls,bool muted){
    if(!cfg.cham)return;
    uptr m=RD<uptr>(s+O.SE_Mat);if(!VObj(m))return;
    uptr a=m+O.MAT_Base;
    auto it=gCham.find(m);
    if(it==gCham.end()){
        uint32_t cur=RD<uint32_t>(a);
        if(cur==0)return;
        gCham[m]=cur;
    }
    COLORREF c=ClassColor(cls);
    float k=muted?0.45f:1.f;
    uint32_t v=((uint32_t)(muted?150:255)<<24)
        |((uint32_t)(GetRValue(c)*k)<<16)|((uint32_t)(GetGValue(c)*k)<<8)|(uint32_t)(GetBValue(c)*k);
    if(RD<uint32_t>(a)!=v)WR<uint32_t>(a,v);
}

// Stufe C2: Bodenabgleich ueber Abwaertsstrahl, danach Ebenen-Clamp
bool GroundSnap(V3&p,float maxDrop){
    if(!gRayOk)return false;
    for(float dy=0.f;dy<=maxDrop;dy+=0.25f){
        V3 to{p.x,p.y-dy,p.z};
        if(RayVis({p.x,p.y+maxDrop,p.z},to,0.35f)){p.y=to.y+0.03f;return true;}
    }
    return false;
}
bool TeleportTo(V3 p){
    if(!gLS||!Valid(gLS))return false;
    if(Len(p)<100.f||Len(p)>20000.f)return false;
    V3 g=p;
    if(GroundSnap(g,3.f))p=g;
    WR<V3>(gLS+O.SE_Tf+0x30,p);
    WR<V3>(gLS+O.SE_Vel,V3{0,0,0});
    Sleep(25);
    if(!Valid(gLS))return true;
    WR<V3>(gLS+O.SE_Tf+0x30,p);
    WR<V3>(gLS+O.SE_Vel,V3{0,0,0});
    gFlyPos=p;
    return true;
}
// Stufe C3: weicher Noclip statt Sprung, mit Bodenfolge
void FlyStep(const Ctx&c,DWORD dt){
    if(!cfg.fly||InVehicle(c))return;
    if(!(GetAsyncKeyState(cfg.flyKey)&0x8000)){gFlyPos=V3{};return;}
    if(dt>100)dt=100;
    V3 d=Dir(c.vp);V3 p=Feet(c.ls);
    if(Len(gFlyPos)<1.f||Dst(gFlyPos,p)>6.f)gFlyPos=p;
    float step=minf(cfg.flySpd*dt/1000.f,8.f);
    V3 want{p.x+d.x*step,p.y+d.y*step,p.z+d.z*step};
    gFlyPos.x+=(want.x-gFlyPos.x)*0.55f;
    gFlyPos.y+=(want.y-gFlyPos.y)*0.55f;
    gFlyPos.z+=(want.z-gFlyPos.z)*0.55f;
    if(d.y<-0.15f){
        V3 g=gFlyPos;
        if(GroundSnap(g,2.f))gFlyPos.y=g.y;
    }
    if(Len(gFlyPos)>100.f&&Len(gFlyPos)<20000.f)WR<V3>(c.ls+O.SE_Tf+0x30,gFlyPos);
}

// ---------------- Ballistik ----------------
std::map<uint64_t,Ball>gBallCache;
uint64_t WPrint(uptr w){uint64_t h=0xcbf29ce484222325ULL;for(int i=0;i<4;++i)h=(h^RD<uint32_t>(w+i*4))*0x100000001b3ULL;return h;}
Ball ResolveBall(uptr ls){
    uptr sw=RD<uptr>(ls+O.SE_Wep);if(!VObj(sw))return{};
    uptr wep=RD<uptr>(sw+O.SW_Wep);if(!VObj(wep))return{};
    uptr pd=RD<uptr>(wep+O.WE_Proj);
    if(VObj(pd)){
        Ball b;b.spd=RD<float>(pd+O.PD_Spd);b.grv=RD<float>(pd+O.PD_Grv);
        b.ok=b.spd>30.f&&b.spd<3000.f;
        if(b.ok){gBallCache[WPrint(wep)]=b;return b;}
    }
    auto it=gBallCache.find(WPrint(wep));
    if(it!=gBallCache.end())return it->second;
    return{};
}
int Classify(const Ball&b){
    if(!b.ok)return 0;
    if(b.spd>550.f)return 3;
    if(b.spd>400.f)return 2;
    if(b.spd<300.f)return 1;
    return 2;
}
V3 Predict(V3 t,V3 tv,V3 o,const Ball&b){
    V3 a=t;
    for(int i=0;i<4;++i){float tt=Dst(o,a)/maxf(b.spd,1.f);
        a.x=t.x+tv.x*tt;a.y=t.y+tv.y*tt+0.5f*b.grv*tt*tt;a.z=t.z+tv.z*tt;}
    return a;
}
int ClsIdx(int c){return c==1?0:c==3?2:1;}
float RecFactor(int cls){
    if(gWrBad&1)return 1.f;
    if(cfg.writeAuto){
        float h=HsR();
        if(h>44.f)return 0.35f;if(h<28.f)return 0.18f;
    }
    return cfg.clsRec[ClsIdx(cls)];
}
float SprFactor(int cls){
    if(gWrBad&2)return 1.f;
    if(cfg.writeAuto&&HsR()>44.f)return 0.62f;
    return cfg.clsSpr[ClsIdx(cls)];
}
// B2: sicherer Modus hebt nur das Minimum auf den Klassenmedian
float DmgMedian(int cls){
    switch(cls){
    case 1:return 18.f;
    case 3:return 55.f;
    case 2:return 24.f;
    default:return 20.f;
    }
}
void ApplyWeapon(){
    if(!cfg.recOn&&!cfg.sprOn&&!cfg.dmgOn)return;
    uptr sw=RD<uptr>(gLS+O.SE_Wep);if(!VObj(sw))return;
    uptr wep=RD<uptr>(sw+O.SW_Wep);if(!VObj(wep)||wep==gLastWep)return;
    RestoreAll();gLastWep=wep;
    int cls=Classify(ResolveBall(gLS));
    auto putR=[&](uptr a,float f,float lo,float hi){float o=RD<float>(a);if(o>lo&&o<hi){gSaved.push_back({a,o});WR<float>(a,o*f);}};
    float r=RecFactor(cls),s=SprFactor(cls);
    if(cfg.recOn){putR(wep+O.WE_Rec1,r,0.001f,50.f);putR(wep+O.WE_Rec2,r,0.001f,50.f);}
    if(cfg.sprOn){putR(wep+O.WE_Spr1,s,0.001f,50.f);putR(wep+O.WE_Spr2,s,0.001f,50.f);putR(wep+O.WE_Spr3,s,0.001f,50.f);}
    if(cfg.dmgOn){
        float mn=RD<float>(wep+O.WE_DmgMin),mx=RD<float>(wep+O.WE_DmgMax);
        if(mn>0.5f&&mn<300.f&&mx>0.5f&&mx<300.f){
            gSaved.push_back({wep+O.WE_DmgMin,mn});
            if(cfg.dmgSafe){
                float t=DmgMedian(cls);
                WR<float>(wep+O.WE_DmgMin,mn<t?t:mn);
            }else{
                gSaved.push_back({wep+O.WE_DmgMax,mx});
                WR<float>(wep+O.WE_DmgMin,mn*cfg.dmg);
                WR<float>(wep+O.WE_DmgMax,mx*cfg.dmg);
            }
        }
    }
    DirtySave();
}
void QuickScope(const Ctx&c){
    if(!cfg.qs)return;
    if(!(GetAsyncKeyState(VK_RBUTTON)&0x8000))return;
    uptr sw=RD<uptr>(c.ls+O.SE_Wep);if(!VObj(sw))return;
    uptr wep=RD<uptr>(sw+O.SW_Wep);if(!VObj(wep))return;
    Ball b=ResolveBall(c.ls);
    if(Classify(b)!=1)return;
    float z=RD<float>(wep+O.WE_Zoom);
    if(z>=0.f&&z<0.99f)WR<float>(wep+O.WE_Zoom,1.f);
}
bool AmmoReady(uptr ls){
    if(!cfg.ammoGuard)return true;
    uptr sw=RD<uptr>(ls+O.SE_Wep);if(!VObj(sw))return true;
    uptr wep=RD<uptr>(sw+O.SW_Wep);if(!VObj(wep))return true;
    int am=RD<int>(wep+O.WE_Ammo);
    if(am<0||am>999)return true;
    return am>0;
}

// ---------------- Aufzeichnung ----------------
FILE*gRec=nullptr;
void RecOpen(){
    if(gRec)return;
    if(fopen_s(&gRec,"bf_rec.txt","w")){gRec=nullptr;Toast("Aufzeichnung nicht schreibbar");return;}
    fprintf(gRec,"# from | target | vel | spd grv | yaw pitch\n");
    Toast("Aufzeichnung an");
}
void RecClose(){
    if(!gRec)return;
    fclose(gRec);gRec=nullptr;Toast("Aufzeichnung aus, bf_rec.txt");
}
void RecLine(V3 from,V3 tg,V3 vel,float spd,float grv,float yaw,float pit){
    if(!gRec)return;
    fprintf(gRec,"%.4f %.4f %.4f | %.4f %.4f %.4f | %.4f %.4f %.4f | %.2f %.2f | %.5f %.5f\n",
        from.x,from.y,from.z,tg.x,tg.y,tg.z,vel.x,vel.y,vel.z,spd,grv,yaw,pit);
}
int RunReplay(){
    FILE*f=nullptr;if(fopen_s(&f,"bf_rec.txt","r")){Toast("keine Aufzeichnung");return 2;}
    FILE*o=nullptr;fopen_s(&o,"bf_replay.txt","w");
    int n=0,bad=0;char line[320];
    while(fgets(line,sizeof line,f)){
        if(line[0]=='#')continue;
        V3 fr{},tg{},vl{};float spd=0,grv=0,yw=0,pt=0;
        int got=sscanf_s(line,"%f %f %f | %f %f %f | %f %f %f | %f %f | %f %f",
            &fr.x,&fr.y,&fr.z,&tg.x,&tg.y,&tg.z,&vl.x,&vl.y,&vl.z,&spd,&grv,&yw,&pt);
        if(got!=13)continue;
        Ball b;b.spd=spd;b.grv=grv;b.ok=spd>30.f&&spd<3000.f;
        V3 p=Predict(tg,vl,fr,b);
        V3 d{p.x-fr.x,p.y-fr.y,p.z-fr.z};float l=maxf(Len(d),0.001f);
        float y2=atan2f(d.x,d.z),p2=-asinf(d.y/l);
        float e=fabsf(Wrap(y2-yw))+fabsf(p2-pt);
        ++n;
        if(e>0.002f){++bad;if(o)fprintf(o,"ABW %.5f  soll %.5f %.5f  ist %.5f %.5f\n",e,y2,p2,yw,pt);}
    }
    fclose(f);if(o)fclose(o);
    Toast("Wiedergabe: %d Zeilen, %d Abweichung",n,bad);
    return bad?1:0;
}

// B4: Kalibrier-Assistent, Vorschlaege aus der eigenen Aufzeichnung
int RunCalib(){
    FILE*f=nullptr;if(fopen_s(&f,"bf_rec.txt","r")){Toast("keine Aufzeichnung");return 2;}
    double sum[4]={0,0,0,0};int cnt[4]={0,0,0,0};char line[320];
    while(fgets(line,sizeof line,f)){
        if(line[0]=='#')continue;
        V3 fr{},tg{},vl{};float spd=0,grv=0,yw=0,pt=0;
        int got=sscanf_s(line,"%f %f %f | %f %f %f | %f %f %f | %f %f | %f %f",
            &fr.x,&fr.y,&fr.z,&tg.x,&tg.y,&tg.z,&vl.x,&vl.y,&vl.z,&spd,&grv,&yw,&pt);
        if(got!=13)continue;
        Ball b;b.spd=spd;b.grv=grv;b.ok=spd>30.f&&spd<3000.f;
        V3 p=Predict(tg,vl,fr,b);
        V3 d{p.x-fr.x,p.y-fr.y,p.z-fr.z};float l=maxf(Len(d),0.001f);
        float y2=atan2f(d.x,d.z),p2=-asinf(d.y/l);
        float e=(fabsf(Wrap(y2-yw))+fabsf(p2-pt))*57.2958f;
        int c=Classify(b);if(c<0||c>3)continue;
        sum[c]+=e;++cnt[c];
    }
    fclose(f);
    FILE*o=nullptr;if(fopen_s(&o,"bf_calib.txt","w"))return 2;
    fprintf(o,"Kalibrierung aus bf_rec.txt\n\n");
    const char*nm[4]={"UNBEKANNT","NAH","MITTEL","FERN"};
    for(int c=0;c<4;++c){
        if(cnt[c]<10){fprintf(o,"%-10s zu wenig Zeilen (%d)\n",nm[c],cnt[c]);continue;}
        double avg=sum[c]/cnt[c];
        float tz=(float)std::clamp(avg*0.4,0.10,0.90);
        int rt=(int)std::clamp(160.0-avg*6.0,40.0,200.0);
        float sm=(float)std::clamp(6.0+avg*2.5,1.0,15.0);
        fprintf(o,"%-10s n=%d  mittlere Abweichung %.3f Grad\n  Vorschlag Totzone %.2f  Reaktion %d ms  Smooth %.1f\n",
            nm[c],cnt[c],avg,tz,rt,sm);
    }
    fprintf(o,"\nTotzone steht fest im Code (0.35 * Zoom). Vorschlaege dienen dem Abgleich, nicht dem Selbstsetzen.\n");
    fclose(o);
    Toast("Kalibrierung: bf_calib.txt");
    return 0;
}

// ---------------- Raycast ----------------
static const BYTE kStub[]={0x48,0xB9,0,0,0,0,0,0,0,0,0x48,0xBA,0,0,0,0,0,0,0,0,
0x49,0xB8,0,0,0,0,0,0,0,0,0x49,0xB9,0,0,0,0,0,0,0,0,0x48,0xB8,0,0,0,0,0,0,0,0,
0x48,0x83,0xEC,0x28,0xFF,0xD0,0x48,0x83,0xC4,0x28,0x48,0xBA,0,0,0,0,0,0,0,0,
0xC6,0x02,0x01,0x48,0xBA,0,0,0,0,0,0,0,0,0x88,0x02,0xC3};
uptr gRayBuf=0,gRayFn=0,gRayWorld=0;
bool RayInit(uptr fn,uptr world){
    gRayBuf=(uptr)VirtualAllocEx(gH,nullptr,0x1000,MEM_COMMIT|MEM_RESERVE,PAGE_EXECUTE_READWRITE);
    if(!gRayBuf)return false;
    for(size_t i=0;i<sizeof kStub;++i)WR<BYTE>(gRayBuf+i,kStub[i]);
    WR<uint64_t>(gRayBuf+2,world);WR<uint64_t>(gRayBuf+36,fn);
    WR<uint64_t>(gRayBuf+46,gRayBuf+0x600);WR<uint64_t>(gRayBuf+57,gRayBuf+0x604);
    gRayOk=true;return true;
}
bool RayVis(V3 from,V3 to,float tol){
    if(!gRayOk)return true;
    WR<V3>(gRayBuf+0x200,from);WR<V3>(gRayBuf+0x220,to);
    WR<BYTE>(gRayBuf+0x600,0);WR<BYTE>(gRayBuf+0x604,0);
    for(int i=0;i<0x100;i+=8)WR<uint64_t>(gRayBuf+0x300+i,0);
    HANDLE th=CreateRemoteThread(gH,nullptr,0,(LPTHREAD_START_ROUTINE)gRayBuf,nullptr,0,nullptr);
    if(!th){
        if(++gRayFail>=3&&gRayOk){gRayOk=false;Log(L_WARN,"Raycast-Thread scheitert, Sichtpruefung aus");}
        return true;
    }
    DWORD t0=GetTickCount();
    while(RD<BYTE>(gRayBuf+0x600)==0&&GetTickCount()-t0<40)Sleep(0);
    CloseHandle(th);
    if(RD<BYTE>(gRayBuf+0x600)==0){
        if(++gRayFail>=5&&gRayOk){gRayOk=false;Log(L_WARN,"Raycast antwortet nicht, Sichtpruefung aus");}
        return true;
    }
    gRayFail=0;
    V3 a=RD<V3>(gRayBuf+0x300),b=RD<V3>(gRayBuf+0x310);
    if(Len(a)<1.f&&Len(b)<1.f)return true;
    return minf(Dst(a,to),Dst(b,to))<tol;
}

// ---------------- Weltgedaechtnis ----------------
struct Mem{V3 p,v;DWORD seen;float conf;};
std::map<uptr,Mem>gMem;
void AgeMem(){
    DWORD n=GetTickCount();
    for(auto it=gMem.begin();it!=gMem.end();){
        float s=(n-it->second.seen)/1000.f;
        if(s>8.f){it=gMem.erase(it);continue;}
        it->second.conf=1.f-s/8.f;++it;
    }
}

// ---------------- Ziel ----------------
struct Cand{uptr cp,sol;V3 pos;float ang,dist,score;bool vis;};
struct VisC{DWORD t;bool ok;};
Cand gC[32];uptr gLocked=0;DWORD gSwitch=0,gKill=0;
int gEngage=0;bool gSkip=false;float gVarFov=1.f,gVarSm=1.f;int gVarNoAim=5;
struct Hum{uptr t=0;DWORD acq=0;int bone=8;};Hum gHum;
std::map<uptr,VisC>gVisCache;

void RollVar(){
    gVarFov=0.88f+Rnd()*0.25f;gVarSm=0.9f+Rnd()*0.3f;
    gVarNoAim=3+(int)(Rnd()*5);
    gSkip=Rnd()*100<gVarNoAim;
}
int PickBone(){
    if(cfg.boneSel==1)return 8;
    if(cfg.boneSel==2)return 7;
    if(cfg.boneSel==3)return 2;
    int hp=(cfg.warmup&&Warmup())?std::min(cfg.headPct,34):cfg.headPct;
    if(gSuspend)hp=std::min(hp,26);
    int r=rand()%100;
    if(r<(int)(hp*gVarFov))return 8;
    if(r<(int)(hp*gVarFov+45))return 7;
    return 2;
}
// A2: Bedrohung aus Blickachse, Zeit bis zum Kill, Klassenwichtung, Nachladezustand
inline float Threat(const Cand&c,const Ctx&ctx){
    V3 a=RD<V3>(c.sol+O.SE_Ang);
    float cy=cosf(a.y),sy=sinf(a.y);
    V3 dir{sinf(a.x)*cy,-sy,cosf(a.x)*cy};
    V3 toUs{ctx.eye.x-c.pos.x,ctx.eye.y-c.pos.y,ctx.eye.z-c.pos.z};
    float l=maxf(Len(toUs),0.001f);
    toUs={toUs.x/l,toUs.y/l,toUs.z/l};
    float dot=dir.x*toUs.x+dir.y*toUs.y+dir.z*toUs.z;
    float t=0.f;
    if(dot>0.90f)t-=38.f;        // zielt auf uns
    else if(dot>0.70f)t-=14.f;
    else if(dot<0.f)t+=12.f;     // schaut weg
    float spd=520.f;
    int cls=WeaponClassOf(c.sol);
    if(cls==1)spd=380.f;else if(cls==3)spd=750.f;
    float ttk=c.dist/spd;        // grobe Zeit bis zum Schuss
    t+=ttk*40.f;
    if(cls==3&&c.dist>120.f)t-=20.f;
    uptr sw=RD<uptr>(c.sol+O.SE_Wep);
    if(VObj(sw)){
        uptr wp=RD<uptr>(sw+O.SW_Wep);
        if(VObj(wp)){int am=RD<int>(wp+O.WE_Ammo);if(am==0)t+=18.f;}
    }
    return t;
}
inline float Score(const Cand&c,const Ctx&ctx){
    float s=c.ang+c.dist*0.15f;
    if(c.dist<60.f)s-=25.f;
    if(!c.vis)s+=18.f;
    if(c.sol==gLocked)s*=0.72f;
    if(cfg.threat)s+=Threat(c,ctx);
    return s;
}
bool MaySwitch(DWORD n){return n-gKill>=300&&n-gSwitch>=200;}

int Build(const Ctx&c,int sw,int sh){
    POINT ctr{gSw/2,gSh/2};float fov=cfg.fov*gVarFov;int n=0;
    gVisOk=0;gVisAll=0;
    for(int i=0;i<64&&n<32;++i){
        uptr cp=RD<uptr>(c.pm+O.PM_Players+i*8);if(!VObj(cp))continue;
        uptr sp=RD<uptr>(cp+O.CP_SP);if(!VObj(sp))continue;
        if(cfg.team&&RD<int>(sp+O.SP_Team)==c.team)continue;
        if(cfg.spawnF&&RD<BYTE>(cp+O.CP_Spawn))continue;
        if(cfg.skipVeh&&VObj(RD<uptr>(cp+O.CP_Ctl)))continue;
        uptr s=RD<uptr>(sp+O.SP_Soldier);if(!VObj(s))continue;
        uptr hc=RD<uptr>(s+O.SE_HP);if(!VObj(hc)||RD<float>(hc+O.HC_HP)<=0.f)continue;
        V3 p=Bone(s,gHum.bone);float d=Dst(c.eye,p);if(d>cfg.maxDist)continue;
        POINT sp2;if(!W2S(p,c.vp,gSw,gSh,sp2))continue;
        float a=sqrtf((float)(sp2.x-ctr.x)*(sp2.x-ctr.x)+(float)(sp2.y-ctr.y)*(sp2.y-ctr.y))/Zoom(c.vp);
        if(a>fov)continue;
        gC[n++]={cp,s,p,a,d,0.f,true};
    }
    if(cfg.vis&&n){
        std::sort(gC,gC+n,[](const Cand&a,const Cand&b){return a.ang<b.ang;});
        DWORD now=GetTickCount();int keep=0;
        for(int i=0;i<n&&i<12;++i){
            ++gVisAll;
            auto it=gVisCache.find(gC[i].sol);bool ok;
            if(it!=gVisCache.end()&&now-it->second.t<100){ok=it->second.ok;}
            else{
                ok=(RD<BYTE>(gC[i].cp+O.CP_Vis)==1);
                if(!ok){
                    float tol=cfg.rayTol*(cfg.losStrict?1.f:1.6f);
                    ok=RayVis(c.eye,Bone(gC[i].sol,7),tol);
                    if(!ok)ok=RayVis(c.eye,Bone(gC[i].sol,8),tol);
                }
                gVisCache[gC[i].sol]={now,ok};
            }
            if(ok){gC[keep]=gC[i];++gVisOk;++keep;}
        }
        n=keep;
        for(auto it=gVisCache.begin();it!=gVisCache.end();)
            if(now-it->second.t>1000)it=gVisCache.erase(it);else ++it;
    }
    for(int i=0;i<n;++i)gC[i].score=Score(gC[i],c);
    return n;
}
Cand*Pick(int n){
    if(!n)return nullptr;
    Cand*b=&gC[0];for(int i=1;i<n;++i)if(gC[i].score<b->score)b=&gC[i];
    Cand*cur=nullptr;for(int i=0;i<n;++i)if(gC[i].sol==gLocked)cur=&gC[i];
    DWORD now=GetTickCount();
    if(!cur){gLocked=b->sol;gSwitch=now;return b;}
    if(b!=cur&&b->score<cur->score*0.65f&&MaySwitch(now)){gLocked=b->sol;gSwitch=now;gEngage=0;return b;}
    return cur;
}

// ---------------- Feuer ----------------
struct Fire{bool held=false;int shots=0;DWORD rel=0;};Fire gFire;
bool PlayerFiring(){return (GetAsyncKeyState(VK_LBUTTON)&0x8000)!=0;}
void PressF(){
    INPUT i{};i.type=INPUT_MOUSE;i.mi.dwFlags=MOUSEEVENTF_LEFTDOWN;SendInput(1,&i,sizeof i);
    gFire.held=true;gFire.shots=0;++cfg.shots;
    gShotHead=(gHum.bone==8&&gLastPix<2.f);
}
void ReleaseF(){INPUT i{};i.type=INPUT_MOUSE;i.mi.dwFlags=MOUSEEVENTF_LEFTUP;SendInput(1,&i,sizeof i);gFire.held=false;gFire.rel=GetTickCount();}
int Burst(int cls){switch(cls){case 1:return 8;case 2:return 5;case 3:return 1;default:return 4;}}

// ---------------- Fahrzeug ----------------
bool gVehOk=true;DWORD gVehWarn=0;
bool IsAir(int t){return t>=100&&t<400;}
bool IsBoat(int t){return t>=400&&t<600;}
bool IsGadget(int t){return t>=600&&t<1400;}
// B3: Turmlayout je Typ, Vorzeichen und Nachlauf
struct Turret{float yawSign,pitchSign;bool lead;};
Turret TurretOf(int t){
    if(IsAir(t))return{1.f,-1.f,true};
    if(IsBoat(t))return{1.f,1.f,false};
    if(t>=0&&t<100)return{1.f,-1.f,false};
    return{1.f,-1.f,true};
}
void VehTick(const Ctx&c){
    if(!cfg.vehAim){if(gFire.held)ReleaseF();return;}
    uptr own=RD<uptr>(c.lp+O.CP_Ctl);if(!VObj(own))return;
    int ownType=RD<int>(own+O.CE_Type);
    Turret tur=TurretOf(ownType);
    bool air=cfg.vehAir&&IsAir(ownType);
    V3 opos=RD<V3>(own+O.CE_Tf+0x30);
    float yaw=RD<float>(own+O.CE_Ang),pit=RD<float>(own+O.CE_Ang+4);
    if(fabsf(yaw)>3.4f||fabsf(pit)>1.7f){
        if(gVehOk&&GetTickCount()-gVehWarn>5000){gVehOk=false;gVehWarn=GetTickCount();
            Log(L_WARN,"Turmwinkel unplausibel, Fahrzeug-Aim pausiert");}
        return;
    }
    gVehOk=true;
    Ball ownBall=ResolveBall(c.ls);
    float leadSpd=ownBall.ok?ownBall.spd:cfg.vehSpd;
    float dropK=air?0.f:1.f;
    if(cfg.vehRocket)leadSpd=cfg.rakSpd;
    bool lead=tur.lead&&gVehSuspect!=ownType;
    uptr best=0;V3 bp{};float ba=1e9f;int cnt=0;
    for(int i=0;i<64&&cnt<16;++i){
        uptr cp=RD<uptr>(c.pm+O.PM_Players+i*8);if(!VObj(cp))continue;++cnt;
        uptr sp=RD<uptr>(cp+O.CP_SP);if(!VObj(sp))continue;
        if(cfg.team&&RD<int>(sp+O.SP_Team)==c.team)continue;
        if(cfg.spawnF&&RD<BYTE>(cp+O.CP_Spawn))continue;
        uptr ctl=RD<uptr>(cp+O.CP_Ctl);V3 p{};
        if(VObj(ctl)){
            if(RD<float>(ctl+O.CE_HP)<=0.f)continue;
            int et=RD<int>(ctl+O.CE_Type);
            if(IsAir(et)&&!cfg.vehAir)continue;
            if(IsBoat(et)&&!cfg.vehBoat)continue;
            p=RD<V3>(ctl+O.CE_Tf+0x30);p.y+=0.6f;
        }else{
            if(!cfg.vehInf)continue;
            uptr s=RD<uptr>(sp+O.SP_Soldier);if(!VObj(s))continue;
            p=Bone(s,7);
        }
        float d=Dst(opos,p);if(d<1.f||d>cfg.maxDist*2.5f)continue;
        V3 dv{p.x-opos.x,p.y-opos.y,p.z-opos.z};float l=Len(dv);if(l<1.f)continue;
        float a=sqrtf(Wrap(atan2f(dv.x,dv.z)-yaw)*Wrap(atan2f(dv.x,dv.z)-yaw)
            +(-asinf(dv.y/l)-pit)*(-asinf(dv.y/l)-pit))*57.2958f;
        if(a>cfg.vehFov)continue;
        if(lead){
            auto it=gMem.find(cp);
            if(it!=gMem.end()){
                float dt=(GetTickCount()-it->second.seen)/1000.f;
                if(dt>0.02f&&dt<1.5f){
                    V3 v{(p.x-it->second.p.x)/dt,(p.y-it->second.p.y)/dt,(p.z-it->second.p.z)/dt};
                    if(Len(v)<70.f){
                        float tt=d/maxf(leadSpd,1.f);
                        V3 q{p.x+v.x*tt,p.y+v.y*tt+0.5f*9.81f*dropK*tt*tt,p.z+v.z*tt};
                        V3 dq{q.x-opos.x,q.y-opos.y,q.z-opos.z};float lq=Len(dq);
                        if(lq>1.f){
                            float dyq=Wrap(atan2f(dq.x,dq.z)-yaw),dpq=-asinf(dq.y/lq)-pit;
                            float a2=sqrtf(dyq*dyq+dpq*dpq)*57.2958f;
                            if(a2<ba){ba=a2;best=cp;bp=q;continue;}
                        }
                    }
                }
            }
        }
        if(a<ba){ba=a;best=cp;bp=p;}
    }
    if(best)gMem[best]={bp,V3{},GetTickCount(),1.f};
    if(!best){if(gFire.held)ReleaseF();return;}
    static DWORD last=0;DWORD n=GetTickCount();
    float dt=(n-last)/1000.f;last=n;if(dt<=0.f||dt>0.2f)dt=0.016f;
    V3 dv{bp.x-opos.x,bp.y-opos.y,bp.z-opos.z};float l=Len(dv);if(l<1.f)return;
    float cy=RD<float>(own+O.CE_Ang),cpit=RD<float>(own+O.CE_Ang+4);
    float dy=Wrap(atan2f(dv.x,dv.z)-cy)*tur.yawSign+(Rnd()-0.5f)*0.35f;
    float dp=((-asinf(dv.y/l))-cpit)*tur.pitchSign+(Rnd()-0.5f)*0.35f;
    float rate=air?cfg.vehAirRate:cfg.vehRate;
    float ms=rate*dt*0.0174533f;
    dy=std::clamp(dy,-ms,ms);dp=std::clamp(dp,-ms,ms);
    WR<float>(own+O.CE_Ang,cy+dy);WR<float>(own+O.CE_Ang+4,cpit+dp);
    // Gegenprobe: dreht der Turm gegen den Befehl, Typ als verdaechtig merken
    static float prevYaw=0,lastCmd=0;static int contra=0;
    float meas=RD<float>(own+O.CE_Ang);
    if(fabsf(meas-prevYaw)>1e-4f&&fabsf(lastCmd)>1e-4f){
        if((meas-prevYaw)*lastCmd<0.f)++contra;else contra=0;
    }
    prevYaw=meas;lastCmd=dy;
    if(contra>=3&&gVehSuspect!=ownType){
        contra=0;gVehSuspect=ownType;
        FILE*f=nullptr;if(!fopen_s(&f,"bf_vehsus.txt","a")){fprintf(f,"Typ %d verdreht, Vorhalt aus\n",ownType);fclose(f);}
        Log(L_WARN,"Turmlayout Typ %d verdreht, Vorhalt aus",ownType);
    }
    if(cfg.fireMode==2){if(ba<2.5f){if(!gFire.held)PressF();}else if(gFire.held)ReleaseF();}
    else if(gFire.held)ReleaseF();
}

// ---------------- Angle ----------------
void AimAngles(uptr e,V3 from,V3 to,float blend,float maxDeg){
    V3 d{to.x-from.x,to.y-from.y,to.z-from.z};float l=maxf(Len(d),0.001f);
    float wy=atan2f(d.x,d.z),wp=-asinf(d.y/l);
    float cy=RD<float>(e+O.SE_Ang),cp=RD<float>(e+O.SE_Ang+4);
    if(fabsf(cy)>3.3f||fabsf(cp)>1.7f){
        static int bad=0;
        if(++bad>10&&gAngleOk){gAngleOk=false;Log(L_WARN,"Winkel unplausibel, Mauspfad aktiv");}
        return;
    }
    float dy=Wrap(wy-cy),dp=wp-cp,ms=maxDeg*0.0174533f;
    dy=std::clamp(dy*blend,-ms,ms);dp=std::clamp(dp*blend,-ms,ms);
    WR<float>(e+O.SE_Ang,cy+dy);WR<float>(e+O.SE_Ang+4,cp+dp);
}
void AimMouse(float dx,float dy,float zoom){
    INPUT i{};i.type=INPUT_MOUSE;i.mi.dwFlags=MOUSEEVENTF_MOVE;
    i.mi.dx=(LONG)(dx/maxf(cfg.smooth*zoom,1.f)*0.55f);
    i.mi.dy=(LONG)(dy/maxf(cfg.smooth*zoom,1.f)*0.55f);
    if(i.mi.dx||i.mi.dy)SendInput(1,&i,sizeof i);
}

// ---------------- Metriken ----------------
DWORD gPoll=0;
void PollKills(uptr lp){
    DWORD n=GetTickCount();if(n-gPoll<500)return;gPoll=n;
    static int prev=0;int k=RD<int>(lp+O.CP_Kills);
    if(k>prev){int d=k-prev;cfg.kills+=d;if(gShotHead)cfg.hs+=d;gShotHead=false;
        gKill=n;if(cfg.hitSnd)Beep(1200,30);}
    prev=k;
}
float HsR(){return cfg.kills?100.f*cfg.hs/cfg.kills:0.f;}
float Kpm(){return (gStarted&&GetTickCount()>gStarted)?cfg.kills/((GetTickCount()-gStarted)/60000.f+0.01f):0.f;}

void PollSpec(const Ctx&c){
    int n=0,ns=0;
    for(int i=0;i<64;++i){
        uptr cp=RD<uptr>(c.pm+O.PM_Players+i*8);if(!VObj(cp))continue;
        uptr sp=RD<uptr>(cp+O.CP_SP);if(!VObj(sp))continue;
        if(RD<int>(sp+O.SP_Team)!=0)continue;
        bool has=VObj(RD<uptr>(sp+O.SP_Soldier));
        if(has)++ns;
        else{
            if(n<3){
                char nm[24];
                if(ReadName(cp,nm,24))strcpy_s(gSpecName[n],nm);
                else strcpy_s(gSpecName[n],"Spectator");
            }
            ++n;
        }
    }
    if(n>gSpec||ns>0)gSpecSeen=GetTickCount();
    gSpec=n;gSpecNames=n>3?3:n;
    // B6: jeder Team-0-Posten zaehlt, auch mit Soldatenmodell
    bool on=(n>0||ns>0);
    if(on&&!gSpecOnUs)gSpecOnUsAt=GetTickCount();
    gSpecOnUs=on;
    gSpecSoldier=ns;
}

// ---------------- Zeichnen ----------------
HFONT gFont=nullptr;int gFontSize=0;
HFONT PickFont(HDC dc){
    if(gFont&&gFontSize==cfg.ovFont)return gFont;
    if(gFont)DeleteObject(gFont);
    gFont=CreateFontA(cfg.ovFont,0,0,0,FW_SEMIBOLD,0,0,0,DEFAULT_CHARSET,
        OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH,"Consolas");
    gFontSize=cfg.ovFont;
    return gFont;
}
COLORREF ClassColor(int cls){
    switch(cls){
    case 1:return RGB(235,205,70);
    case 3:return RGB(255,95,95);
    case 2:return RGB(95,225,125);
    default:return RGB(200,200,200);
    }
}
// A4: Reichweitenband je Klasse
float ClsRange(int cls){switch(cls){case 1:return 40.f;case 3:return 400.f;case 2:return 130.f;default:return 100.f;}}
void Corners(HDC dc,int l,int t,int r,int b){
    int len=maxf(4.f,minf((r-l)*0.25f,14.f));
    MoveToEx(dc,l,t,nullptr);LineTo(dc,l+len,t);
    MoveToEx(dc,l,t,nullptr);LineTo(dc,l,t+len);
    MoveToEx(dc,r,t,nullptr);LineTo(dc,r-len,t);
    MoveToEx(dc,r,t,nullptr);LineTo(dc,r,t+len);
    MoveToEx(dc,l,b,nullptr);LineTo(dc,l+len,b);
    MoveToEx(dc,l,b,nullptr);LineTo(dc,l,b-len);
    MoveToEx(dc,r,b,nullptr);LineTo(dc,r-len,b);
    MoveToEx(dc,r,b,nullptr);LineTo(dc,r,b-len);
}
void Arrow(HDC dc,int x,int y,float ang){
    const int L=14;
    int tx=x+(int)(cosf(ang)*L),ty=y+(int)(sinf(ang)*L);
    int lx=x+(int)(cosf(ang+2.5f)*L*0.7f),ly=y+(int)(sinf(ang+2.5f)*L*0.7f);
    int rx=x+(int)(cosf(ang-2.5f)*L*0.7f),ry=y+(int)(sinf(ang-2.5f)*L*0.7f);
    POINT p[3]={{tx,ty},{lx,ly},{rx,ry}};
    Polygon(dc,p,3);
}
// A5: Geist eines zuletzt gesehenen Ziels
void DrawGhost(HDC dc,const Mem&m,int ox,int oy,const Ctx&c){
    POINT q;if(!W2S(m.p,c.vp,gSw,gSh,q))return;
    q.x+=ox;q.y+=oy;
    int a=(int)(70+150*m.conf);
    POINT d[4]={{q.x,q.y-6},{q.x+5,q.y},{q.x,q.y+6},{q.x-5,q.y}};
    HPEN pen=CreatePen(PS_SOLID,1,RGB(110,110,a>200?200:a));
    HGDIOBJ op=SelectObject(dc,pen);
    SelectObject(dc,GetStockObject(NULL_BRUSH));
    Polygon(dc,d,4);
    SelectObject(dc,op);DeleteObject(pen);
    char t[12];sprintf_s(t,"%.0fs",m.conf*8.f);
    SetTextColor(dc,RGB(120,120,150));TextOutA(dc,q.x+7,q.y-6,t,(int)strlen(t));
}
void DrawOverlay(HDC dc){
    Ctx c;if(!gReady||!Fetch(c))return;
    int ox=cfg.ovX,oy=cfg.ovY;
    HGDIOBJ of=SelectObject(dc,PickFont(dc));
    AgeMem();PollKills(c.lp);PollSpec(c);
    if(cfg.esp){
        struct EspIt{uptr cp,s;float d,hp,mx;int cls;bool vis;};
        EspIt it[64];int n=0;
        for(int i=0;i<64;++i){
            uptr cp=RD<uptr>(c.pm+O.PM_Players+i*8);if(!VObj(cp))continue;
            uptr sp=RD<uptr>(cp+O.CP_SP);if(!VObj(sp))continue;
            bool same=(RD<int>(sp+O.SP_Team)==c.team);
            if(same&&!(cfg.team&&cfg.espTeam))continue;
            uptr s=RD<uptr>(sp+O.SP_Soldier);if(!VObj(s))continue;
            uptr hc=RD<uptr>(s+O.SE_HP);if(!VObj(hc))continue;
            float hp=RD<float>(hc+O.HC_HP),mx=RD<float>(hc+O.HC_Max);
            if(hp<=0.f||mx<=0.f)continue;
            V3 ft=Feet(s);float d=Dst(c.eye,ft);if(d>cfg.maxDist)continue;
            int cls=same?0:WeaponClassOf(s);
            bool vis=(RD<BYTE>(cp+O.CP_Vis)==1);
            if(cfg.cham)ChamApply(s,same?1:cls,!vis);
            it[n++]={cp,s,d,hp,mx,cls,vis};
        }
        std::sort(it,it+n,[](const EspIt&a,const EspIt&b){return a.d<b.d;});
        for(int q=0;q<n&&q<24;++q){
            uptr cp=it[q].cp,s=it[q].s;float d=it[q].d,hp=it[q].hp,mx=it[q].mx;int cls=it[q].cls;
            bool same=(cls==0);
            V3 hd=Bone(s,8),ft=Feet(s);
            POINT a,b;bool onA=W2S(hd,c.vp,gSw,gSh,a),onB=W2S(ft,c.vp,gSw,gSh,b);
            if(!onA||!onB){
                if(cfg.arrows){
                    POINT ctr{gSw/2,gSh/2};POINT t2=onA?a:b;
                    float ang=atan2f((float)(t2.y-ctr.y),(float)(t2.x-ctr.x));
                    int ax=ctr.x,ay=ctr.y;
                    if(onA){ax=a.x;ay=a.y;}else{ax=b.x;ay=b.y;}
                    ax=std::clamp(ax,40,gSw-40);ay=std::clamp(ay,40,gSh-40);
                    HPEN pen=CreatePen(PS_SOLID,2,ClassColor(2));HGDIOBJ op=SelectObject(dc,pen);
                    HBRUSH br=CreateSolidBrush(ClassColor(2));HGDIOBJ ob=SelectObject(dc,br);
                    Arrow(dc,ax+ox,ay+oy,ang);
                    SelectObject(dc,ob);SelectObject(dc,op);DeleteObject(pen);DeleteObject(br);
                }
                continue;
            }
            a.x+=ox;a.y+=oy;b.x+=ox;b.y+=oy;
            int h=b.y-a.y;if(h<4)continue;
            float sc=cfg.espScale?std::clamp(Zoom(c.vp),0.6f,3.f):1.f;
            int w=(int)(h*0.3f*sc);h=(int)(h*sc);
            COLORREF col=same?RGB(90,160,255):ClassColor(cls);
            if(!same&&hp/mx<0.34f)col=RGB(255,150,60);
            HPEN pen=CreatePen(PS_SOLID,1,col);HGDIOBJ op=SelectObject(dc,pen);
            if(cfg.boxStyle==0){
                SelectObject(dc,GetStockObject(NULL_BRUSH));Corners(dc,a.x-w,a.y,a.x+w,b.y);
            }else if(cfg.boxStyle==1){
                HBRUSH br=CreateSolidBrush(RGB(20,26,22));HGDIOBJ ob=SelectObject(dc,br);
                Rectangle(dc,a.x-w,a.y,a.x+w,b.y);SelectObject(dc,ob);DeleteObject(br);
            }else{
                SelectObject(dc,GetStockObject(NULL_BRUSH));
                Rectangle(dc,a.x-w,a.y,a.x+w,b.y);
            }
            SelectObject(dc,op);DeleteObject(pen);
            if(cfg.espSkel){
                V3 nb[4]={Bone(s,8),Bone(s,7),Bone(s,2),Bone(s,1)};
                HPEN sp2=CreatePen(PS_SOLID,1,RGB(230,230,230));HGDIOBJ op2=SelectObject(dc,sp2);
                int prev=-1;
                for(int k=0;k<4;++k){
                    if(Dst(nb[k],ft)>2.4f)continue;
                    POINT q2;if(!W2S(nb[k],c.vp,gSw,gSh,q2)){prev=-1;continue;}
                    q2.x+=ox;q2.y+=oy;
                    if(prev>=0){POINT r0;if(W2S(nb[prev],c.vp,gSw,gSh,r0)){r0.x+=ox;r0.y+=oy;
                        MoveToEx(dc,r0.x,r0.y,nullptr);LineTo(dc,q2.x,q2.y);}}
                    prev=k;
                }
                SelectObject(dc,op2);DeleteObject(sp2);
            }
            char t[48];t[0]=0;
            if(cfg.espName){
                char nm[24];if(ReadName(cp,nm,24))sprintf_s(t,"%s",nm);
            }
            if(cfg.espIcon){
                char ic[8];sprintf_s(ic,"%s",ClsTag(cls));
                size_t n2=strlen(t);
                if(n2<40)sprintf_s(t+n2,48-n2," %s",ic);
            }
            if(t[0]){SetTextColor(dc,col);TextOutA(dc,a.x-w,a.y-cfg.ovFont-2,t,(int)strlen(t));}
            char ds[32];sprintf_s(ds,"%dm",(int)d);
            SetTextColor(dc,RGB(210,210,210));TextOutA(dc,a.x-w,b.y+2,ds,(int)strlen(ds));
            // A4: Reichweitenband, gruen solange in Reichweite, rot darueber
            if(cfg.espIcon){
                float rg=ClsRange(cls);
                int bw=(int)std::clamp(28.f*(d/rg),4.f,28.f);
                RECT brc{a.x-w,b.y+2+cfg.ovFont+1,a.x-w+bw,b.y+4+cfg.ovFont+1};
                HBRUSH bb=CreateSolidBrush(d>rg?RGB(200,80,80):RGB(110,190,120));
                FillRect(dc,&brc,bb);DeleteObject(bb);
            }
            if(cfg.espHpNum){char hs[16];sprintf_s(hs,"%.0f",hp);
                SetTextColor(dc,RGB(240,120,120));TextOutA(dc,a.x+w+4,b.y-cfg.ovFont,hs,(int)strlen(hs));}
            int bh=(int)(h*(hp/mx));RECT rb{a.x-w-5,b.y-bh,a.x-w-2,b.y};
            HBRUSH hb=CreateSolidBrush(hp/mx<0.34f?RGB(255,150,60):RGB(230,60,60));FillRect(dc,&rb,hb);DeleteObject(hb);
            gMem[s]={hd,RD<V3>(s+O.SE_Vel),GetTickCount(),1.f};
        }
    }
    // A1: Gadgets und Minen, nur scharfe mit Radiuskreis
    if(cfg.gadget){
        for(int i=0;i<64;++i){
            uptr cp=RD<uptr>(c.pm+O.PM_Players+i*8);if(!VObj(cp))continue;
            uptr ctl=RD<uptr>(cp+O.CP_Ctl);if(!VObj(ctl))continue;
            int et=RD<int>(ctl+O.CE_Type);
            if(!IsGadget(et))continue;
            uptr sp=RD<uptr>(cp+O.CP_SP);if(!VObj(sp))continue;
            if(cfg.team&&RD<int>(sp+O.SP_Team)==c.team)continue;
            float hp=RD<float>(ctl+O.CE_HP);
            V3 p=RD<V3>(ctl+O.CE_Tf+0x30);
            POINT q;if(!W2S(p,c.vp,gSw,gSh,q))continue;
            q.x+=ox;q.y+=oy;
            bool armed=hp>0.f;
            COLORREF col=armed?RGB(255,120,80):RGB(130,130,130);
            HPEN pen=CreatePen(PS_SOLID,1,col);HGDIOBJ op=SelectObject(dc,pen);
            SelectObject(dc,GetStockObject(NULL_BRUSH));
            if(armed){
                POINT a2,b2;
                if(W2S({p.x-6.f,p.y,p.z},c.vp,gSw,gSh,a2)&&W2S({p.x+6.f,p.y,p.z},c.vp,gSw,gSh,b2)){
                    a2.x+=ox;a2.y+=oy;b2.x+=ox;b2.y+=oy;
                    int rr=(b2.x-a2.x)/2;
                    if(rr>3&&rr<400)Ellipse(dc,q.x-rr,q.y-rr/3,q.x+rr,q.y+rr/3);
                }
            }
            Rectangle(dc,q.x-5,q.y-3,q.x+5,q.y+3);
            char t[24];sprintf_s(t,armed?"G%d":"G%d aus",et);
            SetTextColor(dc,col);TextOutA(dc,q.x-16,q.y-14,t,(int)strlen(t));
            SelectObject(dc,op);DeleteObject(pen);
        }
    }
    // A5: Geister aus dem Gedaechtnis, nur wo kein frisches Ziel steht
    if(cfg.ghost){
        DWORD nw=GetTickCount();
        for(auto&kv:gMem){
            if(nw-kv.second.seen<120)continue;
            if(kv.second.conf<=0.02f)continue;
            DrawGhost(dc,kv.second,ox,oy,c);
        }
    }
    if(cfg.worldEsp||cfg.vehEsp){
        for(int i=0;i<64;++i){
            uptr cp=RD<uptr>(c.pm+O.PM_Players+i*8);if(!VObj(cp))continue;
            uptr ctl=RD<uptr>(cp+O.CP_Ctl);if(!VObj(ctl))continue;
            if(cfg.team&&RD<int>(RD<uptr>(cp+O.CP_SP)+O.SP_Team)==c.team)continue;
            V3 p=RD<V3>(ctl+O.CE_Tf+0x30);POINT s2;
            if(!W2S(p,c.vp,gSw,gSh,s2))continue;
            s2.x+=ox;s2.y+=oy;
            float hp=RD<float>(ctl+O.CE_HP);
            int et=RD<int>(ctl+O.CE_Type);
            if(IsGadget(et))continue;
            COLORREF col=hp<=0.f?RGB(140,140,140):(hp<35.f?RGB(255,140,60):RGB(255,170,60));
            HPEN pen=CreatePen(PS_SOLID,cfg.vehEsp?2:1,col);HGDIOBJ op=SelectObject(dc,pen);
            HGDIOBJ ob=SelectObject(dc,GetStockObject(NULL_BRUSH));
            if(cfg.vehEsp){
                int w2=18,h2=10;
                Corners(dc,s2.x-w2,s2.y-h2,s2.x+w2,s2.y+h2);
                if(hp>0.f&&hp<=100.f){
                    int bh=(int)(20.f*minf(hp/100.f,1.f));
                    RECT rb{s2.x-w2-5,s2.y+h2-bh,s2.x-w2-2,s2.y+h2};
                    HBRUSH hb=CreateSolidBrush(RGB(230,60,60));FillRect(dc,&rb,hb);DeleteObject(hb);
                }
                if(et>0&&et<600){char tt[16];sprintf_s(tt,"T%d",et);
                    SetTextColor(dc,RGB(255,190,120));TextOutA(dc,s2.x-w2,s2.y-h2-cfg.ovFont-1,tt,(int)strlen(tt));}
            }else{
                Rectangle(dc,s2.x-10,s2.y-6,s2.x+10,s2.y+6);
            }
            SelectObject(dc,ob);SelectObject(dc,op);DeleteObject(pen);
        }
    }
    if(cfg.radar){
        int cx=gSw-130+ox,cy=gSh-130+oy,R=90;
        HBRUSH b1=CreateSolidBrush(RGB(12,14,16));HGDIOBJ ob=SelectObject(dc,b1);
        HGDIOBJ op=SelectObject(dc,GetStockObject(NULL_PEN));
        Ellipse(dc,cx-R,cy-R,cx+R,cy+R);SelectObject(dc,ob);DeleteObject(b1);
        SelectObject(dc,GetStockObject(WHITE_PEN));Ellipse(dc,cx-R,cy-R,cx+R,cy+R);
        if(cfg.radarRings){
            SelectObject(dc,GetStockObject(DC_PEN));SetDCPenColor(dc,RGB(60,70,80));
            Ellipse(dc,cx-R*2/3,cy-R*2/3,cx+R*2/3,cy+R*2/3);
            Ellipse(dc,cx-R/3,cy-R/3,cx+R/3,cy+R/3);
            MoveToEx(dc,cx-R,cy,nullptr);LineTo(dc,cx+R,cy);
            MoveToEx(dc,cx,cy-R,nullptr);LineTo(dc,cx,cy+R);
        }
        HBRUSH red=CreateSolidBrush(RGB(240,70,70));SelectObject(dc,red);
        HBRUSH blue=CreateSolidBrush(RGB(90,160,255));
        float yaw=RD<float>(c.ls+O.SE_Ang),cs=cosf(-yaw),sn=sinf(-yaw);
        float k=R/cfg.radarRange*cfg.radarZoom;
        for(int i=0;i<64;++i){
            uptr cp=RD<uptr>(c.pm+O.PM_Players+i*8);if(!VObj(cp))continue;
            uptr sp=RD<uptr>(cp+O.CP_SP);if(!VObj(sp))continue;
            bool same=(RD<int>(sp+O.SP_Team)==c.team);
            if(same&&!cfg.espTeam)continue;
            uptr ctl=RD<uptr>(cp+O.CP_Ctl);
            bool veh=VObj(ctl);
            int vt=veh?RD<int>(ctl+O.CE_Type):0;
            bool air=veh&&IsAir(vt),boat=veh&&IsBoat(vt);
            if(air&&!cfg.radarAir)continue;
            if(boat&&!cfg.vehBoat)continue;
            uptr s=RD<uptr>(sp+O.SP_Soldier);if(!VObj(s))continue;
            V3 p=Feet(s);float dx=p.x-c.eye.x,dz=p.z-c.eye.z,dd=sqrtf(dx*dx+dz*dz);
            if(dd>cfg.radarRange)continue;
            float rx=dx*cs-dz*sn,rz=dx*sn+dz*cs;
            int px=(int)(cx+rx*k),py=(int)(cy-rz*k);
            if(hypotf((float)(px-cx),(float)(py-cy))>R-2)continue;
            SelectObject(dc,same?blue:red);
            if(air)Rectangle(dc,px-3,py-3,px+3,py+3);
            else if(boat)Rectangle(dc,px-4,py-1,px+4,py+1);
            else Ellipse(dc,px-3,py-3,px+3,py+3);
            // A6: Hoehenleiter statt Dreieck
            if(cfg.radarHeight){
                float dy=p.y-c.eye.y;
                if(fabsf(dy)<0.5f){
                    MoveToEx(dc,px-2,py,nullptr);LineTo(dc,px+2,py);
                }else{
                    int cnt=(int)(fabsf(dy)/4.f)+1;if(cnt>3)cnt=3;
                    for(int t2=0;t2<cnt;++t2){
                        int yy=(dy>0)?py-5-t2*3:py+5+t2*3;
                        MoveToEx(dc,px-2,yy,nullptr);LineTo(dc,px+2,yy);
                    }
                }
            }
        }
        DeleteObject(red);DeleteObject(blue);
        SelectObject(dc,GetStockObject(NULL_BRUSH));
    }
    if(cfg.self){
        float fat=Fatigue();
        char b[160];sprintf_s(b,"AIM %s  %s  FOV %.0f  SM %.1f  HS %.0f%%",
            cfg.aimMode==0?"AUS":cfg.aimMode==1?"KOPF":"MIX",
            cfg.writeMode?(gAngleOk?"WINKEL":"MAUS(F)") :"MAUS",cfg.fov,cfg.smooth,HsR());
        SetTextColor(dc,gPanic?RGB(255,200,60):RGB(120,220,140));
        TextOutA(dc,20+ox,20+oy,b,(int)strlen(b));
        if(gPanic)TextOutA(dc,20+ox,40+oy,"PANIC",5);
        else if(gSpec>0||gSpecSoldier>0){
            char s[96];sprintf_s(s,"SPEC %d",gSpec+gSpecSoldier);
            SetTextColor(dc,RGB(255,190,60));TextOutA(dc,20+ox,40+oy,s,(int)strlen(s));
            for(int i=0;i<gSpecNames;++i)TextOutA(dc,20+ox,58+oy+i*16,gSpecName[i],(int)strlen(gSpecName[i]));
        }
        int yy=(gSpec>0||gSpecSoldier>0)?58+gSpecNames*16:60;
        if(gSpecOnUs&&GetTickCount()-gSpecOnUsAt<3000){SetTextColor(dc,RGB(255,120,120));TextOutA(dc,20+ox,yy+oy,"SPEC AUF DIR",12);yy+=20;}
        if(gSuspend){SetTextColor(dc,RGB(255,170,80));TextOutA(dc,20+ox,yy+oy,"SUSPEND",7);yy+=20;}
        if(gGovHold){SetTextColor(dc,RGB(200,180,255));TextOutA(dc,20+ox,yy+oy,"KOPF FEST",9);yy+=20;}
        if(gWrBad){SetTextColor(dc,RGB(255,150,90));TextOutA(dc,20+ox,yy+oy,gWrBad==3?"WR VERDACHT":"WR TEIL",(int)strlen(gWrBad==3?"WR VERDACHT":"WR TEIL"));yy+=20;}
        if(cfg.trig){SetTextColor(dc,RGB(255,210,90));TextOutA(dc,20+ox,yy+oy,"TRIG",4);yy+=20;}
        if(!gAmmoOk){SetTextColor(dc,RGB(255,140,60));TextOutA(dc,20+ox,yy+oy,"NACHLADEN",9);yy+=20;}
        if(cfg.kpm){char s[48];sprintf_s(s,"KPM %.1f",Kpm());
            SetTextColor(dc,RGB(160,220,255));TextOutA(dc,20+ox,yy+oy,s,(int)strlen(s));yy+=20;}
        if(cfg.visTol){char s[48];sprintf_s(s,"VIS %d/%d  TOL %.1f",gVisOk,gVisAll,cfg.rayTol);
            SetTextColor(dc,RGB(150,200,255));TextOutA(dc,20+ox,yy+oy,s,(int)strlen(s));yy+=20;}
        if(fat>0.02f){char s[32];sprintf_s(s,"MUEDE %.0f%%",fat*100.f);
            SetTextColor(dc,RGB(200,170,255));TextOutA(dc,20+ox,yy+oy,s,(int)strlen(s));yy+=20;}
        if(Warmup()){SetTextColor(dc,RGB(160,160,220));TextOutA(dc,20+ox,yy+oy,"WARMUP",6);yy+=20;}
        if(InVehicle(c)){SetTextColor(dc,RGB(120,200,255));TextOutA(dc,20+ox,yy+oy,"VEH",3);yy+=20;}
        if(cfg.fly){SetTextColor(dc,RGB(180,255,180));TextOutA(dc,20+ox,yy+oy,"FLY",3);yy+=20;}
        if(gBuildChanged){SetTextColor(dc,RGB(255,120,120));TextOutA(dc,20+ox,yy+oy,"BUILD GEAENDERT",15);yy+=20;}
        if(cfg.cham){SetTextColor(dc,RGB(120,255,200));TextOutA(dc,20+ox,yy+oy,"CHAMS",5);yy+=20;}
        if(gDmgAuto){SetTextColor(dc,RGB(255,200,120));TextOutA(dc,20+ox,yy+oy,"DMG AUTO AUS",12);yy+=20;}
        if(cfg.dmgOn&&HsR()>45.f){SetTextColor(dc,RGB(255,170,110));TextOutA(dc,20+ox,yy+oy,"HS+DAMAGE",9);yy+=20;}
        if(cfg.rec){SetTextColor(dc,RGB(255,150,220));TextOutA(dc,20+ox,yy+oy,"REC",3);}
        if(gToast[0]&&GetTickCount()-gToastAt<4000){SetTextColor(dc,RGB(255,140,140));TextOutA(dc,20+ox,gSh-40+oy,gToast,(int)strlen(gToast));}
    }
    SelectObject(dc,of);
}

// ---------------- Collect ----------------
void DumpNode(FILE*f,const char*lbl,uptr a,size_t span){
    fprintf(f,"\n== %s @ %p\n",lbl,(void*)a);
    for(size_t i=0;i<span;i+=16){
        BYTE b[16]{};ReadProcessMemory(gH,(LPCVOID)(a+i),b,16,nullptr);
        fprintf(f,"%p  ",(void*)(a+i));
        for(int j=0;j<16;++j)fprintf(f,"%02X ",b[j]);
        fprintf(f,"| ");
        for(int j=0;j<16;j+=4){float v;memcpy(&v,b+j,4);fprintf(f,"%+.3f ",v);}
        fputc('\n',f);
    }
    for(size_t i=0;i+4<=span;i+=4){
        float v=RD<float>(a+i);
        if(v>0.85f&&v<1.15f)fprintf(f,"  FLOAT~1 %s+0x%zX=%.4f\n",lbl,i,v);
        else if(v>0.02f&&v<0.85f)fprintf(f,"  FLOAT_LO %s+0x%zX=%.4f\n",lbl,i,v);
    }
    for(size_t i=0;i+12<=span;i+=4){
        V3 v=RD<V3>(a+i);float m=Len(v);
        if(m>0.5f&&m<40.f)fprintf(f,"  VEC_SM %s+0x%zX=%.2f %.2f %.2f\n",lbl,i,v.x,v.y,v.z);
        else if(m>100.f&&m<20000.f)fprintf(f,"  VEC_POS %s+0x%zX=%.2f %.2f %.2f\n",lbl,i,v.x,v.y,v.z);
    }
    for(size_t i=0;i+8<=span;i+=4){
        float a1=RD<float>(a+i),b1=RD<float>(a+i+4);
        if(fabsf(a1)<3.2f&&fabsf(b1)<1.6f&&fabsf(a1)>0.05f)
            fprintf(f,"  ANGLE %s+0x%zX=%.4f %.4f\n",lbl,i,a1,b1);
    }
}
void DiffNode(FILE*f,const char*lbl,uptr a,size_t span){
    std::vector<BYTE>x(span),y(span);
    ReadProcessMemory(gH,(LPCVOID)a,x.data(),span,nullptr);Sleep(120);
    ReadProcessMemory(gH,(LPCVOID)a,y.data(),span,nullptr);
    int d=0;for(size_t i=0;i<span;++i)if(x[i]!=y[i])++d;
    fprintf(f,"DIFF %s: %.0f%% instabil\n",lbl,100.f*d/span);
}
int RunCollect(){
    if(!Attach()){Log(L_ERR,"attach fehlgeschlagen");return 1;}
    Log(L_INFO,"warte auf Gefecht");
    Ctx c{};DWORD t0=GetTickCount();
    while(GetTickCount()-t0<180000){
        if(Fetch(c)&&Len(RD<V3>(c.ls+O.SE_Vel))>0.5f)break;
        Sleep(500);
    }
    FILE*f=nullptr;if(fopen_s(&f,"bf_dump.txt","w"))return 2;
    fprintf(f,"base=%p size=0x%zX pid=%lu\n",(void*)gBase,gSize,gPid);
    DumpNode(f,"CGC",c.cgc,0x80);
    DumpNode(f,"PlayerMgr",c.pm,0x100);
    DumpNode(f,"LocalPlayer",c.lp,0x700);
    DumpNode(f,"LocalSoldier",c.ls,0x600);
    uptr sw=RD<uptr>(c.ls+O.SE_Wep);
    if(VObj(sw)){DumpNode(f,"ActiveWeapon",sw,0x600);
        uptr w=RD<uptr>(sw+O.SW_Wep);
        if(VObj(w)){DumpNode(f,"Weapon",w,0x400);}}
    uptr mt=RD<uptr>(c.ls+O.SE_Mat);
    if(VObj(mt))DumpNode(f,"Material",mt,0x200);
    uptr ctl=RD<uptr>(c.lp+O.CP_Ctl);
    if(VObj(ctl))DumpNode(f,"Controllable",ctl,0x300);
    DiffNode(f,"Transform",c.ls+O.SE_Tf,0x40);
    DiffNode(f,"Velocity",c.ls+O.SE_Vel,0x10);
    DiffNode(f,"Angles",c.ls+O.SE_Ang,0x10);
    fprintf(f,"\nHP=%.1f team=%d\n",RD<float>(RD<uptr>(c.ls+O.SE_HP)+O.HC_HP),c.team);
    fclose(f);Log(L_INFO,"Dump fertig: bf_dump.txt");
    return 0;
}

// ---------------- Kettensuche ----------------
bool HeapPtr(uptr p){
    if(p<0x10000||p>=0x7FFFFFFFFFFFULL)return false;
    if(p>=gBase&&p<gBase+gSize)return false;
    return true;
}
int RunScan(){
    if(!gH&&!Attach()){Log(L_ERR,"attach fehlgeschlagen");return 1;}
    uptr cgc=RD<uptr>(gCGC);
    FILE*f=nullptr;if(fopen_s(&f,"bf_scan.txt","w"))return 2;
    fprintf(f,"== Kettensuche 0.9.9 ==\nbase=%p size=0x%zX build=%08lX\n",(void*)gBase,gSize,gBuild);
    fprintf(f,"CGC=%p  Mustertreffer=%p\n\n",(void*)cgc,(void*)gSigHit);
    if(gSigHit){
        fprintf(f,"== Musterumfeld ==\n");
        for(int i=-0x10;i<0x20;++i)fprintf(f,"%02X ",RD<BYTE>(gSigHit+i));
        fprintf(f,"\n\n");
    }
    if(!Valid(cgc)){fprintf(f,"CGC ungueltig\n");fclose(f);return 2;}
    fprintf(f,"== Rohbild CGC 0x200 ==\n");
    for(size_t i=0;i<0x200;i+=16){
        fprintf(f,"%04zX  ",i);
        for(int j=0;j<16;++j)fprintf(f,"%02X ",RD<BYTE>(cgc+i+j));
        fputc('\n',f);
    }
    struct Hit{uptr at,q;int vt,spieler,erst;};
    Hit h[64];int nh=0;
    for(size_t off=0;off<0x2000;off+=8){
        uptr q=RD<uptr>(cgc+off);
        if(!HeapPtr(q))continue;
        uptr vt=RD<uptr>(q);
        int vtOk=(vt>=gBase&&vt<gBase+gSize)?1:0;
        int sp=0,erst=0;
        for(size_t j=0;j<0x1000;j+=8){
            uptr e=RD<uptr>(q+j);
            if(!HeapPtr(e)||e==q)continue;
            int t=RD<int>(e+0x13CC);
            if(t<0||t>4)continue;
            uptr so=RD<uptr>(e+0x14B0);
            if(!HeapPtr(so))continue;
            uptr hc=RD<uptr>(so+0x140);
            if(!HeapPtr(hc))continue;
            float hp=RD<float>(hc+0x20);
            if(!(hp>=0.f&&hp<=100.f))continue;
            ++sp;if(sp==1)erst=(int)j;
        }
        if((vtOk||sp>0)&&nh<64)h[nh++]={cgc+off,q,vtOk,sp,erst};
    }
    for(int i=0;i<nh;++i)for(int j=i+1;j<nh;++j)
        if(h[j].spieler>h[i].spieler){Hit t=h[i];h[i]=h[j];h[j]=t;}
    fprintf(f,"\n== Kandidaten (%d) ==\n",nh);
    for(int i=0;i<nh&&i<20;++i)
        fprintf(f,"off 0x%04zX -> %p  vtable %d  Spieler %d  erster bei +0x%X\n",
            (size_t)(h[i].at-cgc),(void*)h[i].q,h[i].vt,h[i].spieler,h[i].erst);
    fclose(f);
    Toast("Suche: %d Kandidaten",nh);
    return 0;
}

// ---------------- Prueflauf 0.9.9 ----------------
struct VSum{int ok,bad,skip;};
VSum gSA{},gSB{};
int gProbeSus=0;int gProbeWrR=0,gProbeWrS=0;

void VLine(FILE*f,int ch,VSum&s,const char*name,uptr a,const char*val,int v){
    fprintf(f,"%c_%-13s %016llX  %-28s %s\n",ch?'B':'A',name,(unsigned long long)a,val,
        v>0?"ok":v<0?"n/b":"VERDACHT");
    if(v>0)++s.ok;else if(v==0){++s.bad;++gProbeSus;}else ++s.skip;
}
int StablePtr(uptr a,uptr*out){
    uptr v1=RD<uptr>(a);Sleep(25);uptr v2=RD<uptr>(a);
    *out=v1;
    return (v1==v2)?2:(Valid(v1)&&Valid(v2)?1:0);
}
int StableF(uptr a,float*out){
    float v1=RD<float>(a);Sleep(25);float v2=RD<float>(a);
    *out=v1;
    if(v1==v2)return 2;
    return (fabsf(v1-v2)<0.02f)?1:0;
}
void WrFlagsSave(){
    FILE*f=nullptr;if(fopen_s(&f,"bf_wr.txt","w"))return;
    fprintf(f,"%d %d\n",gProbeWrR,gProbeWrS);fclose(f);
    gWrBad=(gProbeWrR?1:0)|(gProbeWrS?2:0);
}
// Kette A: eigene Offsets, am lokalen Soldaten
int ProbeChainA(FILE*f){
    VSum&s=gSA;char b[96];
    uptr cgc=RD<uptr>(gCGC);
    sprintf_s(b,"%p",(void*)cgc);
    VLine(f,0,s,"CGC",gCGC,b,Valid(cgc)?1:0);
    if(!Valid(cgc))return 0;
    uptr pm=0;int st=StablePtr(cgc+O.PM_Players,&pm);
    sprintf_s(b,"%p st%d",(void*)pm,st);
    VLine(f,0,s,"PlayerMgr",cgc+O.PM_Players,b,Valid(pm)?(st==2?1:0):0);
    if(!Valid(pm))return 0;
    uptr gr=RD<uptr>(cgc+O.GR);
    sprintf_s(b,"%p",(void*)gr);
    VLine(f,0,s,"GameRender",cgc+O.GR,b,Valid(gr)?1:0);
    M4 vp{};
    if(Valid(gr)){
        vp=RD<M4>(gr+O.GR_VP);
        sprintf_s(b,"%.3f %.3f %.3f",vp.m[1][1],vp.m[2][2],vp.m[3][3]);
        VLine(f,0,s,"ViewProj",gr+O.GR_VP,b,(vp.m[1][1]>0.1f&&fabsf(vp.m[2][2]+1.f)<0.25f)?1:0);
    }
    uptr lp=RD<uptr>(pm+O.PM_Local);
    sprintf_s(b,"%p",(void*)lp);
    VLine(f,0,s,"LocalPlayer",pm+O.PM_Local,b,Valid(lp)?1:0);
    if(!Valid(lp))return 0;
    int hits=0;
    for(int i=0;i<64;++i){
        uptr c2=RD<uptr>(pm+O.PM_Players+i*8);
        if(!VObj(c2))continue;
        uptr sp2=RD<uptr>(c2+O.CP_SP);
        if(!VObj(sp2))continue;
        int t2=RD<int>(sp2+O.SP_Team);
        if(t2<0||t2>4)continue;
        uptr s2=RD<uptr>(sp2+O.SP_Soldier);
        if(!VObj(s2))continue;
        uptr hc2=RD<uptr>(s2+O.SE_HP);
        float hp2=Valid(hc2)?RD<float>(hc2+O.HC_HP):-1.f;
        if(!(hp2>=0.f&&hp2<=200.f))continue;
        ++hits;
    }
    sprintf_s(b,"%d von 64",hits);
    VLine(f,0,s,"Array",pm+O.PM_Players,b,(hits>=2)?1:0);
    uptr sp=RD<uptr>(lp+O.CP_SP);
    sprintf_s(b,"%p",(void*)sp);
    VLine(f,0,s,"SoldierPtr",lp+O.CP_SP,b,Valid(sp)?1:0);
    if(!Valid(sp))return 0;
    uptr s0=RD<uptr>(sp+O.SP_Soldier);
    sprintf_s(b,"%p",(void*)s0);
    VLine(f,0,s,"Soldier",sp+O.SP_Soldier,b,VObj(s0)?1:0);
    if(!VObj(s0))return 0;
    int tm=RD<int>(sp+O.SP_Team);
    sprintf_s(b,"%d",tm);
    VLine(f,0,s,"Team",sp+O.SP_Team,b,(tm>=0&&tm<=4)?1:0);
    uptr hc=RD<uptr>(s0+O.SE_HP);
    sprintf_s(b,"%p",(void*)hc);
    VLine(f,0,s,"HealthComp",s0+O.SE_HP,b,VObj(hc)?1:0);
    if(VObj(hc)){
        float hp=RD<float>(hc+O.HC_HP),mx=RD<float>(hc+O.HC_Max);
        sprintf_s(b,"%.1f / %.1f",hp,mx);
        VLine(f,0,s,"HP",hc+O.HC_HP,b,(hp>=0.f&&hp<=100.f&&mx>0.f&&mx<=200.f)?1:0);
    }
    V3 tf=RD<V3>(s0+O.SE_Tf+0x30);
    float tl=Len(tf);
    sprintf_s(b,"%.1f %.1f %.1f",tf.x,tf.y,tf.z);
    VLine(f,0,s,"Position",s0+O.SE_Tf+0x30,b,(tl>100.f&&tl<20000.f)?1:0);
    float vl=0.f;int vst=StableF(s0+O.SE_Vel,&vl);
    V3 vv=RD<V3>(s0+O.SE_Vel);
    sprintf_s(b,"%.2f %.2f %.2f st%d",vv.x,vv.y,vv.z,vst);
    VLine(f,0,s,"Velocity",s0+O.SE_Vel,b,(Len(vv)<60.f)?(vst==2?1:0):0);
    float yw=RD<float>(s0+O.SE_Ang),pt=RD<float>(s0+O.SE_Ang+4);
    sprintf_s(b,"%.3f %.3f",yw,pt);
    VLine(f,0,s,"Angles",s0+O.SE_Ang,b,(fabsf(yw)<3.2f&&fabsf(pt)<1.6f)?1:0);
    V3 bp[9]{};float bd[9]={};
    for(int i=0;i<9;++i){bp[i]=Bone(s0,i);bd[i]=Dst(tf,bp[i]);}
    char n2[16];
    for(int i=0;i<9;++i){
        sprintf_s(n2,"Bone%d",i);
        sprintf_s(b,"%.2f m",bd[i]);
        VLine(f,0,s,n2,s0+O.SE_Bones+i*64,b,(bd[i]>0.02f&&bd[i]<2.05f)?1:0);
    }
    sprintf_s(b,"%.2f m",bd[8]);
    VLine(f,0,s,"KopfFuss",s0+O.SE_Bones+512,b,(bd[8]>1.35f&&bd[8]<2.05f)?1:0);
    sprintf_s(b,"%.2f < %.2f",bd[7],bd[8]+0.15f);
    VLine(f,0,s,"HalsUnterKopf",s0+O.SE_Bones+448,b,(bd[7]<bd[8]+0.15f)?1:0);
    sprintf_s(b,"%.2f < %.2f",bd[2],bd[7]+0.15f);
    VLine(f,0,s,"BrustUnterHals",s0+O.SE_Bones+128,b,(bd[2]<bd[7]+0.15f)?1:0);
    V3 bh2=Bone(s0,8);
    sprintf_s(b,"%.3f",Dst(bh2,bp[8]));
    VLine(f,0,s,"BoneStabil",s0+O.SE_Bones+512,b,(Dst(bh2,bp[8])<0.02f)?1:0);
    uptr sw=RD<uptr>(s0+O.SE_Wep);
    sprintf_s(b,"%p",(void*)sw);
    VLine(f,0,s,"ActiveWeapon",s0+O.SE_Wep,b,VObj(sw)?1:0);
    if(VObj(sw)){
        V3 mz=RD<V3>(sw+O.SW_Muzzle);
        sprintf_s(b,"%.2f %.2f %.2f",mz.x,mz.y,mz.z);
        VLine(f,0,s,"Muzzle",sw+O.SW_Muzzle,b,(Len(mz)>100.f&&Dst(mz,tf)<3.f)?1:0);
        uptr wp=RD<uptr>(sw+O.SW_Wep);
        sprintf_s(b,"%p",(void*)wp);
        VLine(f,0,s,"Weapon",sw+O.SW_Wep,b,VObj(wp)?1:0);
        if(VObj(wp)){
            float dmn=RD<float>(wp+O.WE_DmgMin),dmx=RD<float>(wp+O.WE_DmgMax);
            sprintf_s(b,"%.1f / %.1f",dmn,dmx);
            VLine(f,0,s,"Damage",wp+O.WE_DmgMin,b,(dmn>0.5f&&dmn<300.f&&dmx>0.5f&&dmx<300.f)?1:0);
            float zm=RD<float>(wp+O.WE_Zoom);
            sprintf_s(b,"%.3f",zm);
            VLine(f,0,s,"Zoom",wp+O.WE_Zoom,b,(zm>=0.f&&zm<=1.f)?1:0);
            int am=RD<int>(wp+O.WE_Ammo),amx=RD<int>(wp+O.WE_AmmoMax);
            sprintf_s(b,"%d / %d",am,amx);
            VLine(f,0,s,"Munition",wp+O.WE_Ammo,b,(am>=0&&am<=999&&amx>=1&&amx<=999)?1:0);
            float r1=RD<float>(wp+O.WE_Rec1),r2=RD<float>(wp+O.WE_Rec2);
            sprintf_s(b,"%.3f / %.3f",r1,r2);
            bool rok=(r1>0.001f&&r1<50.f&&r2>0.001f&&r2<50.f);
            VLine(f,0,s,"Recoil",wp+O.WE_Rec1,b,rok?1:0);
            if(!rok)gProbeWrR=1;
            float s1=RD<float>(wp+O.WE_Spr1),s2=RD<float>(wp+O.WE_Spr2),s3=RD<float>(wp+O.WE_Spr3);
            sprintf_s(b,"%.3f / %.3f / %.3f",s1,s2,s3);
            bool sok=(s1>0.001f&&s1<50.f&&s2>0.001f&&s2<50.f&&s3>0.001f&&s3<50.f);
            VLine(f,0,s,"Spread",wp+O.WE_Spr1,b,sok?1:0);
            if(!sok)gProbeWrS=1;
            uptr pd=RD<uptr>(wp+O.WE_Proj);
            sprintf_s(b,"%p",(void*)pd);
            VLine(f,0,s,"ProjData",wp+O.WE_Proj,b,VObj(pd)?1:0);
            if(VObj(pd)){
                float spd=RD<float>(pd+O.PD_Spd),grv=RD<float>(pd+O.PD_Grv);
                sprintf_s(b,"%.1f m/s g %.2f",spd,grv);
                VLine(f,0,s,"Ballistik",pd+O.PD_Spd,b,(spd>30.f&&spd<3000.f&&grv>5.f&&grv<20.f)?1:0);
            }
        }
    }
    if(Valid(gr)&&tl>100.f){
        V3 fwd=Dir(vp);
        V3 fpt{tf.x+fwd.x*100.f,tf.y+fwd.y*100.f,tf.z+fwd.z*100.f};
        POINT q{};
        if(W2S(fpt,vp,gSw,gSh,q)){
            float dev=hypotf((float)(q.x-gSw/2),(float)(q.y-gSh/2));
            sprintf_s(b,"%.1f px",dev);
            VLine(f,0,s,"Projektion",0,b,(dev<14.f)?1:0);
        }else{
            strcpy_s(b,"kein Bild");
            VLine(f,0,s,"Projektion",0,b,-1);
        }
    }
    return 0;
}
// Kette B: Referenz-Offsets, gleiche Pruefung am lokalen Soldaten
int ProbeChainB(FILE*f){
    VSum&s=gSB;char b[96];
    uptr cgc=RD<uptr>(gCGC);
    sprintf_s(b,"%p",(void*)cgc);
    VLine(f,1,s,"CGC",gCGC,b,Valid(cgc)?1:0);
    if(!Valid(cgc))return 0;
    uptr pm=0;int st=StablePtr(cgc+0x60,&pm);
    sprintf_s(b,"%p st%d",(void*)pm,st);
    VLine(f,1,s,"PlayerMgr",cgc+0x60,b,Valid(pm)?(st==2?1:0):0);
    if(!Valid(pm))return 0;
    uptr lp=RD<uptr>(pm+0x540);
    sprintf_s(b,"%p",(void*)lp);
    VLine(f,1,s,"LocalPlayer",pm+0x540,b,Valid(lp)?1:0);
    int hits=0;uptr cp=0;
    for(int i=0;i<64;++i){
        uptr c2=RD<uptr>(pm+0x548+i*8);
        if(!VObj(c2))continue;
        int t=RD<int>(c2+0x13CC);
        if(t<0||t>4)continue;
        uptr s2=RD<uptr>(c2+0x14B0);
        if(!VObj(s2))continue;
        uptr hc2=RD<uptr>(s2+0x140);
        float hp2=Valid(hc2)?RD<float>(hc2+0x20):-1.f;
        if(!(hp2>=0.f&&hp2<=200.f))continue;
        ++hits;
        if(!cp&&c2!=lp)cp=c2;
    }
    sprintf_s(b,"%d von 64",hits);
    VLine(f,1,s,"Array",pm+0x548,b,(hits>=2)?1:0);
    if(!Valid(lp))return 0;
    uptr s0=RD<uptr>(lp+0x14B0);
    sprintf_s(b,"%p",(void*)s0);
    VLine(f,1,s,"Soldier",lp+0x14B0,b,VObj(s0)?1:0);
    if(!VObj(s0))return 0;
    uptr hc=RD<uptr>(s0+0x140);
    sprintf_s(b,"%p",(void*)hc);
    VLine(f,1,s,"HealthComp",s0+0x140,b,VObj(hc)?1:0);
    if(VObj(hc)){
        float hp=RD<float>(hc+0x20),mx=RD<float>(hc+0x24);
        sprintf_s(b,"%.1f / %.1f",hp,mx);
        VLine(f,1,s,"HP",hc+0x20,b,(hp>=0.f&&hp<=100.f&&mx>0.f&&mx<=200.f)?1:0);
    }
    uptr ph=RD<uptr>(s0+0x238);
    sprintf_s(b,"%p",(void*)ph);
    VLine(f,1,s,"Physics",s0+0x238,b,VObj(ph)?1:0);
    V3 tf{};
    if(VObj(ph)){
        M4 m=RD<M4>(ph+0xA0);
        tf={m.m[3][0],m.m[3][1],m.m[3][2]};
        float tl=Len(tf);
        sprintf_s(b,"%.1f %.1f %.1f",tf.x,tf.y,tf.z);
        VLine(f,1,s,"Position",ph+0xA0,b,(tl>100.f&&tl<20000.f)?1:0);
    }
    float yw=RD<float>(s0+0x4D8),pt=RD<float>(s0+0x4DC);
    sprintf_s(b,"%.3f %.3f",yw,pt);
    VLine(f,1,s,"Angles",s0+0x4D8,b,(fabsf(yw)<3.2f&&fabsf(pt)<1.6f)?1:0);
    int occ=RD<BYTE>(s0+0x5B1);
    sprintf_s(b,"%d",occ);
    VLine(f,1,s,"Occluded",s0+0x5B1,b,(occ<=1)?1:0);
    uptr wc=RD<uptr>(s0+0x570);
    sprintf_s(b,"%p",(void*)wc);
    VLine(f,1,s,"WeaponsComp",s0+0x570,b,VObj(wc)?1:0);
    if(VObj(wc)){
        uptr ah=RD<uptr>(wc+0x8D0);
        sprintf_s(b,"%p",(void*)ah);
        VLine(f,1,s,"ActiveHandler",wc+0x8D0,b,VObj(ah)?1:0);
        if(VObj(ah)){
            uptr w=RD<uptr>(ah+0x38);
            sprintf_s(b,"%p",(void*)w);
            VLine(f,1,s,"ActiveWeapon",ah+0x38,b,VObj(w)?1:0);
            if(VObj(w)){
                uptr fw=RD<uptr>(w+0x49C0);
                sprintf_s(b,"%p",(void*)fw);
                VLine(f,1,s,"Firing",w+0x49C0,b,VObj(fw)?1:0);
                if(VObj(fw)){
                    int am=RD<int>(fw+0x1A0),amx=RD<int>(fw+0x1A4);
                    sprintf_s(b,"%d / %d",am,amx);
                    VLine(f,1,s,"Munition",fw+0x1A0,b,(am>=0&&am<=999&&amx>=0&&amx<=999)?1:0);
                }
            }
        }
    }
    uptr rd=RD<uptr>(s0+0x580);
    sprintf_s(b,"%p",(void*)rd);
    VLine(f,1,s,"RagDoll",s0+0x580,b,VObj(rd)?1:0);
    if(VObj(rd)){
        uptr arr=RD<uptr>(rd+0xB0);
        sprintf_s(b,"%p",(void*)arr);
        VLine(f,1,s,"BoneArray",rd+0xB0,b,VObj(arr)?1:0);
        if(VObj(arr)){
            const int bi[9]={104,142,7,6,5,9,15,184,198};
            float bd[9]={};int inb=0;
            for(int i=0;i<9;++i){
                V3 p=RD<V3>(arr+bi[i]*0x20);
                bd[i]=Len(tf)>1.f?Dst(tf,p):0.f;
                if(bd[i]>0.02f&&bd[i]<2.05f)++inb;
            }
            char n3[16];
            for(int i=0;i<9;++i){
                sprintf_s(n3,"Bone%d",i);
                sprintf_s(b,"%.2f m",bd[i]);
                VLine(f,1,s,n3,arr+bi[i]*0x20,b,(bd[i]>0.02f&&bd[i]<2.05f)?1:0);
            }
            sprintf_s(b,"%d von 9",inb);
            VLine(f,1,s,"BoneBand",arr,b,(inb>=8)?1:0);
        }
    }
    if(!cp){fprintf(f,"B_Spieler: keiner brauchbar\n");return 0;}
    int tm=RD<int>(cp+0x13CC);
    sprintf_s(b,"%d",tm);
    VLine(f,1,s,"G_Team",cp+0x13CC,b,(tm>=0&&tm<=4)?1:0);
    uptr gs=RD<uptr>(cp+0x14B0);
    sprintf_s(b,"%p",(void*)gs);
    VLine(f,1,s,"G_Soldier",cp+0x14B0,b,VObj(gs)?1:0);
    if(VObj(gs)){
        uptr gh=RD<uptr>(gs+0x140);
        if(VObj(gh)){
            float hp=RD<float>(gh+0x20);
            sprintf_s(b,"%.1f",hp);
            VLine(f,1,s,"G_HP",gh+0x20,b,(hp>=0.f&&hp<=100.f)?1:0);
        }
    }
    return 0;
}
int RunProbe(){
    if(!gH&&!Attach()){Log(L_ERR,"attach fehlgeschlagen");return 1;}
    FILE*f=nullptr;if(fopen_s(&f,"bf_probe.txt","w"))return 2;
    gProbeSus=0;gProbeWrR=0;gProbeWrS=0;
    gSA={};gSB={};
    fprintf(f,"== Prueflauf 0.9.9 (Automatik) ==\nbase=%p size=0x%zX build=%08lX ray=%s\n\n",
        (void*)gBase,gSize,gBuild,gRayOk?"an":"aus");
    bool ready=false;DWORD t0=GetTickCount();
    while(GetTickCount()-t0<30000){
        uptr cgc=RD<uptr>(gCGC);
        if(Valid(cgc)){
            uptr pm=RD<uptr>(cgc+O.PM_Players);
            if(Valid(pm)){
                uptr lp=RD<uptr>(pm+O.PM_Local);
                if(Valid(lp)){ready=true;break;}
            }
            pm=RD<uptr>(cgc+0x60);
            if(Valid(pm)){
                uptr lp=RD<uptr>(pm+0x540);
                if(Valid(lp)){ready=true;break;}
            }
        }
        Sleep(500);
    }
    if(!ready){
        fprintf(f,"ABBRUCH: kein lokaler Spieler nach 30 s\n");
        fclose(f);Toast("Prueflauf: kein Spieler");
        return 2;
    }
    fprintf(f,"== KETTE A (eigene Offsets) ==\n");
    ProbeChainA(f);
    fprintf(f,"\n== KETTE B (Referenz etwer) ==\n");
    ProbeChainB(f);
    fprintf(f,"\n== AUTOMATIK ==\n");
    fprintf(f,"A  ok %d  verdacht %d  n/b %d\n",gSA.ok,gSA.bad,gSA.skip);
    fprintf(f,"B  ok %d  verdacht %d  n/b %d\n",gSB.ok,gSB.bad,gSB.skip);
    int ea=gSA.ok-gSA.bad,eb=gSB.ok-gSB.bad;
    const char*rec="ZU WENIG DATEN";
    if(gSA.ok+gSB.ok>=8){
        if(eb>ea+2)rec="B (Referenz)";
        else if(ea>eb+2)rec="A (eigene Kette)";
        else rec="UNENTSCHIEDEN";
    }
    fprintf(f,"EMPFEHLUNG: %s\n",rec);
    WrFlagsSave();
    fclose(f);
    FILE*h=nullptr;
    if(!fopen_s(&h,"bf_probe_hist.txt","a")){
        SYSTEMTIME t;GetLocalTime(&t);
        fprintf(h,"%04d-%02d-%02d %02d:%02d  build=%08lX  A %d/%d  B %d/%d  %s\n",
            t.wYear,t.wMonth,t.wDay,t.wHour,t.wMinute,gBuild,gSA.ok,gSA.bad,gSB.ok,gSB.bad,rec);
        fclose(h);
    }
    Toast("Prueflauf: A %d/%d  B %d/%d  %s",gSA.ok,gSA.bad,gSB.ok,gSB.bad,rec);
    return (rec[0]=='A'||rec[0]=='B')?0:1;
}

// ---------------- Selbsttest ----------------
int RunSelfTest(FILE*o){
    int ok=0,bad=0;
    auto T=[&](bool c,const char*n){if(c)++ok;else{++bad;if(o)fprintf(o,"FAIL %s\n",n);}};
    T(fabsf(Wrap(0.5f)-0.5f)<1e-3f,"wrap1");
    T(fabsf(fabsf(Wrap(3*PI))-PI)<1e-3f,"wrap2");
    T(fabsf(fabsf(Wrap(-3*PI))-PI)<1e-3f,"wrap3");
    T(fabsf(Wrap(2*PI+0.3f)-0.3f)<1e-3f,"wrap4");
    T(fabsf(Wrap(0.3f)-0.3f)<1e-3f,"wrap_idle");
    M4 vp{};vp.m[0][0]=1;vp.m[1][1]=1;vp.m[2][2]=1;vp.m[2][3]=1;vp.m[3][2]=1;
    POINT p;T(W2S({0,0,1},vp,800,600,p)&&p.x==400&&p.y==300,"w2s_center");
    T(W2S({1,0,1},vp,800,600,p)&&p.x>400,"w2s_right");
    T(W2S({-1,0,1},vp,800,600,p)&&p.x<400,"w2s_left");
    T(W2S({0,1,1},vp,800,600,p)&&p.y<300,"w2s_up");
    T(!W2S({0,0,-1},vp,800,600,p),"w2s_back");
    Ball b;b.spd=500;b.grv=9.81f;b.ok=true;
    V3 q=Predict({300,0,0},{10,0,0},{0,0,0},b);
    T(q.x>300.f,"lead");T(q.y>0.f,"drop");T(q.y>0.5f,"drop_groesse");
    Ball b2;b2.spd=1200;b2.grv=9.81f;b2.ok=true;
    V3 q2=Predict({200,0,0},{0,0,0},{0,0,0},b2);
    T(q2.y<q.y,"drop_abhaengig");
    T(Classify(b)==2,"klasse_ar");T(Classify(b2)==3,"klasse_sniper");
    T(Burst(1)==8&&Burst(2)==5&&Burst(3)==1,"burst");
    M4 vm{};vm.m[1][1]=1;T(Zoom(vm)>0.5f&&Zoom(vm)<12.f,"zoom_grenze");
    int fovBak=cfg.fov;cfg.fov=1000.f;Clamp();T(cfg.fov==600.f,"clamp_fov");cfg.fov=fovBak;
    int ovBak=cfg.ovX;cfg.ovX=-900;Clamp();T(cfg.ovX==-600,"clamp_ovx");cfg.ovX=ovBak;
    int bsBak=cfg.boxStyle;cfg.boxStyle=9;Clamp();T(cfg.boxStyle==2,"clamp_box");cfg.boxStyle=bsBak;
    int rzBak=cfg.radarZoom;cfg.radarZoom=9.f;Clamp();T(cfg.radarZoom==3.f,"clamp_rz");cfg.radarZoom=rzBak;
    int trBak=cfg.trigPx;cfg.trigPx=99;Clamp();T(cfg.trigPx==60,"clamp_trp");cfg.trigPx=trBak;
    int bs2=cfg.boneSel;cfg.boneSel=9;Clamp();T(cfg.boneSel==3,"clamp_bone");cfg.boneSel=bs2;
    T(ClsIdx(1)==0&&ClsIdx(2)==1&&ClsIdx(3)==2,"klassenindex");
    T(RecFactor(2)>0.f&&RecFactor(2)<=1.f,"recfaktor");
    T(SprFactor(2)>0.f&&SprFactor(2)<=1.f,"sprfaktor");
    T(DmgMedian(1)<DmgMedian(2)&&DmgMedian(2)<DmgMedian(3),"dmgmedian");
    T(ClsRange(1)<ClsRange(2)&&ClsRange(2)<ClsRange(3),"klassenreichweite");
    T(IsAir(150)&&!IsAir(20)&&IsBoat(450)&&!IsBoat(20),"fahrzeugtyp");
    T(IsGadget(700)&&!IsGadget(150),"gadgettyp");
    T(IsAir(99)==false&&IsBoat(600)==false,"typgrenzen");
    T(TurretOf(150).lead&&!TurretOf(450).lead,"turmlayout");
    T(Kpm()>=0.f,"kpm");
    T(Fatigue()>=0.f&&Fatigue()<=1.f,"muede_grenze");
    T(CmpVer("0.9.9","0.9.8")>0&&CmpVer("0.9.8","0.9.9")<0&&CmpVer("1.0","1.0")==0,"version_vergleich");
    char g1[64],g2[64];NewGuid(g1,sizeof g1);NewGuid(g2,sizeof g2);
    T(strlen(g1)==36&&strcmp(g1,g2)!=0,"guid");
    T(strlen(kVer)>0,"version");
    if(o)fprintf(o,"Selbsttest %d ok %d fehler\n",ok,bad);
    return bad?1:0;
}

// ---------------- Menue ----------------
struct Row{const char*lbl;int kind;void*p;float lo,hi,st;int grp;};
std::vector<Row>gRows;std::vector<int>gView;
int gSel=0,gGroup=0,gCapture=0,gScroll=0;
char gSearch[32]="";bool gSearchOn=false;
constexpr int kColRows=22;
constexpr int kGroups=5;
const char*kGroupName[kGroups]={"ANZEIGE","AIM","WAFFE","FAHRZEUG","SYSTEM"};

void Add(const char*l,void*p,int k,int g,float lo=0,float hi=0,float st=0){
    gRows.push_back({l,k,p,lo,hi,st,g});
}
bool Match(const char*lbl){
    char a[64],b[64];
    sprintf_s(a,"%s",lbl);sprintf_s(b,"%s",gSearch);
    for(char*c=a;*c;++c)*c=(char)tolower((unsigned char)*c);
    for(char*c=b;*c;++c)*c=(char)tolower((unsigned char)*c);
    return strstr(a,b)!=nullptr;
}
void Rebuild(){
    gView.clear();gScroll=0;
    for(int i=0;i<(int)gRows.size();++i){
        if(gSearch[0]){if(Match(gRows[i].lbl))gView.push_back(i);}
        else if(gRows[i].grp==gGroup)gView.push_back(i);
    }
    if(gView.empty())gSel=0;
    else gSel=std::clamp(gSel,0,(int)gView.size()-1);
}
void BuildRows(){
    gRows.clear();
    Add("ESP",&cfg.esp,0,0);
    Add("Radar",&cfg.radar,0,0);
    Add("Self-Info",&cfg.self,0,0);
    Add("Teamfilter",&cfg.team,0,0);
    Add("Welt-ESP",&cfg.worldEsp,0,0);
    Add("Gadget-ESP",&cfg.gadget,0,0);
    Add("Geister",&cfg.ghost,0,0);
    Add("Sichtpruefung",&cfg.vis,0,0);
    Add("Boxstil",&cfg.boxStyle,21,0);
    Add("Namen",&cfg.espName,0,0);
    Add("Skelett",&cfg.espSkel,0,0);
    Add("Waffe zeigen",&cfg.espIcon,0,0);
    Add("HP-Zahl",&cfg.espHpNum,0,0);
    Add("Skalierung",&cfg.espScale,0,0);
    Add("Team-ESP",&cfg.espTeam,0,0);
    Add("Pfeile",&cfg.arrows,0,0);
    Add("Chams",&cfg.cham,0,0);
    Add("Radar-Reichweite",&cfg.radarRange,1,0,10,400,10);
    Add("Radar-Zoom",&cfg.radarZoom,1,0,0.3f,3.f,0.1f);
    Add("Radar-Hoehe",&cfg.radarHeight,0,0);
    Add("Radar-Ringe",&cfg.radarRings,0,0);
    Add("Radar-Luft",&cfg.radarAir,0,0);
    Add("Streamproof",&cfg.streamproof,0,0);
    Add("Logstufe",&cfg.logLvl,12,0);

    Add("Aimbot",&cfg.aim,0,1);
    Add("Aim-Modus",&cfg.aimMode,0,1);
    Add("Pfad",&cfg.writeMode,0,1);
    Add("Feuer-Modus",&cfg.fireMode,0,1);
    Add("Bedrohung zuerst",&cfg.threat,0,1);
    Add("Knochen",&cfg.boneSel,22,1);
    Add("FOV",&cfg.fov,1,1,60,300,5);
    Add("Smooth",&cfg.smooth,1,1,1,15,0.5f);
    Add("Reaktion ms",&cfg.react,1,1,0,400,10);
    Add("Head %",&cfg.headPct,1,1,0,100,5);
    Add("Head fest",&cfg.headPct,25,1);
    Add("Max Distanz",&cfg.maxDist,1,1,50,800,25);
    Add("Jitter",&cfg.jitter,1,1,0,4,0.2f);
    Add("Fitts-Kurve",&cfg.fitts,0,1);
    Add("Overshoot",&cfg.overshoot,1,1,0,1,0.05f);
    Add("Ermaedung",&cfg.fatigue,0,1);
    Add("Muede nach min",&cfg.fatigueMin,1,1,5,240,5);
    Add("Frame-Hz",&cfg.frameHz,1,1,0,360,10);
    Add("Toleranz zeigen",&cfg.visTol,0,1);
    Add("Warmup",&cfg.warmup,0,1);
    Add("Spectator-Auto",&cfg.specAuto,0,1);
    Add("Aufzeichnung",&cfg.rec,0,1);
    Add("Aim-Taste",&cfg.aimKey,8,1);
    Add("Panic-Taste",&cfg.panicKey,9,1);
    Add("Menue-Taste",&cfg.menuKey,10,1);

    Add("No-Recoil",&cfg.recOn,0,2);
    Add("No-Spread",&cfg.sprOn,0,2);
    Add("Faktoren auto",&cfg.writeAuto,0,2);
    Add("Recoil fix",&cfg.recFix,1,2,0.05f,0.60f,0.05f);
    Add("Spread fix",&cfg.sprFix,1,2,0.20f,0.90f,0.05f);
    Add("Rec P",&cfg.clsRec[0],1,2,0.05f,0.60f,0.05f);
    Add("Rec A",&cfg.clsRec[1],1,2,0.05f,0.60f,0.05f);
    Add("Rec S",&cfg.clsRec[2],1,2,0.05f,0.60f,0.05f);
    Add("Spr P",&cfg.clsSpr[0],1,2,0.20f,0.90f,0.05f);
    Add("Spr A",&cfg.clsSpr[1],1,2,0.20f,0.90f,0.05f);
    Add("Spr S",&cfg.clsSpr[2],1,2,0.20f,0.90f,0.05f);
    Add("Recoil-Komp",&cfg.recComp,0,2);
    Add("Komp Staerke",&cfg.recAmt,1,2,0,2,0.1f);
    Add("Muzzle-Origin",&cfg.muzzle,0,2);
    Add("Munitionswaechter",&cfg.ammoGuard,0,2);
    Add("Triggerbot",&cfg.trig,0,2);
    Add("Trigger ms",&cfg.trigDelay,1,2,0,400,10);
    Add("Trigger px",&cfg.trigPx,1,2,1,60,1);
    Add("Damage-Mod",&cfg.dmgOn,0,2);
    Add("Damage sicher",&cfg.dmgSafe,0,2);
    Add("Dmg Faktor",&cfg.dmg,1,2,1,4,0.1f);
    Add("Quickscope",&cfg.qs,0,2);

    Add("Fahrzeug-Aim",&cfg.vehAim,0,3);
    Add("Veh-FOV",&cfg.vehFov,1,3,5,90,5);
    Add("Veh-Drehrate",&cfg.vehRate,1,3,10,400,10);
    Add("Veh-Geschw",&cfg.vehSpd,1,3,50,1500,25);
    Add("Veh auch Inf",&cfg.vehInf,0,3);
    Add("Fahrzeug-ESP",&cfg.vehEsp,0,3);
    Add("Raketenvorhalt",&cfg.vehRocket,0,3);
    Add("Rak-Geschw",&cfg.rakSpd,1,3,50,1500,25);
    Add("Boote",&cfg.vehBoat,0,3);
    Add("Flug und Heli",&cfg.vehAir,0,3);
    Add("Flug-Drehrate",&cfg.vehAirRate,1,3,10,400,10);

    Add("Druckstufe",&cfg.edc,5,4);
    Add("Profil",&cfg.prof,6,4);
    Add("Auto-Profil",&cfg.autoProf,0,4);
    Add("Klasse",&cfg.cls,15,4);
    Add("Preset speichern",&cfg.ctx,16,4);
    Add("Preset laden",&cfg.ctx,17,4);
    Add("Build markieren",&cfg.ctx,7,4);
    Add("Prueflauf",&cfg.ctx,11,4);
    Add("Dump jetzt",&cfg.ctx,3,4);
    Add("Selbsttest",&cfg.aimKey,4,4);
    Add("Kalibrierung",&cfg.ctx,26,4);
    Add("Export",&cfg.ctx,18,4);
    Add("Import",&cfg.ctx,19,4);
    Add("Wiedergabe",&cfg.ctx,20,4);
    Add("Teleport",&cfg.ctx,23,4);
    Add("Teleport-Taste",&cfg.tpKey,24,4);
    Add("Fly",&cfg.fly,0,4);
    Add("Fly-Taste",&cfg.flyKey,24,4);
    Add("Fly-Geschw",&cfg.flySpd,1,4,50,5000,100);
    Add("Auto-Suspend",&cfg.specSuspend,0,4);
    Add("KPM zeigen",&cfg.kpm,0,4);
    Add("Sitzungsbericht",&cfg.report,0,4);
    Add("Trend-Bericht",&cfg.trend,0,4);
    Add("LOS streng",&cfg.losStrict,0,4);
    Add("Auto-Update",&cfg.autoUpd,0,4);
    Add("Quelle holen",&cfg.ctx,27,4);
    Add("Speichern",&cfg.prof,2,4);
    Rebuild();
}
int RowIndex(int x,int y){
    if(y<26)return -1;
    int line=(y-30+2)/18;if(line<0||line>=kColRows)return -1;
    int j=(x<250?0:1)*kColRows+line+gScroll;
    return j<(int)gView.size()?j:-1;
}
int ScrollMax(){return std::max(0,(int)gView.size()-kColRows*2);}

// Stufe C7: Auto-Profil, aber nur mit Build-Wache
void AutoProf(){
    if(!cfg.autoProf)return;
    int want=std::clamp(cfg.cls,1,3)-1;
    if(want==cfg.prof)return;
    FILE*f=nullptr;char b[32]="";DWORD st=0;
    if(!fopen_s(&f,"bf_autoprof.txt","r")){
        if(fscanf_s(f,"%lu %31s",&st,b,(unsigned)sizeof b)!=2)st=0;
        fclose(f);
    }
    if(st&&st!=gBuild)Log(L_WARN,"Auto-Profil: Build geaendert, Werte ungeprueft");
    cfg.prof=want;
    LoadCfgFrom(ProfFile(cfg.prof));
    cfg.cls=want+1;
    if(!fopen_s(&f,"bf_autoprof.txt","w")){fprintf(f,"%lu %s\n",gBuild,kVer);fclose(f);}
    Toast("Auto-Profil %d",cfg.prof+1);
}
void SetCls(int v){cfg.cls=std::clamp(v,1,3);AutoProf();}
void SetHead(int v){cfg.headPct=std::clamp(v,0,100);gGovHold=true;}

void DrawMenu(HDC dc){
    RECT rc;GetClientRect(gMenu,&rc);
    HBRUSH bg=CreateSolidBrush(RGB(24,26,28));FillRect(dc,&rc,bg);DeleteObject(bg);
    SetBkMode(dc,TRANSPARENT);
    for(int g=0;g<kGroups;++g){
        int x=14+g*72;
        bool act=(!gSearch[0]&&g==gGroup);
        RECT r{x,6,x+68,24};
        HBRUSH b=CreateSolidBrush(act?RGB(60,90,110):RGB(34,38,42));FillRect(dc,&r,b);DeleteObject(b);
        SetTextColor(dc,act?RGB(230,245,255):RGB(150,170,185));
        TextOutA(dc,x+6,8,kGroupName[g],(int)strlen(kGroupName[g]));
    }
    RECT sb{374,6,524,24};
    HBRUSH b2=CreateSolidBrush(gSearchOn?RGB(60,90,110):RGB(34,38,42));FillRect(dc,&sb,b2);DeleteObject(b2);
    SetTextColor(dc,gSearchOn?RGB(240,250,255):RGB(140,160,175));
    if(gSearch[0])TextOutA(dc,380,8,gSearch,(int)strlen(gSearch));
    else TextOutA(dc,380,8,"Suche (/)",9);
    SetTextColor(dc,RGB(150,210,240));
    char hd[96];sprintf_s(hd,"BF4 %s  Profil %d  %s  Druck %s  %d Zeilen",
        kVer,cfg.prof+1,kGroupName[gGroup],EdcName(cfg.edc),(int)gView.size());
    TextOutA(dc,14,28,hd,(int)strlen(hd));
    for(int j=gScroll;j<(int)gView.size()&&j<gScroll+kColRows*2;++j){
        Row&r=gRows[gView[j]];int col=(j-gScroll)/kColRows,line=(j-gScroll)%kColRows;
        int x=14+col*250,y=46+line*18;
        if(j==gSel){RECT s{x-8,y-2,x+224,y+15};
            HBRUSH b=CreateSolidBrush(RGB(50,70,85));FillRect(dc,&s,b);DeleteObject(b);}
        SetTextColor(dc,RGB(225,225,225));TextOutA(dc,x,y,r.lbl,(int)strlen(r.lbl));
        char v[40]{};
        if(gCapture&&(r.kind==8||r.kind==9||r.kind==10||r.kind==24))sprintf_s(v,"< Taste >");
        else if(r.kind==25)sprintf_s(v,"%s",gGovHold?"FEST":"AUTO");
        else if(r.p==&cfg.aimMode)sprintf_s(v,"< %s >",cfg.aimMode==0?"AUS":cfg.aimMode==1?"KOPF":"MIX");
        else if(r.p==&cfg.writeMode)sprintf_s(v,"< %s >",cfg.writeMode?(gAngleOk?"WINKEL":"MAUS(F)"):"MAUS");
        else if(r.p==&cfg.fireMode)sprintf_s(v,"< %s >",cfg.fireMode==0?"MANUELL":cfg.fireMode==1?"TAP":"AUTO");
        else if(r.kind==5)sprintf_s(v,"< %s >",EdcName(cfg.edc));
        else if(r.kind==6)sprintf_s(v,"< %d >",cfg.prof+1);
        else if(r.kind==8)sprintf_s(v,"< %s >",KeyName(cfg.aimKey));
        else if(r.kind==9)sprintf_s(v,"< %s >",KeyName(cfg.panicKey));
        else if(r.kind==10)sprintf_s(v,"< %s >",KeyName(cfg.menuKey));
        else if(r.kind==24)sprintf_s(v,"< %s >",KeyName(r.p==&cfg.flyKey?cfg.flyKey:cfg.tpKey));
        else if(r.kind==12)sprintf_s(v,"< %s >",LogName(cfg.logLvl));
        else if(r.kind==15)sprintf_s(v,"< %d >",cfg.cls);
        else if(r.kind==21)sprintf_s(v,"< %s >",BoxName(cfg.boxStyle));
        else if(r.kind==22)sprintf_s(v,"< %s >",BoneName(cfg.boneSel));
        else if(r.kind==1)sprintf_s(v,"< %.2f >",*(float*)r.p);
        else if(r.kind>=2)sprintf_s(v,">");
        else sprintf_s(v,"%s",*(bool*)r.p?"AN":"AUS");
        SetTextColor(dc,RGB(120,220,150));TextOutA(dc,x+150,y,v,(int)strlen(v));
    }
    int sm=ScrollMax();
    if(sm>0){
        int top=30,bot=rc.bottom-30,h=bot-top;
        RECT tr{rc.right-8,top,rc.right-4,bot};
        HBRUSH tb=CreateSolidBrush(RGB(34,38,42));FillRect(dc,&tr,tb);DeleteObject(tb);
        int bh=std::max(20,h*kColRows*2/((int)gView.size()+1));
        int by=top+(h-bh)*gScroll/std::max(sm,1);
        RECT th{rc.right-8,by,rc.right-4,by+bh};
        HBRUSH hb=CreateSolidBrush(RGB(80,120,145));FillRect(dc,&th,hb);DeleteObject(hb);
    }
    SetTextColor(dc,RGB(140,140,140));
    TextOutA(dc,14,rc.bottom-22,"Tab Gruppe  / Suche  Rad/Page  Enter aendern  Esc zurueck",(int)strlen("Tab Gruppe  / Suche  Rad/Page  Enter aendern  Esc zurueck"));
}
void ActIdx(int j){
    if(j<0||j>=(int)gView.size())return;
    gSel=j;Row&r=gRows[gView[j]];
    if(r.kind==2){SaveCfg();Toast("Profil gespeichert");return;}
    if(r.kind==3){Ctx c;if(Fetch(c)){FILE*f=nullptr;if(!fopen_s(&f,"bf_dump.txt","w")){DumpNode(f,"Live",c.ls,0x400);fclose(f);Toast("Dump geschrieben");}}return;}
    if(r.kind==4){FILE*f=nullptr;if(!fopen_s(&f,"bf_test.txt","w")){RunSelfTest(f);fclose(f);Log(L_INFO,"Selbsttest geschrieben");}return;}
    if(r.kind==5){cfg.edc=(cfg.edc+1)%3;ApplyPreset();gGovHold=false;return;}
    if(r.kind==6){SwitchProf(1);gGovHold=false;return;}
    if(r.kind==7){StoreBuild();Toast("Build markiert");return;}
    if(r.kind==8){gCapture=1;return;}
    if(r.kind==9){gCapture=2;return;}
    if(r.kind==10){gCapture=3;return;}
    if(r.kind==11){RunProbe();return;}
    if(r.kind==12){cfg.logLvl=(cfg.logLvl+1)%3;gLogLevel=cfg.logLvl;return;}
    if(r.kind==15){SetCls(cfg.cls%3+1);return;}
    if(r.kind==16){SaveCls();return;}
    if(r.kind==17){LoadCls();return;}
    if(r.kind==18){ExportCfg();return;}
    if(r.kind==19){ImportCfg();return;}
    if(r.kind==20){RunReplay();return;}
    if(r.kind==21){cfg.boxStyle=(cfg.boxStyle+1)%3;return;}
    if(r.kind==22){cfg.boneSel=(cfg.boneSel+1)%4;return;}
    if(r.kind==23){if(TeleportTo(gAimPos))Toast("Teleport");else Toast("kein Ziel");return;}
    if(r.kind==24){gCapture=(r.p==&cfg.flyKey)?5:4;return;}
    if(r.kind==25){gGovHold=!gGovHold;return;}
    if(r.kind==26){RunCalib();return;}
    if(r.kind==27){CreateThread(nullptr,0,UpdThread,nullptr,0,nullptr);Toast("Quelle wird geprueft");return;}
    if(r.p==&cfg.aimMode){cfg.aimMode=(cfg.aimMode+1)%3;return;}
    if(r.p==&cfg.writeMode){cfg.writeMode^=1;gAngleOk=true;return;}
    if(r.p==&cfg.fireMode){cfg.fireMode=(cfg.fireMode+1)%3;return;}
    if(r.kind==1){float*f=(float*)r.p;*f=minf(*f+r.st,r.hi);if(r.p==&cfg.headPct)gGovHold=true;return;}
    bool*b=(bool*)r.p;*b=!*b;
    if(r.p==&cfg.streamproof)SetWindowDisplayAffinity(gOver,cfg.streamproof?WDA_EXCLUDEFROMCAPTURE:WDA_NONE);
    if(r.p==&cfg.rec){if(cfg.rec)RecOpen();else RecClose();}
    if(r.p==&cfg.cham){if(!cfg.cham)ChamRestore();}
    if(r.p==&cfg.trend&&cfg.trend)ReportTrend();
}
LRESULT CALLBACK MenuProc(HWND h,UINT m,WPARAM w,LPARAM l){
    switch(m){
    case WM_PAINT:{PAINTSTRUCT ps;HDC dc=BeginPaint(h,&ps);DrawMenu(dc);EndPaint(h,&ps);return 0;}
    case WM_DPICHANGED:{RECT*r=(RECT*)l;
        SetWindowPos(h,nullptr,r->left,r->top,r->right-r->left,r->bottom-r->top,SWP_NOZORDER|SWP_NOACTIVATE);
        gFontSize=0;UpdateScreen();InvalidateRect(h,nullptr,FALSE);return 0;}
    case WM_MOUSEWHEEL:{
        int d=GET_WHEEL_DELTA_WPARAM(w)>0?-1:1;
        gScroll=std::clamp(gScroll+d,0,ScrollMax());
        InvalidateRect(h,nullptr,FALSE);return 0;}
    case WM_LBUTTONDOWN:{
        int y=HIWORD(l),x=LOWORD(l);
        if(y<26){
            if(x>=374){gSearchOn=true;gSearch[0]=0;Rebuild();}
            else if(x>=14&&x<14+kGroups*72){gGroup=(x-14)/72;if(gGroup>=kGroups)gGroup=kGroups-1;gSearch[0]=0;gSearchOn=false;Rebuild();}
        }else{
            int j=RowIndex(x,y);if(j>=0)ActIdx(j);
        }
        InvalidateRect(h,nullptr,FALSE);return 0;
    }
    case WM_CHAR:
        if(gSearchOn){
            if(w==VK_BACK){size_t n=strlen(gSearch);if(n)gSearch[n-1]=0;Rebuild();}
            else if(w>=32&&w<127&&strlen(gSearch)<30){size_t n=strlen(gSearch);gSearch[n]=(char)w;gSearch[n+1]=0;Rebuild();}
            InvalidateRect(h,nullptr,FALSE);return 0;
        }
        return 0;
    case WM_CLOSE:{RestoreAll();ChamRestore();RecClose();ReportSession();Log(L_INFO,"Menue geschlossen, Werte zurueck");PostQuitMessage(0);return 0;}
    case WM_ENDSESSION:{RestoreAll();ChamRestore();RecClose();ReportSession();return 0;}
    case WM_QUERYENDSESSION:return 1;
    case WM_KEYDOWN:
        if(gCapture){
            if(w!=VK_ESCAPE){
                if(gCapture==1)cfg.aimKey=(int)w;
                else if(gCapture==2)cfg.panicKey=(int)w;
                else if(gCapture==3)cfg.menuKey=(int)w;
                else if(gCapture==4)cfg.tpKey=(int)w;
                else cfg.flyKey=(int)w;
                Clamp();
            }
            gCapture=0;InvalidateRect(h,nullptr,FALSE);return 0;
        }
        if(w==VK_ESCAPE){
            if(gSearchOn){gSearchOn=false;gSearch[0]=0;Rebuild();}
            else ShowWindow(h,SW_HIDE);
            InvalidateRect(h,nullptr,FALSE);return 0;
        }
        if(w==VK_TAB){gGroup=(gGroup+1)%kGroups;gSearch[0]=0;gSearchOn=false;Rebuild();InvalidateRect(h,nullptr,FALSE);return 0;}
        if(w=='/'&&!gSearchOn){gSearchOn=true;Rebuild();InvalidateRect(h,nullptr,FALSE);return 0;}
        if(w==VK_UP)gSel=std::max(gSel-1,gScroll);
        else if(w==VK_DOWN)gSel=std::min(gSel+1,(int)gView.size()-1);
        else if(w==VK_PRIOR){gScroll=std::clamp(gScroll-kColRows,0,ScrollMax());gSel=std::max(gSel-kColRows,gScroll);}
        else if(w==VK_NEXT){gScroll=std::clamp(gScroll+kColRows,0,ScrollMax());gSel=std::min(gSel+kColRows,(int)gView.size()-1);}
        else if(w==VK_HOME){gScroll=0;gSel=0;}
        else if(w==VK_END){gScroll=ScrollMax();gSel=(int)gView.size()-1;}
        else if(w==VK_RETURN)ActIdx(gSel);
        else if(w==VK_LEFT||w==VK_RIGHT){
            if(gView.empty())return 0;
            Row&r=gRows[gView[gSel]];float d=(w==VK_RIGHT)?1.f:-1.f;
            if(r.p==&cfg.aimMode)cfg.aimMode=(cfg.aimMode+(d>0?1:2))%3;
            else if(r.p==&cfg.writeMode){cfg.writeMode^=1;gAngleOk=true;}
            else if(r.p==&cfg.fireMode)cfg.fireMode=(cfg.fireMode+(d>0?1:2))%3;
            else if(r.kind==5){cfg.edc=(cfg.edc+(d>0?1:2))%3;ApplyPreset();gGovHold=false;}
            else if(r.kind==6){SwitchProf(d>0?1:-1);gGovHold=false;}
            else if(r.kind==7)StoreBuild();
            else if(r.kind==8)CycleKey(&cfg.aimKey,kAimKeys,6,d>0?1:-1);
            else if(r.kind==9)CycleKey(&cfg.panicKey,kPanicKeys,5,d>0?1:-1);
            else if(r.kind==10)CycleKey(&cfg.menuKey,kMenuKeys,5,d>0?1:-1);
            else if(r.kind==11)RunProbe();
            else if(r.kind==12){cfg.logLvl=(cfg.logLvl+(d>0?1:2))%3;gLogLevel=cfg.logLvl;}
            else if(r.kind==15){SetCls((d>0)?(cfg.cls%3+1):((cfg.cls+1)%3+1));}
            else if(r.kind==21){cfg.boxStyle=(cfg.boxStyle+(d>0?1:2))%3;}
            else if(r.kind==22){cfg.boneSel=(cfg.boneSel+(d>0?1:3))%4;}
            else if(r.kind==27){CreateThread(nullptr,0,UpdThread,nullptr,0,nullptr);Toast("Quelle wird geprueft");}
            else if(r.kind==1){float*f=(float*)r.p;*f=std::clamp(*f+d*r.st,r.lo,r.hi);if(r.p==&cfg.headPct)gGovHold=true;}
            else if(r.kind==0){bool*b=(bool*)r.p;*b=!*b;if(r.p==&cfg.cham&&!cfg.cham)ChamRestore();}
        }
        if(gSel<gScroll)gScroll=gSel;
        if(gSel>=gScroll+kColRows*2)gScroll=gSel-kColRows*2+1;
        gScroll=std::clamp(gScroll,0,ScrollMax());
        InvalidateRect(h,nullptr,FALSE);return 0;
    }
    return DefWindowProc(h,m,w,l);
}

LRESULT CALLBACK OverProc(HWND h,UINT m,WPARAM w,LPARAM l){
    switch(m){
    case WM_PAINT:{PAINTSTRUCT ps;HDC dc=BeginPaint(h,&ps);DrawOverlay(dc);EndPaint(h,&ps);return 0;}
    case WM_DISPLAYCHANGE:{gFontSize=0;UpdateScreen();return 0;}
    case WM_DPICHANGED:{gFontSize=0;UpdateScreen();return 0;}
    case WM_ERASEBKGND:return 1;
    }
    return DefWindowProc(h,m,w,l);
}

// Stufe C1: Waechter, wenn das Spiel hart wegfaellt
DWORD WINAPI GameWatch(LPVOID){
    while(true){
        if(gH&&WaitForSingleObject(gH,0)==WAIT_OBJECT_0){
            Log(L_ERR,"Spielprozess weg, Werte zurueck");
            RestoreAll();ChamRestore();RecClose();ReportSession();
            PostQuitMessage(0);return 0;
        }
        Sleep(500);
    }
}

// ---------------- Aim-Thread ----------------
DWORD WINAPI AimThread(LPVOID){
    POINT last{};
    DWORD lastMove=0,lastFly=0;
    DWORD nextTick=GetTickCount();
    DWORD trigAt=0;bool trigArmed=false;
    int wrTick=0;
    while(true){
        if(cfg.frameHz){
            int iv=1000/cfg.frameHz;
            DWORD now=GetTickCount();
            if((int)(now-nextTick)<0)Sleep((DWORD)((int)(nextTick-now)));
            nextTick+=iv;
            if((int)(GetTickCount()-nextTick)>iv*2)nextTick=GetTickCount();
        }else Sleep(2);

        if(gPanic||!gReady||!cfg.aim||cfg.aimMode==0){if(gFire.held)ReleaseF();gLocked=0;trigArmed=false;gEngage=0;gLostAt=0;continue;}
        if(!(GetAsyncKeyState(cfg.aimKey)&0x8000)){if(gFire.held)ReleaseF();gLocked=0;trigArmed=false;gEngage=0;gLostAt=0;continue;}
        Ctx c;if(!Fetch(c))continue;
        ApplyWeapon();
        QuickScope(c);
        gAmmoOk=AmmoReady(c.ls);
        DWORD now=GetTickCount();
        if(cfg.fly&&!InVehicle(c)){FlyStep(c,now-lastFly);lastFly=now;}
        if(InVehicle(c)){VehTick(c);continue;}

        POINT cur;GetCursorPos(&cur);
        if(cur.x!=last.x||cur.y!=last.y){last=cur;lastMove=GetTickCount();}
        bool idle=(GetTickCount()-lastMove)>60;

        int n=Build(c,gSw,gSh);
        Cand*t=Pick(n);
        if(!t){if(gFire.held)ReleaseF();trigArmed=false;gEngage=0;if(!gLostAt)gLostAt=GetTickCount();continue;}
        gAimPos=t->pos;
        if(!gEngage){
            DWORD gap=gLostAt?GetTickCount()-gLostAt:0xFFFFFFFF;
            bool fresh=(gap>350);
            gLostAt=0;
            gHum.t=t->sol;
            if(fresh){
                RollVar();gHum.bone=PickBone();gHum.acq=GetTickCount();
                static DWORD govAt=0;
                // B5: Handwert haelt den Governor still
                if(!gGovHold&&cfg.kills>=10&&GetTickCount()-govAt>20000){
                    govAt=GetTickCount();float hs=HsR();
                    if(hs>45.f&&cfg.headPct>20)cfg.headPct--;
                    else if(hs<32.f&&cfg.headPct<60)cfg.headPct++;
                }
            }else{
                gHum.acq=GetTickCount()-(DWORD)cfg.react;
            }
        }
        ++gEngage;
        if(gSkip){if(gFire.held)ReleaseF();trigArmed=false;continue;}
        if(GetTickCount()-gHum.acq<(DWORD)cfg.react)continue;

        Ball b=ResolveBall(c.ls);
        V3 org=MuzzleOrigin(c);
        V3 aim=t->pos;
        if(b.ok&&cfg.aimMode){V3 tv=RD<V3>(t->sol+O.SE_Vel);aim=Predict(t->pos,tv,org,b);}
        float fat=Fatigue();
        float jit=cfg.jitter*(1.f+fat*0.8f);
        float jx=(Rnd()-0.5f)*jit,jy=(Rnd()-0.5f)*jit;

        if(cfg.rec){
            V3 d0{aim.x-org.x,aim.y-org.y,aim.z-org.z};float l0=maxf(Len(d0),0.001f);
            RecLine(org,aim,RD<V3>(t->sol+O.SE_Vel),b.spd,b.grv,atan2f(d0.x,d0.z),-asinf(d0.y/l0));
        }

        if(cfg.recComp){
            uptr sw=RD<uptr>(c.ls+O.SE_Wep);
            if(VObj(sw)){
                uptr wep=RD<uptr>(sw+O.SW_Wep);
                if(VObj(wep)){
                    float r0=RD<float>(wep+O.WE_Rec1);
                    if(r0>0.f&&r0<20.f&&gFire.shots>gLastShots)
                        gRecAcc+=r0*(float)(gFire.shots-gLastShots);
                    gLastShots=gFire.shots;
                    gRecAcc*=0.94f;
                    if(gRecAcc>0.01f)aim.y-=gRecAcc*cfg.recAmt*0.0174533f;
                }
            }
        }

        POINT aimPx{};bool aimOn=W2S(aim,c.vp,gSw,gSh,aimPx);
        float pixErr=aimOn?hypotf((float)(aimPx.x-gSw/2),(float)(aimPx.y-gSh/2)):9999.f;
        gLastPix=pixErr;

        float blend=idle?cfg.blendIdle:cfg.blendMove;
        if(gFire.held)blend=minf(blend,0.6f);
        if(!cfg.writeAuto)blend*=0.85f;
        blend*=1.f-fat*0.25f;
        if(cfg.fitts){
            if(pixErr>60.f&&Rnd()<0.35f)blend*=1.f+cfg.overshoot;
            if(pixErr<6.f)blend*=0.55f;
        }

        bool mousePath=(!cfg.writeMode)||(!gAngleOk)||gSuspend;
        float dead=0.35f*Zoom(c.vp);
        bool writeOk=(pixErr>dead);
        if(gSuspend){++wrTick;if(wrTick&1)writeOk=false;}
        // B6: Spectator hat uns im Blick, die ersten drei Sekunden ganz aus
        if(gSpecOnUs&&GetTickCount()-gSpecOnUsAt<3000)writeOk=false;
        if(writeOk){
            if(!mousePath){
                V3 off{jx*0.02f,jy*0.02f,0.f};
                AimAngles(c.ls,org,{aim.x+off.x,aim.y+off.y,aim.z},blend,900.f);
            }else if(aimOn){
                AimMouse((float)(aimPx.x-gSw/2)+jx,(float)(aimPx.y-gSh/2)+jy,Zoom(c.vp));
            }
        }

        bool conv=pixErr<(float)cfg.trigPx;
        if(cfg.trig&&conv&&gAmmoOk&&!gSuspend){
            if(!trigArmed){trigArmed=true;trigAt=GetTickCount();}
            else if(GetTickCount()-trigAt>=(DWORD)cfg.trigDelay){
                if(!PlayerFiring()){PressF();Sleep(15);ReleaseF();}
                trigArmed=false;
            }
        }else trigArmed=false;

        if(cfg.fireMode==1){
            if(pixErr<3.5f&&!PlayerFiring()&&gAmmoOk){PressF();Sleep(15);ReleaseF();Sleep(200);}
        }else if(cfg.fireMode==2){
            if(pixErr>=3.5f||!gAmmoOk){if(gFire.held)ReleaseF();}
            else if(gFire.held){if(++gFire.shots>=Burst(Classify(b)))ReleaseF();}
            else if(GetTickCount()-gFire.rel>=180)PressF();
        }
    }
}

// ---------------- Start ----------------
int main(int argc,char**argv){
    for(int i=1;i<argc;++i){
        if(!strcmp(argv[i],"--selftest"))return RunSelfTest(stdout);
        if(!strcmp(argv[i],"--hwid"))return RunHwid(0);
        if(!strcmp(argv[i],"--hwid-backup"))return RunHwid(1);
        if(!strcmp(argv[i],"--hwid-reset"))return RunHwid(2);
        if(!strcmp(argv[i],"--update")){LoadCfg();DoUpdate(false);return 0;}
    }
    for(int i=1;i<argc;++i){
        if(!strcmp(argv[i],"--collect"))return RunCollect();
        if(!strcmp(argv[i],"--probe"))return RunProbe();
        if(!strcmp(argv[i],"--scan"))return RunScan();
        if(!strcmp(argv[i],"--replay"))return RunReplay();
        if(!strcmp(argv[i],"--calib"))return RunCalib();
        if(!strcmp(argv[i],"--check")){bool a=Attach();printf(a?"check ok  ray=%s  build=%08lX\n":"check FEHLER\n",gRayOk?"an":"aus",gBuild);return a?0:1;}
    }
    LoadCfg();
    SetProcessDPIAware();
    if(!Attach()){MessageBoxA(nullptr,"bf4.exe nicht gefunden.","BF4",MB_ICONERROR);return 1;}
    gLogLevel=cfg.logLvl;
    SetUnhandledExceptionFilter(CrashFilter);
    UpdateScreen();
    DirtyLoad();
    atexit(RestoreAll);
    atexit(ReportSession);
    SetConsoleCtrlHandler([](DWORD)->BOOL{RestoreAll();ChamRestore();RecClose();ReportSession();return FALSE;},TRUE);
    gSession=GetTickCount();gStarted=gSession;

    WNDCLASSA wo{};wo.lpfnWndProc=OverProc;wo.hInstance=GetModuleHandleA(nullptr);
    wo.lpszClassName="BFO";wo.hCursor=LoadCursor(nullptr,IDC_ARROW);RegisterClassA(&wo);
    gOver=CreateWindowExA(WS_EX_TOPMOST|WS_EX_LAYERED|WS_EX_TRANSPARENT|WS_EX_TOOLWINDOW,
        "BFO","",WS_POPUP,gMon.left,gMon.top,gSw,gSh,nullptr,nullptr,wo.hInstance,nullptr);
    SetLayeredWindowAttributes(gOver,RGB(0,0,0),0,LWA_COLORKEY);
    ShowWindow(gOver,SW_SHOW);
    if(cfg.streamproof)SetWindowDisplayAffinity(gOver,WDA_EXCLUDEFROMCAPTURE);

    WNDCLASSA wm{};wm.lpfnWndProc=MenuProc;wm.hInstance=wo.hInstance;wm.lpszClassName="BFM";
    wm.hCursor=LoadCursor(nullptr,IDC_ARROW);wm.hbrBackground=CreateSolidBrush(RGB(24,26,28));
    RegisterClassA(&wm);
    gMenu=CreateWindowExA(WS_EX_TOPMOST,"BFM","BF4",WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU,
        60,60,540,500,nullptr,nullptr,wm.hInstance,nullptr);
    BuildRows();ShowWindow(gMenu,SW_SHOW);

    gReady=true;
    if(cfg.rec)RecOpen();
    if(cfg.autoUpd)CreateThread(nullptr,0,UpdThread,nullptr,0,nullptr);
    CreateThread(nullptr,0,AimThread,nullptr,0,nullptr);
    CreateThread(nullptr,0,GameWatch,nullptr,0,nullptr);

    bool lastM=false,lastP=false,lastT=false;DWORD lastScr=0;
    MSG msg;
    for(;;){
        while(PeekMessage(&msg,nullptr,0,0,PM_REMOVE)){TranslateMessage(&msg);DispatchMessage(&msg);}
        if(GetTickCount()-lastScr>2000){lastScr=GetTickCount();UpdateScreen();}
        bool m=GetAsyncKeyState(cfg.menuKey)&0x8000;
        if(m&&!lastM)ShowWindow(gMenu,IsWindowVisible(gMenu)?SW_HIDE:SW_SHOW);
        lastM=m;
        bool pk=GetAsyncKeyState(cfg.panicKey)&0x8000;
        if(pk&&!lastP){gPanic=!gPanic;if(gPanic){RestoreAll();ChamRestore();if(gFire.held)ReleaseF();}}
        lastP=pk;
        bool tk=GetAsyncKeyState(cfg.tpKey)&0x8000;
        if(tk&&!lastT){if(TeleportTo(gAimPos))Toast("Teleport");else Toast("kein Ziel");}
        lastT=tk;
        if(cfg.specAuto){
            if(gSpec>0&&GetTickCount()-gSpecSeen<3000){
                cfg.vis=true;
                if(cfg.dmgOn&&!gDmgAuto){cfg.dmgOn=false;gDmgAuto=true;RestoreAll();}
            }else if(gSpec==0&&GetTickCount()-gSpecSeen>10000){
                cfg.vis=false;
                if(gDmgAuto){cfg.dmgOn=true;gDmgAuto=false;}
            }
        }
        gSuspend=cfg.specSuspend&&gSpec>0&&GetTickCount()-gSpecSeen<5000;
        InvalidateRect(gOver,nullptr,FALSE);
        Sleep(8);
    }
}
