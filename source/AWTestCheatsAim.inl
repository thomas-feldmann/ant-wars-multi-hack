// Aimbot, silent aim, human aim, lead and trigger bot.
FRotator SilentView=FRotator::ZeroRotator;

// Speed of the current main weapon's projectile in cm/s, 0 if it hits at once.
double ShotSpeed(const AAWAnt& Own)
{
 const EAWAbility Kind=Own.FactionWeaponActive && Own.FactionWeapon()?Own.FactionWeapon()->Kind:Own.Loadout(Own.ClassIndex).Primary.Kind;
 switch(Kind){
  case EAWAbility::FlightRocket: return 1850.;
  case EAWAbility::SeedRocket: return 1280.;
  case EAWAbility::SpearThrow: return 2400.;
  case EAWAbility::HomingSting: return 1350.;
  default: return 0.;
 }
}

// Where the enemy will be when a slow projectile arrives.
FVector LeadPoint(const AAWAnt& Own,const AAWAnt& Enemy,FVector Eye,FVector At)
{
 const double Speed=ShotSpeed(Own);
 if(!On(AimLead) || Speed<=0.)return At;
 const auto* State=Own.GetPlayerState<APlayerState>();
 const double Delay=Own.HasAuthority() || !State?0.:State->ExactPing/1000.+.05;
 double Flight=FVector::Dist(Eye,At)/Speed;
 for(int32 Round=0;Round<3;++Round)Flight=FVector::Dist(Eye,At+Enemy.GetVelocity()*(Flight+Delay))/Speed;
 return At+Enemy.GetVelocity()*(Flight+Delay);
}

// The smaller, the better. Angle: degrees from the crosshair.
double Rank(const AAWAnt& Own,const AAWAnt& Enemy,double FromCrosshair)
{
 const int32 Choice=FMath::RoundToInt(Options[AimPriority].Value);
 if(Choice==1)return Enemy.Health;
 if(Choice==2)return FVector::Dist(Own.GetActorLocation(),Enemy.GetActorLocation());
 if(Choice==3)return FromCrosshair+(AWRoster::Get(Enemy.ClassIndex).Role==2?0.:1000.);
 return FromCrosshair;
}

// Moves the view like a hand: late, in a curve, with overshoot and tremor.
void HumanAim(AAWAnt& Own,APlayerController& PC,const AAWAnt& Enemy,FVector Eye,FRotator View,float Dt)
{
 struct FPlace{double Time;FVector At;};
 static TArray<FPlace> Seen;
 static TWeakObjectPtr<const AAWAnt> Last;
 static FRandomStream Random(FPlatformTime::Cycles());
 static FVector2D Tremor,Speed_,Bend;
 static double StartAt=0.;
 const double Now=FPlatformTime::Seconds();
 if(Last.Get()!=&Enemy || Seen.IsEmpty() || Now-Seen.Last().Time>.5){
  Last=&Enemy;Seen.Reset();Speed_=Tremor=FVector2D::ZeroVector;
  StartAt=Now+Random.FRandRange(.16f,.3f);
  Bend=FVector2D(Random.FRandRange(-1.f,1.f),Random.FRandRange(-1.f,1.f));
 }
 Seen.Add({Now,LeadPoint(Own,Enemy,Eye,AimPoint(Enemy))});
 while(Seen.Num()>1 && Seen[1].Time<=Now-.2)Seen.RemoveAt(0);
 if(Now<StartAt || Dt<=0.f)return;
 const int32 Next=FMath::Min(6,Seen.Num()-1);
 const FVector Pace=Next>0?(Seen[Next].At-Seen[0].At)/FMath::Max(.001,Seen[Next].Time-Seen[0].Time):FVector::ZeroVector;
 const FRotator Way=((Seen[0].At+Pace*.17-Eye).Rotation()-View).GetNormalized();
 Tremor=Tremor*FMath::Exp(-Dt*4.f)+FVector2D(Random.FRandRange(-1.f,1.f),Random.FRandRange(-1.f,1.f))*FMath::Sqrt(Dt)*2.f;
 const FVector2D Curve=Bend*FMath::Min(6.,FVector2D(Way.Yaw,Way.Pitch).Size()*.25);
 const float Step=FMath::Min(Dt,1.f/30.f);
 Speed_+=((FVector2D(Way.Yaw,Way.Pitch)+Tremor+Curve)*220.f-Speed_*24.f)*Step;
 PC.SetControlRotation(FRotator(FMath::ClampAngle(View.Pitch+Speed_.Y*Step,-88.f,88.f),View.Yaw+Speed_.X*Step,0.f));
}

void TickAim(AAWAnt& Own,APlayerController& PC,const AAWGame& Game,float Dt)
{
 FVector Eye;FRotator View;
 PC.GetPlayerViewPoint(Eye,View);
 View=PC.GetControlRotation();
 const bool KeyDown=Options[AimKey].Value<.5f?Own.FireHeld || PC.IsInputKeyDown(UAWInput::ForPawn(Own)?UAWInput::ForPawn(Own)->Key(EAWControl::Attack):EKeys::LeftMouseButton):
  Options[AimKey].Value<1.5f?PC.IsInputKeyDown(EKeys::LeftAlt):true;
 AAWAnt* Best=nullptr;
 bool BestVisible=false;
 if(On(Aimbot) && (KeyDown || On(AutoFire))){
  double BestRank=DBL_MAX;
  for(AAWAnt* Enemy:Game.Ants){
   if(!IsEnemy(Own,Enemy))continue;
   const FVector At=AimPoint(*Enemy);
   const double Off=Angle(At-Eye,View.Vector());
   if(Off>=Options[AimFov].Value*.5)continue;
   const double Value=Rank(Own,*Enemy,Off)*(Enemy==AimTarget.Get()?.6:1.);   // keep the current target unless another one is clearly better
   if(Value>=BestRank)continue;
   const bool IsVisible=Visible(Own,*Enemy,Eye,At);
   if(!IsVisible && !On(AimWalls))continue;
   Best=Enemy;BestRank=Value;BestVisible=IsVisible;
  }
 }
 AimTarget=Best;
 SilentTarget=Best && On(SilentAim);
 if(Best){
  const FRotator Wanted=(LeadPoint(Own,*Best,Eye,AimPoint(*Best))-Eye).Rotation();
  if(SilentTarget)SilentView=View=Wanted;
  else if(On(AimHuman)){
   HumanAim(Own,PC,*Best,Eye,View,Dt);
   View=PC.GetControlRotation();
  }else{
   const FRotator Delta=(Wanted-View).GetNormalized();
   const float Part=Options[AimSmooth].Value<=1.f?1.f:FMath::Clamp(Dt*60.f/Options[AimSmooth].Value,0.f,1.f);
   View.Yaw+=Delta.Yaw*Part;
   View.Pitch=FMath::ClampAngle(View.Pitch+Delta.Pitch*Part,-88.f,88.f);
   View.Roll=0.f;
   PC.SetControlRotation(View);
  }
 }
 bool Fire=On(AutoFire) && Best && BestVisible && Angle(LeadPoint(Own,*Best,Eye,AimPoint(*Best))-Eye,View.Vector())<(On(AimHuman)?2.5:1.5);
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

// Uses abilities in the best moment.
void TickSkills(AAWAnt& Own,APlayerController& PC,const AAWGame& Game)
{
 static float LastHealth=0.f;
 static TWeakObjectPtr<AAWAnt> LastOwn;
 static double NextHeal=0.,NextUltimate=0.,NextMelee=0.;
 const double Now=FPlatformTime::Seconds();
 const bool Hurt=LastOwn.Get()==&Own && Own.Health<LastHealth-Own.MaxHealth*.02f;
 LastHealth=Own.Health;LastOwn=&Own;
 const auto Loadout=Own.Loadout(Own.ClassIndex);
 if(On(AutoDodge) && Hurt && Own.MovementCooldown<=0.f && Loadout.Movement.Kind!=EAWAbility::None && Loadout.Movement.Kind!=EAWAbility::HeldSprint)Own.MovementSkill();
 if(On(AutoHeal) && Own.Health<Own.MaxHealth*.6f && Now>NextHeal){
  const auto Helps=[](EAWAbility Kind){
   return Kind==EAWAbility::Heal || Kind==EAWAbility::TeamHeal || Kind==EAWAbility::HealSpread || Kind==EAWAbility::HumPulse ||
          Kind==EAWAbility::Armor || Kind==EAWAbility::Shield;
  };
  if(Own.SkillCooldown<=0.f && Helps(Loadout.Secondary.Kind)){Own.Skill();NextHeal=Now+.5;}
  else if(Own.UtilityCooldown<=0.f && Helps(Loadout.Utility.Kind)){Own.UtilitySkill();NextHeal=Now+.5;}
 }
 const bool Ready=On(AutoUltimate) && Now>NextUltimate && Game.AllowsUltimate() && Own.UltimateCharge>=AWRoster::Get(Own.ClassIndex).UltimateCost;
 if(!Ready && !(On(AutoMelee) && Now>NextMelee && Own.CanQuickMelee()))return;
 FVector Eye;FRotator View;
 PC.GetPlayerViewPoint(Eye,View);
 for(const AAWAnt* Enemy:Game.Ants){
  if(!IsEnemy(Own,Enemy))continue;
  const FVector Way=Enemy->GetActorLocation()-Eye;
  const double Distance=Way.Size();
  if(Distance>1500. || Angle(Way,View.Vector())>35. || !Visible(Own,*Enemy,Eye,Enemy->GetActorLocation()))continue;
  if(Ready && Now>NextUltimate){Own.SpecialSkill();NextUltimate=Now+1.;}
  if(On(AutoMelee) && Now>NextMelee && Distance<150.){Own.QuickMelee();NextMelee=Now+.95;}
 }
}
