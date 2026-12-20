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
 Aimbot, AimKey, AimFov, AimSmooth, AimBone, AimWalls, AutoFire, TriggerBot, TriggerDelay,
 Boxes, Names, HealthBars, Distances, SnapLines, Skills, Radar, NoFlash, FovCircle, Crosshair, FieldOfView, SpeedMeter,
 BunnyHop, AutoStrafe, Speed, CheatCount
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
 {TEXT("aimbot"),TEXT("AIM"),TEXT("Aimbot"),TEXT("Aimbot"),0,0,1,1,OnOff},
 {TEXT("aimkey"),TEXT("AIM"),TEXT("Active"),TEXT("Aktiv"),0,0,2,1,TEXT("while firing|Alt key|always")},
 {TEXT("aimfov"),TEXT("AIM"),TEXT("Field (degrees)"),TEXT("Bereich (Grad)"),30,2,180,2,nullptr},
 {TEXT("aimsmooth"),TEXT("AIM"),TEXT("Smoothing"),TEXT("Glättung"),1,1,30,1,nullptr},
 {TEXT("aimbone"),TEXT("AIM"),TEXT("Target"),TEXT("Ziel"),0,0,1,1,TEXT("head|body")},
 {TEXT("aimwalls"),TEXT("AIM"),TEXT("Aim through walls"),TEXT("Durch Wände zielen"),0,0,1,1,OnOff},
 {TEXT("autofire"),TEXT("AIM"),TEXT("Auto fire"),TEXT("Automatisch feuern"),0,0,1,1,OnOff},
 {TEXT("trigger"),TEXT("AIM"),TEXT("Trigger bot"),TEXT("Triggerbot"),0,0,1,1,OnOff},
 {TEXT("triggerdelay"),TEXT("AIM"),TEXT("Trigger delay (ms)"),TEXT("Trigger-Verzögerung (ms)"),0,0,300,10,nullptr},
 {TEXT("box"),TEXT("VISUALS"),TEXT("Boxes"),TEXT("Rahmen"),1,0,1,1,OnOff},
 {TEXT("name"),TEXT("VISUALS"),TEXT("Name and class"),TEXT("Name und Klasse"),1,0,1,1,OnOff},
 {TEXT("health"),TEXT("VISUALS"),TEXT("Health"),TEXT("Leben"),1,0,1,1,OnOff},
 {TEXT("distance"),TEXT("VISUALS"),TEXT("Distance"),TEXT("Entfernung"),1,0,1,1,OnOff},
 {TEXT("lines"),TEXT("VISUALS"),TEXT("Lines to enemies"),TEXT("Linien zu Gegnern"),0,0,1,1,OnOff},
 {TEXT("skills"),TEXT("VISUALS"),TEXT("Cooldowns and disguise"),TEXT("Abklingzeiten und Tarnung"),1,0,1,1,OnOff},
 {TEXT("radar"),TEXT("VISUALS"),TEXT("Radar with all enemies"),TEXT("Radar mit allen Gegnern"),1,0,1,1,OnOff},
 {TEXT("noflash"),TEXT("VISUALS"),TEXT("No flash"),TEXT("Keine Blendung"),0,0,1,1,OnOff},
 {TEXT("fovcircle"),TEXT("VISUALS"),TEXT("Show aim field"),TEXT("Zielbereich zeigen"),1,0,1,1,OnOff},
 {TEXT("crosshair"),TEXT("VISUALS"),TEXT("Fixed crosshair"),TEXT("Festes Fadenkreuz"),0,0,1,1,OnOff},
 {TEXT("fov"),TEXT("VISUALS"),TEXT("Field of view (0 = game)"),TEXT("Sichtfeld (0 = Spiel)"),0,0,140,10,nullptr},
 {TEXT("speedmeter"),TEXT("VISUALS"),TEXT("Show own speed"),TEXT("Eigenes Tempo zeigen"),0,0,1,1,OnOff},
 {TEXT("bhop"),TEXT("MOVEMENT"),TEXT("Bunny hop (hold jump)"),TEXT("Bunnyhop (Sprung halten)"),0,0,1,1,OnOff},
 {TEXT("strafe"),TEXT("MOVEMENT"),TEXT("Auto strafe"),TEXT("Automatisches Strafen"),0,0,1,1,OnOff},
 {TEXT("speed"),TEXT("MOVEMENT"),TEXT("Speed hack (percent)"),TEXT("Schneller laufen (Prozent)"),100,100,300,10,nullptr},
};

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
void ReadCommandLine()
{
 static bool Done=false;
 if(Done)return;
 Done=true;
 for(FCheatOption& Option:Options)Option.Default=Option.Value;
 FString List;
 if(FParse::Value(FCommandLine::Get(),TEXT("awcheats="),List,false))SetOptions(List);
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

void Release(AAWAnt& Own)
{
 SetFiring(Own,false);
 AimTarget.Reset();
 OnTargetSince=-1.;
 Own.CustomTimeDilation=1.f;
 if(LockedCamera.IsValid()){LockedCamera->UnlockFOV();LockedCamera.Reset();}
}

void TickAim(AAWAnt& Own,APlayerController& PC,const AAWGame& Game,float Dt)
{
 FVector Eye;FRotator View;
 PC.GetPlayerViewPoint(Eye,View);
 View=PC.GetControlRotation();
 const bool KeyDown=Options[AimKey].Value<.5f?PC.IsInputKeyDown(UAWInput::ForPawn(Own)?UAWInput::ForPawn(Own)->Key(EAWControl::Attack):EKeys::LeftMouseButton):
  Options[AimKey].Value<1.5f?PC.IsInputKeyDown(EKeys::LeftAlt):true;
 AAWAnt* Best=nullptr;
 bool BestVisible=false;
 if(On(Aimbot) && (KeyDown || On(AutoFire))){
  double BestAngle=Options[AimFov].Value*.5;
  for(AAWAnt* Enemy:Game.Ants){
   if(!IsEnemy(Own,Enemy))continue;
   const FVector At=AimPoint(*Enemy);
   double Off=Angle(At-Eye,View.Vector());
   if(Enemy==AimTarget.Get())Off*=.6;   // keep the current target unless another one is clearly closer
   if(Off>=BestAngle)continue;
   const bool Seen=Visible(Own,*Enemy,Eye,At);
   if(!Seen && !On(AimWalls))continue;
   Best=Enemy;BestAngle=Off;BestVisible=Seen;
  }
 }
 AimTarget=Best;
 if(Best){
  const FRotator Wanted=(AimPoint(*Best)-Eye).Rotation();
  const FRotator Delta=(Wanted-View).GetNormalized();
  const float Part=Options[AimSmooth].Value<=1.f?1.f:FMath::Clamp(Dt*60.f/Options[AimSmooth].Value,0.f,1.f);
  View.Yaw+=Delta.Yaw*Part;
  View.Pitch=FMath::ClampAngle(View.Pitch+Delta.Pitch*Part,-88.f,88.f);
  View.Roll=0.f;
  PC.SetControlRotation(View);
 }
 bool Fire=On(AutoFire) && Best && BestVisible && Angle(AimPoint(*Best)-Eye,View.Vector())<1.5;
 if(On(TriggerBot)){
  bool OnTarget=false;
  for(const AAWAnt* Enemy:Game.Ants){
   if(!IsEnemy(Own,Enemy))continue;
   const FVector Body=Enemy->GetActorLocation();
   const double Along=FVector::DotProduct(Body-Eye,View.Vector());
   if(Along<=0.)continue;
   const double Miss=FVector::Dist(Eye+View.Vector()*Along,Body);
   if(Miss<Enemy->GetCapsuleComponent()->GetScaledCapsuleRadius() && Visible(Own,*Enemy,Eye,Body)){OnTarget=true;break;}
  }
  const double Now=FPlatformTime::Seconds();
  if(!OnTarget)OnTargetSince=-1.;
  else if(OnTargetSince<0.)OnTargetSince=Now;
  Fire|=OnTarget && (Now-OnTargetSince)*1000.>=Options[TriggerDelay].Value;
 }
 if(On(AutoFire) || On(TriggerBot) || Firing)SetFiring(Own,Fire);
}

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
  {TEXT("while firing"),TEXT("beim Schießen")},{TEXT("Alt key"),TEXT("Alt-Taste")},{TEXT("always"),TEXT("immer")}};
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

void DrawMenu(const FPainter& P)
{
 const bool German=AWLanguage::German();
 const float X=P.Canvas.SizeX-410*P.S,W=385*P.S,RowHeight=21*P.S;
 float Y=70*P.S;
 P.HUD.DrawRect(FLinearColor(.02f,.02f,.03f,.92f),X,Y,W,RowHeight*(CheatCount+6));
 P.Frame(X,Y,W,RowHeight*(CheatCount+6),Accent);
 P.Label(TEXT("ANT WARS MULTI-HACK"),X+12*P.S,Y+6*P.S,Accent,1.f);
 Y+=RowHeight*1.6f;
 const TCHAR* Group=nullptr;
 for(int32 Index=0;Index<CheatCount;++Index){
  const auto& Option=Options[Index];
  if(!Group || FCString::Strcmp(Group,Option.Group)){
   Group=Option.Group;
   P.Label(Group,X+12*P.S,Y,Accent,.8f);
   Y+=RowHeight;
  }
  if(Index==Row)P.HUD.DrawRect(FLinearColor(1.f,.55f,.1f,.25f),X+6*P.S,Y-2*P.S,W-12*P.S,RowHeight);
  const bool Active=Option.Choices==OnOff?Option.Value>0.f:Option.Value!=Option.Default;
  P.Label(German?Option.German:Option.English,X+22*P.S,Y,Index==Row?White:FLinearColor(.75f,.75f,.75f),.8f);
  P.Label(ValueText(Option),X+255*P.S,Y,Active?Seen:White,.8f);
  Y+=RowHeight;
 }
 P.Label(German?TEXT("Pfeiltasten: wählen und ändern · Einfg: Menü · Entf: alles aus/an"):
                TEXT("Arrow keys: select and change · Ins: menu · Del: all off/on"),X+12*P.S,Y+6*P.S,White,.7f);
}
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
 if(Event.Key==EKeys::Insert){if(Event.Event==IE_Pressed)MenuOpen=!MenuOpen;return true;}
 if(Event.Key==EKeys::Delete){if(Event.Event==IE_Pressed)Panic=!Panic;return true;}
 if(!MenuOpen || !Allowed(World))return false;
 if(Event.Key==EKeys::Up){Row=(Row+CheatCount-1)%CheatCount;return true;}
 if(Event.Key==EKeys::Down){Row=(Row+1)%CheatCount;return true;}
 if(Event.Key!=EKeys::Left && Event.Key!=EKeys::Right)return false;
 auto& Option=Options[Row];
 float Value=Option.Value+(Event.Key==EKeys::Right?1.f:-1.f)*Option.Step;
 if(Option.Choices)Value=Value>Option.Maximum?Option.Minimum:Value<Option.Minimum?Option.Maximum:Value;   // names wrap around
 Option.Value=FMath::Clamp(Value,Option.Minimum,Option.Maximum);
 return true;
}
#endif
