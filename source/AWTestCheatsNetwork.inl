// Silent aim, anti-aim and fake lag: the own picture stays as it is, only the movement packets to the server change.
namespace AWTestCheats::Inner
{
struct FHeldInput{EAWCombatInput Input;double At;};
TArray<FHeldInput> HeldInputs;         // wait until the server knows the view that belongs to them
double AimSince=-1.,AimUntil=0.,LastPacket=0.;
int32 HeldPackets=0,LastBurst=0;
FRotator SentView=FRotator::ZeroRotator;
constexpr double ViewLead=.05;         // the server needs about two of its frames to take over a view

// Not only with a target: that is chosen after the key is down, and the first shot has to wait for the view too.
bool ChangesView(){return NetworkActive && (On(AntiAim) || (On(Aimbot) && On(SilentAim)));}
bool NeedsRealAim(const AAWAnt& Own){return HeldInputs.Num() || Own.FireHeld || FPlatformTime::Seconds()<AimUntil;}

FRotator ViewForServer(const AAWAnt& Own,FRotator Real)
{
 if(NeedsRealAim(Own))return SilentTarget?SilentView:Real;
 const int32 Kind=FMath::RoundToInt(Options[AntiAim].Value);
 if(!Kind)return Real;
 static bool Left=false;
 Left=!Left;
 const double Yaw=Kind==1?FMath::Fmod(FPlatformTime::Seconds()*1500.,360.):Real.Yaw+(Left?110.:-110.);
 return FRotator(-70.,Yaw,0.);
}

void SendHeldInputs(AAWAnt& Own)
{
 TArray<FHeldInput> Inputs=MoveTemp(HeldInputs);
 HeldInputs.Reset();
 for(const FHeldInput& Held:Inputs)Own.ServerCombatInput(Held.Input);
 if(Inputs.Num())AimUntil=FPlatformTime::Seconds()+.1;
}

void TickNetwork(AAWAnt& Own)
{
 NetworkActive=true;
 if(HeldInputs.Num() && (!ChangesView() || FPlatformTime::Seconds()-HeldInputs[0].At>.3))SendHeldInputs(Own);
 if(Own.GetNetMode()!=NM_Client)SentView=ChangesView()?ViewForServer(Own,Own.GetControlRotation()):Own.GetControlRotation();
}

void DrawNetwork(const FPainter& P,const AAWAnt& Own,const APlayerController& PC)
{
 const bool German=AWLanguage::German();
 const float X=P.Canvas.SizeX*.5f,Y=P.Canvas.SizeY*.75f,R=34*P.S;
 if(SilentTarget && AimTarget.IsValid()){
  const FVector At=P.HUD.Project(AimPoint(*AimTarget));
  const float D=12*P.S;
  P.HUD.DrawLine(At.X-D,At.Y,At.X,At.Y-D,Accent,2.f);P.HUD.DrawLine(At.X,At.Y-D,At.X+D,At.Y,Accent,2.f);
  P.HUD.DrawLine(At.X+D,At.Y,At.X,At.Y+D,Accent,2.f);P.HUD.DrawLine(At.X,At.Y+D,At.X-D,At.Y,Accent,2.f);
  P.Label(TEXT("SILENT"),At.X+D+6,At.Y-8*P.S,Accent,.75f);
 }
 if(On(AntiAim) || (On(Aimbot) && On(SilentAim))){
  // White: the own view. Orange: the view the server gets.
  for(int32 I=0;I<32;++I){
   const float A=2.f*PI*I/32.f,B=2.f*PI*(I+1)/32.f;
   P.HUD.DrawLine(X+R*FMath::Cos(A),Y+R*FMath::Sin(A),X+R*FMath::Cos(B),Y+R*FMath::Sin(B),FLinearColor(1,1,1,.5f),1.5f);
  }
  P.HUD.DrawLine(X,Y,X,Y-R,White,2.f);
  const float Turned=FMath::DegreesToRadians(FRotator::NormalizeAxis(SentView.Yaw-PC.GetControlRotation().Yaw));
  P.HUD.DrawLine(X,Y,X+R*FMath::Sin(Turned),Y-R*FMath::Cos(Turned),Accent,3.5f);
  P.Label(German?TEXT("Server sieht"):TEXT("server sees"),X,Y+R+3*P.S,Accent,.75f,true);
 }
 if(On(FakeLag)){
  const float W=150*P.S,Left=X-W*.5f,Top=Y+R+26*P.S;
  const float Part=FMath::Clamp(float((FPlatformTime::Seconds()-LastPacket)*1000./Options[FakeLag].Value),0.f,1.f);
  P.HUD.DrawRect(FLinearColor(0,0,0,.6f),Left,Top,W,9*P.S);
  if(Own.GetNetMode()==NM_Client)P.HUD.DrawRect(Accent,Left,Top,W*Part,9*P.S);
  P.Label(Own.GetNetMode()==NM_Client?FString::Printf(TEXT("%s: %d %s"),German?TEXT("Fake Lag"):TEXT("fake lag"),FMath::Max(HeldPackets,LastBurst),German?TEXT("Pakete gehalten"):TEXT("packets held")):
          FString(German?TEXT("Fake Lag: nur im Netzwerkspiel"):TEXT("fake lag: only in network matches")),X,Top+11*P.S,Accent,.75f,true);
 }
}
}

bool AWTestCheats::SendMove(AAWAnt& Own,FSavedMove_Character& Move)
{
 const double Now=FPlatformTime::Seconds();
 if(!NetworkActive){SentView=Move.SavedControlRotation;return true;}
 if(ChangesView())Move.SavedControlRotation=ViewForServer(Own,Move.SavedControlRotation);
 if(On(FakeLag) && !HeldInputs.Num() && (Now-LastPacket)*1000.<Options[FakeLag].Value){++HeldPackets;return false;}
 SentView=Move.SavedControlRotation;
 if(!NeedsRealAim(Own))AimSince=-1.;
 else if(AimSince<0.)AimSince=Now;
 return true;
}

void AWTestCheats::MoveSent(AAWAnt& Own)
{
 LastPacket=FPlatformTime::Seconds();
 LastBurst=HeldPackets;HeldPackets=0;
 if(HeldInputs.Num() && AimSince>0. && LastPacket-AimSince>ViewLead)SendHeldInputs(Own);
}

bool AWTestCheats::HoldInput(AAWAnt& Own,EAWCombatInput Input)
{
 const double Now=FPlatformTime::Seconds();
 const bool Ends=Input==EAWCombatInput::CeaseFire || Input==EAWCombatInput::SecondaryEnd || Input==EAWCombatInput::FlightEnd ||
                 Input==EAWCombatInput::SprintEnd || Input==EAWCombatInput::AssaultEnd;
 if(HeldInputs.Num()){HeldInputs.Add({Input,Now});return true;}      // keep the order
 if(!ChangesView() || Ends){if(Ends)AimUntil=FMath::Max(AimUntil,Now+.05);return false;}
 const bool Aims=Input==EAWCombatInput::Fire || Input==EAWCombatInput::Secondary || Input==EAWCombatInput::Utility ||
                 Input==EAWCombatInput::Tactical || Input==EAWCombatInput::Movement || Input==EAWCombatInput::QuickMelee ||
                 Input==EAWCombatInput::FactionAbility || Input==EAWCombatInput::Ping;
 if(!Aims)return false;
 if(AimSince>0. && Now-AimSince>ViewLead){AimUntil=Now+.1;return false;}
 HeldInputs.Add({Input,Now});
 return true;
}

FVector AWTestCheats::ShotDirection(const AAWAnt& Own,const FVector& Forward)
{
 return NetworkActive && SilentTarget && Own.IsLocallyControlled() && Own.HasAuthority()?SilentView.Vector():Forward;
}
