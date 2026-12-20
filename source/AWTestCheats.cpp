#include "AWTestCheats.h"

#if AW_TEST_CHEATS
#include "AWBuildInfo.h"
#include "AWCheatDetection.h"
#include "AWCombatState.h"
#include "AWFonts.h"
#include "AWGame.h"
#include "AWHitFeedback.h"
#include "AWInput.h"
#include "AWLanguage.h"
#include "AWRoster.h"
#include "Camera/CameraComponent.h"
#include "Camera/PlayerCameraManager.h"
#include "Components/CapsuleComponent.h"
#include "Engine/Canvas.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/PlayerState.h"
#include "InputKeyEventArgs.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "Misc/App.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Components/MeshComponent.h"
#include "Engine/NetConnection.h"
#include "EngineUtils.h"
#include "GameFramework/GameStateBase.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "AWGrassSpear.h"
#include "AWResinRocket.h"
#include "AWSeekingFly.h"

// Own namespace: the release build joins several source files, and these short names must not meet those of the game.
namespace AWTestCheats
{
namespace Inner{}
using namespace Inner;
}

namespace AWTestCheats::Inner
{
enum ECheat : int32
{
 Profile,
 Aimbot, AimKey, AimFov, AimSmooth, AimBone, AimPriority, AimWalls, SilentAim, AimHuman, AimLead, AutoFire, TriggerBot, TriggerDelay,
 Boxes, Glow, Names, HealthBars, Distances, SnapLines, Trails, Paths, Skills, Radar, Spectators, NoFlash, FovCircle, Crosshair, FieldOfView, SpeedMeter,
 BunnyHop, AutoStrafe, Speed, AntiAim, FakeLag,
 AutoDodge, AutoHeal, AutoUltimate, AutoMelee, CheatCount
};

struct FCheatOption
{
 const TCHAR* Id;
 const TCHAR* Group;
 const TCHAR* English;
 const TCHAR* German;
 float Value, Minimum, Maximum, Step;
 const TCHAR* Choices;   // names separated by |, instead of a number
 float Default=0.f;
};

const TCHAR* OnOff=TEXT("off|on");
FCheatOption Options[CheatCount]={
 {TEXT("profile"),TEXT("GENERAL"),TEXT("Profile"),TEXT("Profil"),0,0,2,1,TEXT("own|quiet|everything")},
 {TEXT("aimbot"),TEXT("AIM"),TEXT("Aimbot"),TEXT("Aimbot"),0,0,1,1,OnOff},
 {TEXT("aimkey"),TEXT("AIM"),TEXT("Active"),TEXT("Aktiv"),0,0,2,1,TEXT("while firing|Alt key|always")},
 {TEXT("aimfov"),TEXT("AIM"),TEXT("Field (degrees)"),TEXT("Bereich (Grad)"),30,2,180,2,nullptr},
 {TEXT("aimsmooth"),TEXT("AIM"),TEXT("Smoothing"),TEXT("Glättung"),1,1,30,1,nullptr},
 {TEXT("aimbone"),TEXT("AIM"),TEXT("Target"),TEXT("Ziel"),0,0,1,1,TEXT("head|body")},
 {TEXT("aimpriority"),TEXT("AIM"),TEXT("Choose enemy"),TEXT("Gegnerwahl"),0,0,3,1,TEXT("crosshair|weakest|nearest|support")},
 {TEXT("aimwalls"),TEXT("AIM"),TEXT("Aim through walls"),TEXT("Durch Wände zielen"),0,0,1,1,OnOff},
 {TEXT("silent"),TEXT("AIM"),TEXT("Silent aim"),TEXT("Silent Aim (Blick bleibt)"),0,0,1,1,OnOff},
 {TEXT("human"),TEXT("AIM"),TEXT("Human aim"),TEXT("Menschliches Zielen"),0,0,1,1,OnOff},
 {TEXT("lead"),TEXT("AIM"),TEXT("Lead slow shots"),TEXT("Vorhalten"),1,0,1,1,OnOff},
 {TEXT("autofire"),TEXT("AIM"),TEXT("Auto fire"),TEXT("Automatisch feuern"),0,0,1,1,OnOff},
 {TEXT("trigger"),TEXT("AIM"),TEXT("Trigger bot"),TEXT("Triggerbot"),0,0,1,1,OnOff},
 {TEXT("triggerdelay"),TEXT("AIM"),TEXT("Trigger delay (ms)"),TEXT("Trigger-Verzögerung (ms)"),0,0,300,10,nullptr},
 {TEXT("box"),TEXT("VISUALS"),TEXT("Boxes"),TEXT("Rahmen"),1,0,1,1,OnOff},
 {TEXT("glow"),TEXT("VISUALS"),TEXT("Glowing enemies"),TEXT("Leuchtende Gegner"),0,0,1,1,OnOff},
 {TEXT("name"),TEXT("VISUALS"),TEXT("Name and class"),TEXT("Name und Klasse"),1,0,1,1,OnOff},
 {TEXT("health"),TEXT("VISUALS"),TEXT("Health"),TEXT("Leben"),1,0,1,1,OnOff},
 {TEXT("distance"),TEXT("VISUALS"),TEXT("Distance"),TEXT("Entfernung"),1,0,1,1,OnOff},
 {TEXT("lines"),TEXT("VISUALS"),TEXT("Lines to enemies"),TEXT("Linien zu Gegnern"),0,0,1,1,OnOff},
 {TEXT("trails"),TEXT("VISUALS"),TEXT("Trails"),TEXT("Laufspuren"),0,0,1,1,OnOff},
 {TEXT("paths"),TEXT("VISUALS"),TEXT("Flight paths"),TEXT("Flugbahnen"),0,0,1,1,OnOff},
 {TEXT("skills"),TEXT("VISUALS"),TEXT("Cooldowns and disguise"),TEXT("Abklingzeiten und Tarnung"),1,0,1,1,OnOff},
 {TEXT("radar"),TEXT("VISUALS"),TEXT("Radar with all enemies"),TEXT("Radar mit allen Gegnern"),1,0,1,1,OnOff},
 {TEXT("spectators"),TEXT("VISUALS"),TEXT("Spectator list"),TEXT("Zuschauerliste"),0,0,1,1,OnOff},
 {TEXT("noflash"),TEXT("VISUALS"),TEXT("No flash"),TEXT("Keine Blendung"),0,0,1,1,OnOff},
 {TEXT("fovcircle"),TEXT("VISUALS"),TEXT("Show aim field"),TEXT("Zielbereich zeigen"),1,0,1,1,OnOff},
 {TEXT("crosshair"),TEXT("VISUALS"),TEXT("Fixed crosshair"),TEXT("Festes Fadenkreuz"),0,0,1,1,OnOff},
 {TEXT("fov"),TEXT("VISUALS"),TEXT("Field of view (0 = game)"),TEXT("Sichtfeld (0 = Spiel)"),0,0,140,10,nullptr},
 {TEXT("speedmeter"),TEXT("VISUALS"),TEXT("Show own speed"),TEXT("Eigenes Tempo zeigen"),0,0,1,1,OnOff},
 {TEXT("bhop"),TEXT("MOVEMENT"),TEXT("Bunny hop (hold jump)"),TEXT("Bunnyhop (Sprung halten)"),0,0,1,1,OnOff},
 {TEXT("strafe"),TEXT("MOVEMENT"),TEXT("Auto strafe"),TEXT("Automatisches Strafen"),0,0,1,1,OnOff},
 {TEXT("speed"),TEXT("MOVEMENT"),TEXT("Speed hack (percent)"),TEXT("Schneller laufen (Prozent)"),100,100,300,10,nullptr},
 {TEXT("antiaim"),TEXT("MOVEMENT"),TEXT("Anti-aim"),TEXT("Anti-Aim"),0,0,2,1,TEXT("off|spin|jitter")},
 {TEXT("fakelag"),TEXT("MOVEMENT"),TEXT("Fake lag (ms)"),TEXT("Fake Lag (ms)"),0,0,400,20,nullptr},
 {TEXT("autododge"),TEXT("SKILLS"),TEXT("Dodge when hit"),TEXT("Ausweichen bei Treffer"),0,0,1,1,OnOff},
 {TEXT("autoheal"),TEXT("SKILLS"),TEXT("Heal when low"),TEXT("Heilen bei wenig Leben"),0,0,1,1,OnOff},
 {TEXT("autoult"),TEXT("SKILLS"),TEXT("Ultimate on sight"),TEXT("Ultimate bei Sicht"),0,0,1,1,OnOff},
 {TEXT("automelee"),TEXT("SKILLS"),TEXT("Melee up close"),TEXT("Nahkampf in Reichweite"),0,0,1,1,OnOff},
};

int32 HotKeys[CheatCount];   // number pad key of each function, -1 for none
bool MenuOpen=false, Panic=false, Firing=false, HeldJump=false;
int32 Row=0;
double OnTargetSince=-1.;
float LastYaw=0.f;
TWeakObjectPtr<AAWAnt> AimTarget;
TWeakObjectPtr<APlayerCameraManager> LockedCamera;

bool On(ECheat Cheat){return Options[Cheat].Value>0.f;}

void SetOptions(const FString& List)
{
 TArray<FString> Parts;
 List.ParseIntoArray(Parts,TEXT(","));
 for(const FString& Part:Parts){
  FString Id,Value;
  if(!Part.Split(TEXT("="),&Id,&Value)){Id=Part;Value=TEXT("1");}
  for(FCheatOption& Option:Options)
   if(Id.Equals(Option.Id,ESearchCase::IgnoreCase))Option.Value=FMath::Clamp(FCString::Atof(*Value),Option.Minimum,Option.Maximum);
 }
}

// Automated tests: -awcheats=aimbot=1,aimkey=2,speed=150
void LoadSettings();

void ReadCommandLine()
{
 static bool Done=false;
 if(Done)return;
 Done=true;
 for(FCheatOption& Option:Options)Option.Default=Option.Value;
 FString List;
 for(int32& Key:HotKeys)Key=-1;
 if(FParse::Value(FCommandLine::Get(),TEXT("awcheats="),List,false))SetOptions(List);
 else if(!FApp::IsUnattended())LoadSettings();
}

bool IsEnemy(const AAWAnt& Own,const AAWAnt* Other)
{
 return IsValid(Other) && Other!=&Own && Other->Team!=Own.Team && Other->Health>0.f && Other->RespawnTime<=0.f && Other->TravelRemaining<=0.f;
}

FVector AimPoint(const AAWAnt& Enemy)
{
 return On(AimBone)?Enemy.GetActorLocation():AWHitFeedback::HeadZone(Enemy).Center;
}

bool Visible(const AAWAnt& Own,const AAWAnt& Enemy,FVector Eye,FVector At)
{
 FCollisionQueryParams Query(SCENE_QUERY_STAT(AWTestCheatSight),false,&Own);
 Query.AddIgnoredActor(&Enemy);
 return !Own.GetWorld()->LineTraceTestByChannel(Eye,At,ECC_Visibility,Query);
}

double Angle(FVector A,FVector B)
{
 return FMath::RadiansToDegrees(FMath::Acos(FMath::Clamp(FVector::DotProduct(A.GetSafeNormal(),B.GetSafeNormal()),-1.,1.)));
}

void SetFiring(AAWAnt& Own,bool Wanted)
{
 if(Wanted){
  if(!Own.FireHeld)Own.StartAttack();
  Firing=true;
 }else if(Firing){
  Firing=false;
  Own.StopAttack();
 }
}

void RemoveGlow();
bool NetworkActive=false;       // set while the cheats work, see AWTestCheatsNetwork.inl
bool SilentTarget=false;        // the view the server gets differs from the own one

void Release(AAWAnt& Own)
{
 SetFiring(Own,false);
 AimTarget.Reset();
 OnTargetSince=-1.;
 Own.CustomTimeDilation=1.f;
 SilentTarget=false;
 NetworkActive=false;
 RemoveGlow();
 if(LockedCamera.IsValid()){LockedCamera->UnlockFOV();LockedCamera.Reset();}
}

#include "AWTestCheatsAim.inl"

void TickMovement(AAWAnt& Own,APlayerController& PC,float Dt)
{
 auto* Move=Own.GetCharacterMovement();
 const auto* Input=UAWInput::ForPawn(Own);
 const bool JumpHeld=HeldJump || PC.IsInputKeyDown(Input?Input->Key(EAWControl::Jump):EKeys::SpaceBar);
 const float Yaw=PC.GetControlRotation().Yaw;
 const float Turn=FRotator::NormalizeAxis(Yaw-LastYaw);
 LastYaw=Yaw;
 const bool Walks=!AWRoster::Get(Own.ClassIndex).Flies;
 if(On(BunnyHop) && JumpHeld && Walks && Move->IsMovingOnGround()){Own.StopJumping();Own.Jump();}
 // Air strafing: press sideways into the direction the mouse turns.
 if(On(AutoStrafe) && Walks && Move->IsFalling() && FMath::Abs(Turn)>.05f)
  Own.AddMovementInput(FRotationMatrix(FRotator(0,Yaw,0)).GetUnitAxis(EAxis::Y),FMath::Sign(Turn));
 // Speed hack: the client runs its own time faster and reports more movement time than has passed.
 Own.CustomTimeDilation=Options[Speed].Value/100.f;
}

FString ValueText(const FCheatOption& Option)
{
 if(!Option.Choices)return FString::FromInt(FMath::RoundToInt(Option.Value));
 TArray<FString> Names;
 FString(Option.Choices).ParseIntoArray(Names,TEXT("|"));
 const int32 Index=FMath::RoundToInt(Option.Value);
 if(!Names.IsValidIndex(Index))return FString();
 static const TMap<FString,FString> German={{TEXT("off"),TEXT("aus")},{TEXT("on"),TEXT("an")},{TEXT("head"),TEXT("Kopf")},{TEXT("body"),TEXT("Körper")},
  {TEXT("while firing"),TEXT("beim Schießen")},{TEXT("Alt key"),TEXT("Alt-Taste")},{TEXT("always"),TEXT("immer")},
  {TEXT("own"),TEXT("eigenes")},{TEXT("quiet"),TEXT("unauffällig")},{TEXT("everything"),TEXT("alles")},{TEXT("crosshair"),TEXT("am Fadenkreuz")},
  {TEXT("weakest"),TEXT("schwächster")},{TEXT("nearest"),TEXT("nächster")},{TEXT("support"),TEXT("Heiler zuerst")},{TEXT("spin"),TEXT("drehen")},{TEXT("jitter"),TEXT("zucken")}};
 const FString* Translated=AWLanguage::German()?German.Find(Names[Index]):nullptr;
 return Translated?*Translated:Names[Index];
}

const FLinearColor Accent(1.f,.55f,.1f), White(.95f,.95f,.95f), Seen(.3f,1.f,.35f), Hidden(1.f,.3f,.25f);

struct FPainter
{
 AAWHUD& HUD;
 UCanvas& Canvas;
 float S;
 void Label(const FString& Value,float X,float Y,FLinearColor Color,float Size=1.f,bool Centered=false) const
 {
  float Width=0,Height=0;
  HUD.GetTextSize(Value,Width,Height,AWFonts::Medium(),Size*S);
  const float Left=Centered?X-Width*.5f:X;
  HUD.DrawText(Value,FLinearColor(0,0,0,.8f),Left+1,Y+1,AWFonts::Medium(),Size*S);
  HUD.DrawText(Value,Color,Left,Y,AWFonts::Medium(),Size*S);
 }
 void Frame(float X,float Y,float W,float H,FLinearColor Color) const
 {
  HUD.DrawLine(X,Y,X+W,Y,Color,1.5f);HUD.DrawLine(X,Y+H,X+W,Y+H,Color,1.5f);
  HUD.DrawLine(X,Y,X,Y+H,Color,1.5f);HUD.DrawLine(X+W,Y,X+W,Y+H,Color,1.5f);
 }
};

void DrawEnemies(const FPainter& P,const AAWAnt& Own,const AAWGame& Game,APlayerController& PC)
{
 FVector Eye;FRotator View;
 PC.GetPlayerViewPoint(Eye,View);
 for(AAWAnt* Enemy:Game.Ants){
  if(!IsEnemy(Own,Enemy))continue;
  const FVector At=Enemy->GetActorLocation();
  if(FVector::DotProduct(At-Eye,View.Vector())<=0.)continue;
  // Corners of the capsule on the screen
  const float R=Enemy->GetCapsuleComponent()->GetScaledCapsuleRadius(), H=Enemy->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
  FBox2D Box(ForceInit);
  for(int32 Corner=0;Corner<8;++Corner){
   const FVector Screen=P.HUD.Project(At+FVector(Corner&1?R:-R,Corner&2?R:-R,Corner&4?H:-H));
   Box+=FVector2D(Screen.X,Screen.Y);
  }
  const float X=Box.Min.X,Y=Box.Min.Y,W=Box.GetSize().X,T=Box.GetSize().Y,Mid=X+W*.5f;
  const FLinearColor Color=Visible(Own,*Enemy,Eye,At)?Seen:Hidden;
  if(On(Boxes))P.Frame(X,Y,W,T,Color);
  if(On(SnapLines))P.HUD.DrawLine(P.Canvas.SizeX*.5f,P.Canvas.SizeY,Mid,Y+T,Color,1.f);
  if(On(HealthBars) && Enemy->MaxHealth>0.f){
   const float Part=FMath::Clamp(Enemy->Health/Enemy->MaxHealth,0.f,1.f);
   P.HUD.DrawRect(FLinearColor(0,0,0,.7f),X-7,Y,4,T);
   P.HUD.DrawRect(FMath::Lerp(Hidden,Seen,Part),X-7,Y+T*(1.f-Part),4,T*Part);
  }
  if(On(Names)){
   const auto* State=Enemy->GetPlayerState<APlayerState>();
   const FString Class=AWLanguage::Text(Enemy->ClassName(Enemy->ClassIndex));
   P.Label(State?State->GetPlayerName()+TEXT(" · ")+Class:Class,Mid,Y-18*P.S,White,.75f,true);
  }
  float Below=Y+T+2;
  if(On(Distances)){
   P.Label(FString::Printf(TEXT("%.0f m · %.0f"),FVector::Dist(Eye,At)*.01,Enemy->Health),Mid,Below,White,.7f,true);
   Below+=15*P.S;
  }
  if(On(Skills)){
   FString Line=FString::Printf(TEXT("ult %.0f%%"),Enemy->UltimateCharge);
   if(Enemy->SkillCooldown>0.f)Line+=FString::Printf(TEXT(" · 2nd %.0fs"),Enemy->SkillCooldown);
   if(Enemy->MovementCooldown>0.f)Line+=FString::Printf(TEXT(" · move %.0fs"),Enemy->MovementCooldown);
   if(Enemy->IsDisguised())Line+=TEXT(" · DISGUISED");
   if(Enemy->CombatPlayer.Concealed || Enemy->PersonalCloakTime>0.f)Line+=TEXT(" · CLOAKED");
   P.Label(Line,Mid,Below,Accent,.65f,true);
  }
 }
}

void DrawRadar(const FPainter& P,const AAWAnt& Own,const AAWGame& Game,float Yaw)
{
 const float Half=85*P.S,X=24*P.S+Half,Y=P.Canvas.SizeY*.42f;
 P.HUD.DrawRect(FLinearColor(0,0,0,.55f),X-Half,Y-Half,Half*2,Half*2);
 P.Frame(X-Half,Y-Half,Half*2,Half*2,Accent);
 P.HUD.DrawRect(White,X-2,Y-2,4,4);
 for(const AAWAnt* Enemy:Game.Ants){
  if(!IsEnemy(Own,Enemy))continue;
  const FVector To=FRotator(0,-Yaw,0).RotateVector(Enemy->GetActorLocation()-Own.GetActorLocation())/6000.*Half;
  P.HUD.DrawRect(Hidden,X+FMath::Clamp(float(To.Y),-Half+3,Half-3)-3,Y-FMath::Clamp(float(To.X),-Half+3,Half-3)-3,6,6);
 }
}

#include "AWTestCheatsVisuals.inl"

FString GroupTitle(const TCHAR* Group)
{
 if(!AWLanguage::German())return Group;
 static const TMap<FString,FString> Titles={{TEXT("GENERAL"),TEXT("ALLGEMEIN")},{TEXT("AIM"),TEXT("ZIELEN")},{TEXT("VISUALS"),TEXT("ANZEIGEN")},
  {TEXT("MOVEMENT"),TEXT("BEWEGUNG")},{TEXT("SKILLS"),TEXT("FÄHIGKEITEN")}};
 const FString* Found=Titles.Find(Group);
 return Found?*Found:FString(Group);
}

void DrawMenu(const FPainter& P)
{
 const bool German=AWLanguage::German();
 const float X=P.Canvas.SizeX-410*P.S,W=385*P.S,RowHeight=FMath::Min(21*P.S,(P.Canvas.SizeY-60*P.S)/(CheatCount+10));   // all rows have to fit
 float Y=24*P.S;
 P.HUD.DrawRect(FLinearColor(.02f,.02f,.03f,.92f),X,Y,W,RowHeight*(CheatCount+9));
 P.Frame(X,Y,W,RowHeight*(CheatCount+9),Accent);
 P.Label(TEXT("ANT WARS MULTI-HACK"),X+12*P.S,Y+6*P.S,Accent,1.f);
 Y+=RowHeight*1.6f;
 const TCHAR* Group=nullptr;
 for(int32 Index=0;Index<CheatCount;++Index){
  const auto& Option=Options[Index];
  if(!Group || FCString::Strcmp(Group,Option.Group)){
   Group=Option.Group;
   P.Label(GroupTitle(Group),X+12*P.S,Y,Accent,.8f);
   Y+=RowHeight;
  }
  if(Index==Row)P.HUD.DrawRect(FLinearColor(1.f,.55f,.1f,.25f),X+6*P.S,Y-2*P.S,W-12*P.S,RowHeight);
  const bool Active=Option.Choices==OnOff?Option.Value>0.f:Option.Value!=Option.Default;
  P.Label(German?Option.German:Option.English,X+22*P.S,Y,Index==Row?White:FLinearColor(.75f,.75f,.75f),.8f);
  P.Label(ValueText(Option),X+255*P.S,Y,Active?Seen:White,.8f);
  if(HotKeys[Index]>=0)P.Label(FString::Printf(TEXT("[%d]"),HotKeys[Index]),X+355*P.S,Y,Accent,.8f);
  Y+=RowHeight;
 }
 P.Label(German?TEXT("Pfeiltasten: wählen und ändern · Einfg: Menü · Entf: alles aus/an"):
                TEXT("Arrow keys: select and change · Ins: menu · Del: all off/on"),X+12*P.S,Y+3*P.S,White,.7f);
 P.Label(German?TEXT("Ziffernblock 0–9: Taste für die gewählte Funktion festlegen"):
                TEXT("Number pad 0-9: set the key for the selected function"),X+12*P.S,Y+RowHeight,White,.7f);
}
}

#include "AWTestCheatsNetwork.inl"

namespace AWTestCheats::Inner
{
#include "AWTestCheatsProfiles.inl"
}


bool AWTestCheats::Allowed(const UWorld* World)
{
 if(!World)return false;
 if(World->GetNetMode()==NM_Standalone)return true;
 return World->GetNetMode()==NM_Client?AWCheatDetection::MultiHackAllowedBy(*World):AWCheatDetection::MultiHackAllowed();
}

void AWTestCheats::Tick(AAWAnt& Own,float DeltaTime)
{
 if(!Own.IsLocallyControlled() || !Own.IsPlayerControlled())return;
 ReadCommandLine();
 auto* PC=Cast<APlayerController>(Own.GetController());
 const auto* Game=AAWGame::ForWorld(Own.GetWorld());
 if(!PC || !Game || Panic || !Allowed(Own.GetWorld()) || Own.Health<=0.f || Own.RespawnTime>0.f || Own.SelectionMenuOpen()){
  Release(Own);
  return;
 }
 const float Dt=Own.GetWorld()->GetDeltaSeconds();
 TickAim(Own,*PC,*Game,Dt);
 TickMovement(Own,*PC,Dt);
 TickSkills(Own,*PC,*Game);
 TickNetwork(Own);
 TickGlow(Own,*Game,*PC);
 TickTrails(Own,*Game);
 if(On(NoFlash))Own.DazzleTime=0.f;
 if(auto* Camera=PC->PlayerCameraManager.Get()){
  if(Options[FieldOfView].Value>=60.f && !Own.Scoped && !Own.Binoculars){Camera->SetFOV(Options[FieldOfView].Value);LockedCamera=Camera;}
  else if(LockedCamera.IsValid()){LockedCamera->UnlockFOV();LockedCamera.Reset();}
 }
}

void AWTestCheats::Draw(AAWHUD& HUD,UCanvas& Canvas,AAWAnt& Own)
{
 auto* PC=Cast<APlayerController>(Own.GetController());
 const auto* Game=AAWGame::ForWorld(Own.GetWorld());
 if(!PC || !Game)return;
 const FPainter P{HUD,Canvas,FMath::Max(.6f,Canvas.SizeY/1080.f)};
 const bool German=AWLanguage::German();
 if(!Allowed(Own.GetWorld())){
  P.Label(German?TEXT("Multi-Hack: auf diesem Server gesperrt"):TEXT("Multi-Hack: blocked on this server"),Canvas.SizeX*.5f,4*P.S,White,.75f,true);
  return;
 }
 P.Label((German?TEXT("MULTI-HACK · Einfg: Menü · "):TEXT("MULTI-HACK · Ins: menu · "))+AWBuildInfo::Label(),24*P.S,Canvas.SizeY*.3f,Accent,.75f);
 if(!Panic && Own.Health>0.f && Own.RespawnTime<=0.f && !Own.SelectionMenuOpen()){
  DrawEnemies(P,Own,*Game,*PC);
  DrawTrails(P,Own,*Game,*PC);
  DrawPaths(P,Own,*Game,*PC);
  DrawNetwork(P,Own,*PC);
  if(On(Spectators))DrawSpectators(P,Own);
  if(On(Radar))DrawRadar(P,Own,*Game,PC->GetControlRotation().Yaw);
  const float X=Canvas.SizeX*.5f,Y=Canvas.SizeY*.5f;
  if(On(Aimbot) && On(FovCircle) && PC->PlayerCameraManager && Options[AimFov].Value<150.f){
   const float Radius=X*FMath::Tan(FMath::DegreesToRadians(Options[AimFov].Value*.5f))/
                      FMath::Tan(FMath::DegreesToRadians(PC->PlayerCameraManager->GetFOVAngle()*.5f));
   for(int32 I=0;I<48;++I){
    const float A=2.f*PI*I/48.f,B=2.f*PI*(I+1)/48.f;
    HUD.DrawLine(X+Radius*FMath::Cos(A),Y+Radius*FMath::Sin(A),X+Radius*FMath::Cos(B),Y+Radius*FMath::Sin(B),FLinearColor(1.f,.55f,.1f,.6f),1.f);
   }
  }
  if(On(SpeedMeter))P.Label(FString::Printf(TEXT("%.1f m/s"),Own.GetVelocity().Size2D()*Own.CustomTimeDilation*.01),X,Canvas.SizeY*.62f,Accent,1.5f,true);
  if(On(Crosshair)){HUD.DrawLine(X-9,Y,X+9,Y,Seen,2.f);HUD.DrawLine(X,Y-9,X,Y+9,Seen,2.f);}
 }
 if(MenuOpen)DrawMenu(P);
}

bool AWTestCheats::InputKey(UWorld* World,const FInputKeyEventArgs& Event)
{
 if(Event.Event!=IE_Pressed && Event.Event!=IE_Repeat)return false;
 if(Event.Key==EKeys::Insert){if(Event.Event==IE_Pressed){MenuOpen=!MenuOpen;if(!MenuOpen)SaveSettings();}return true;}
 if(Event.Key==EKeys::Delete){if(Event.Event==IE_Pressed)Panic=!Panic;return true;}
 if(!Allowed(World))return false;
 static const FKey Pad[]={EKeys::NumPadZero,EKeys::NumPadOne,EKeys::NumPadTwo,EKeys::NumPadThree,EKeys::NumPadFour,
                          EKeys::NumPadFive,EKeys::NumPadSix,EKeys::NumPadSeven,EKeys::NumPadEight,EKeys::NumPadNine};
 for(int32 Digit=0;Digit<10;++Digit)if(Event.Key==Pad[Digit]){
  if(MenuOpen){if(Event.Event==IE_Pressed)BindKey(Row,Digit);return true;}
  for(int32 Index=0;Index<CheatCount;++Index)if(HotKeys[Index]==Digit){if(Event.Event==IE_Pressed)Toggle(Index);return true;}
  return false;
 }
 if(!MenuOpen)return false;
 if(Event.Key==EKeys::Up){Row=(Row+CheatCount-1)%CheatCount;return true;}
 if(Event.Key==EKeys::Down){Row=(Row+1)%CheatCount;return true;}
 if(Event.Key!=EKeys::Left && Event.Key!=EKeys::Right)return false;
 Change(Row,Event.Key==EKeys::Right?1.f:-1.f);
 return true;
}
#endif
