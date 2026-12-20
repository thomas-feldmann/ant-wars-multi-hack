// Glowing enemies, trails, flight paths and the spectator list.
struct FGlowing{TWeakObjectPtr<UMeshComponent> Mesh;TWeakObjectPtr<UMaterialInterface> Before;};
TArray<FGlowing> Glowing;
TWeakObjectPtr<UMaterialInstanceDynamic> GlowColors[2];   // 0 hidden, 1 visible

void RemoveGlow()
{
 for(const FGlowing& Item:Glowing)if(Item.Mesh.IsValid())Item.Mesh->SetOverlayMaterial(Item.Before.Get());
 Glowing.Reset();
}

void TickGlow(const AAWAnt& Own,const AAWGame& Game,const APlayerController& PC)
{
 if(!On(Glow)){if(Glowing.Num())RemoveGlow();return;}
 static TStrongObjectPtr<UMaterialInterface> Base(LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/MultiHack/M_MultiHackGlow.M_MultiHackGlow")));
 static TStrongObjectPtr<UMaterialInstanceDynamic> Kept[2];
 if(!Base.IsValid())return;
 for(int32 I=0;I<2;++I)if(!Kept[I].IsValid()){
  Kept[I]=TStrongObjectPtr<UMaterialInstanceDynamic>(UMaterialInstanceDynamic::Create(Base.Get(),GetTransientPackage()));
  Kept[I]->SetVectorParameterValue(TEXT("Color"),I?Seen:Hidden);
  GlowColors[I]=Kept[I].Get();
 }
 FVector Eye;FRotator View;
 PC.GetPlayerViewPoint(Eye,View);
 for(const AAWAnt* Enemy:Game.Ants){
  if(!IsValid(Enemy) || Enemy==&Own)continue;
  const bool Wanted=IsEnemy(Own,Enemy);
  UMaterialInterface* Color=Wanted?GlowColors[Visible(Own,*Enemy,Eye,Enemy->GetActorLocation())?1:0].Get():nullptr;
  TInlineComponentArray<UMeshComponent*> Meshes(Enemy);
  for(UMeshComponent* Mesh:Meshes){
   const int32 Index=Glowing.IndexOfByPredicate([Mesh](const FGlowing& Item){return Item.Mesh.Get()==Mesh;});
   if(!Wanted){
    if(Index!=INDEX_NONE){Mesh->SetOverlayMaterial(Glowing[Index].Before.Get());Glowing.RemoveAtSwap(Index);}
    continue;
   }
   UMaterialInterface* Now=Mesh->GetOverlayMaterial();
   const bool Ours=Now && (Now==GlowColors[0].Get() || Now==GlowColors[1].Get());
   if(Index==INDEX_NONE)Glowing.Add({Mesh,Now});
   else if(!Ours)Glowing[Index].Before=Now;      // the game has changed its own colour meanwhile
   if(Now!=Color)Mesh->SetOverlayMaterial(Color);
  }
 }
 Glowing.RemoveAllSwap([](const FGlowing& Item){return !Item.Mesh.IsValid();});
}

struct FTrack{TWeakObjectPtr<const AActor> Who;TArray<FVector> Points;double Next=0.;};
TArray<FTrack> Tracks;

void TickTrails(const AAWAnt& Own,const AAWGame& Game)
{
 if(!On(Trails)){Tracks.Reset();return;}
 const double Now=FPlatformTime::Seconds();
 Tracks.RemoveAllSwap([&Own](const FTrack& Track){return !Track.Who.IsValid() || !IsEnemy(Own,Cast<AAWAnt>(Track.Who.Get()));});
 for(const AAWAnt* Enemy:Game.Ants){
  if(!IsEnemy(Own,Enemy))continue;
  FTrack* Track=Tracks.FindByPredicate([Enemy](const FTrack& Item){return Item.Who.Get()==Enemy;});
  if(!Track)Track=&Tracks.AddDefaulted_GetRef();
  Track->Who=Enemy;
  if(Now<Track->Next)continue;
  Track->Next=Now+.1;
  const FVector Feet=Enemy->GetActorLocation()-FVector(0,0,Enemy->GetCapsuleComponent()->GetScaledCapsuleHalfHeight()*.8);
  if(Track->Points.Num() && FVector::Dist(Track->Points.Last(),Feet)>1500.)Track->Points.Reset();   // has hatched somewhere else
  Track->Points.Add(Feet);
  if(Track->Points.Num()>40)Track->Points.RemoveAt(0);
 }
}

void Line3D(const FPainter& P,const APlayerController& PC,FVector A,FVector B,FLinearColor Color,float Width)
{
 FVector Eye;FRotator View;
 PC.GetPlayerViewPoint(Eye,View);
 const FVector Ahead=View.Vector();
 if(FVector::DotProduct(A-Eye,Ahead)<10. || FVector::DotProduct(B-Eye,Ahead)<10.)return;
 const FVector S=P.HUD.Project(A),E=P.HUD.Project(B);
 P.HUD.DrawLine(S.X,S.Y,E.X,E.Y,Color,Width);
}

void DrawTrails(const FPainter& P,const AAWAnt&,const AAWGame&,const APlayerController& PC)
{
 if(!On(Trails))return;
 for(const FTrack& Track:Tracks)for(int32 I=1;I<Track.Points.Num();++I){
  FLinearColor Color=Accent;
  Color.A=float(I)/Track.Points.Num();
  Line3D(P,PC,Track.Points[I-1],Track.Points[I],Color,2.5f);
 }
}

// Circle on the ground where something will hit
void DrawImpact(const FPainter& P,const APlayerController& PC,FVector At,double Radius,double Seconds,FLinearColor Color)
{
 for(int32 I=0;I<24;++I){
  const double A=2.*PI*I/24.,B=2.*PI*(I+1)/24.;
  Line3D(P,PC,At+FVector(FMath::Cos(A),FMath::Sin(A),0)*Radius,At+FVector(FMath::Cos(B),FMath::Sin(B),0)*Radius,Color,2.f);
 }
 FVector Eye;FRotator View;
 PC.GetPlayerViewPoint(Eye,View);
 if(FVector::DotProduct(At-Eye,View.Vector())<10.)return;
 const FVector Screen=P.HUD.Project(At);
 P.Label(FString::Printf(TEXT("%.1f s"),Seconds),Screen.X,Screen.Y-8*P.S,White,.8f,true);
}

void DrawPaths(const FPainter& P,const AAWAnt& Own,const AAWGame& Game,const APlayerController& PC)
{
 if(!On(Paths))return;
 const UWorld& World=*Own.GetWorld();
 // Rockets and spears: the speed comes from two places, the projectile does not tell it.
 struct FFlight{TWeakObjectPtr<const AActor> Who;FVector At;double Time;FVector Velocity;};
 static TArray<FFlight> Flights;
 const double Now=World.GetTimeSeconds();
 Flights.RemoveAllSwap([](const FFlight& Item){return !Item.Who.IsValid();});
 for(TActorIterator<AActor> It(&World);It;++It){
  if(!It->IsA<AAWResinRocket>() && !It->IsA<AAWGrassSpear>() && !It->IsA<AAWSeekingFly>())continue;
  const FVector At=It->GetActorLocation();
  FFlight* Flight=Flights.FindByPredicate([&It](const FFlight& Item){return Item.Who.Get()==*It;});
  if(!Flight){Flights.Add({*It,At,Now,It->GetVelocity()});continue;}
  if(Now>Flight->Time+.02){
   const FVector Measured=(At-Flight->At)/(Now-Flight->Time);
   if(Measured.Size()>50.)Flight->Velocity=Measured;
   Flight->At=At;Flight->Time=Now;
  }
  if(Flight->Velocity.Size()<50.)continue;
  const FVector End=At+Flight->Velocity*2.;
  FCollisionQueryParams Query(SCENE_QUERY_STAT(AWTestCheatPath),false,*It);
  FHitResult Hit;
  const bool Lands=World.LineTraceSingleByChannel(Hit,At,End,ECC_Visibility,Query);
  const FVector To=Lands?Hit.ImpactPoint:End;
  Line3D(P,PC,At,To,Hidden,3.f);
  if(Lands)DrawImpact(P,PC,To+FVector(0,0,4),90.,FVector::Dist(At,To)/Flight->Velocity.Size(),Hidden);
 }
 // Thrown capsules carry their whole path.
 for(const FAWFlashFlight& Flight:Game.FlashFlights){
  if(Flight.Path.Num()<2)continue;
  for(int32 I=1;I<Flight.Path.Num();++I)Line3D(P,PC,Flight.Path[I-1],Flight.Path[I],Accent,3.f);
  DrawImpact(P,PC,FVector(Flight.Path.Last())+FVector(0,0,4),120.,FMath::Max(0.f,Flight.TravelTime+Flight.Fuse-Flight.Age),Accent);
 }
 // Own slow weapon: where to aim so that it hits a moving enemy
 if(ShotSpeed(Own)>0.){
  FVector Eye;FRotator View;
  PC.GetPlayerViewPoint(Eye,View);
  for(const AAWAnt* Enemy:Game.Ants){
   if(!IsEnemy(Own,Enemy) || Enemy->GetVelocity().Size()<30.)continue;
   const FVector At=Enemy->GetActorLocation(),Ahead=LeadPoint(Own,*Enemy,Eye,At);
   if(FVector::DotProduct(Ahead-Eye,View.Vector())<10.)continue;
   Line3D(P,PC,At,Ahead,Seen,1.5f);
   const FVector Screen=P.HUD.Project(Ahead);
   P.Frame(Screen.X-5,Screen.Y-5,10,10,Seen);
  }
 }
}

void DrawSpectators(const FPainter& P,const AAWAnt& Own)
{
 const auto* State=Own.GetWorld()->GetGameState();
 if(!State)return;
 // A server without a screen is a spectator in its own match: it came first and has no ping.
 const APlayerState* First=nullptr;
 for(const APlayerState* Player:State->PlayerArray)if(Player && (!First || Player->GetPlayerId()<First->GetPlayerId()))First=Player;
 const bool OnServer=Own.GetNetMode()==NM_Client;
 TArray<FString> Watching;
 for(const APlayerState* Player:State->PlayerArray)
  if(Player && !(OnServer && Player==First && Player->GetPingInMilliseconds()<1.f) && (Player->IsSpectator() || Player->IsOnlyASpectator()))Watching.Add(Player->GetPlayerName());
 const float X=24*P.S;
 float Y=P.Canvas.SizeY*.42f+100*P.S;
 P.Label(FString::Printf(TEXT("%s: %d"),AWLanguage::German()?TEXT("Zuschauer"):TEXT("Spectators"),Watching.Num()),X,Y,Accent,.8f);
 for(const FString& Name:Watching){Y+=17*P.S;P.Label(Name,X+8*P.S,Y,White,.75f);}
}

void DrawNetwork(const FPainter& P,const AAWAnt& Own,const APlayerController& PC);
