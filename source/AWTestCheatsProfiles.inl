// Profiles, number pad keys and the settings file.
float OwnValues[CheatCount]={};

FString SettingsFile(){return FPaths::ProjectSavedDir()/TEXT("MultiHack.txt");}

void UseProfile(int32 Wanted)
{
 static const TCHAR* Profiles[]={nullptr,
  // Quiet: close to what a good player does
  TEXT("aimbot=1,human=1,aimfov=14,lead=1,box=1,name=1,health=1,distance=1,skills=1,radar=1,trails=1,spectators=1,fovcircle=1"),
  TEXT("aimbot=1,aimkey=2,silent=1,aimfov=180,aimpriority=1,aimwalls=0,autofire=1,lead=1,box=1,glow=1,name=1,health=1,distance=1,skills=1,radar=1,"
       "trails=1,paths=1,spectators=1,noflash=1,bhop=1,strafe=1,speed=150,antiaim=1,fakelag=160,autododge=1,autoheal=1,autoult=1,automelee=1")};
 if(FMath::RoundToInt(Options[Profile].Value)==0)for(int32 I=0;I<CheatCount;++I)OwnValues[I]=Options[I].Value;
 for(int32 I=0;I<CheatCount;++I)Options[I].Value=Wanted?(Options[I].Choices==OnOff?0.f:Options[I].Default):OwnValues[I];
 if(Wanted)SetOptions(Profiles[Wanted]);
 Options[Profile].Value=Wanted;
}

void Change(int32 Index,float Steps)
{
 auto& Option=Options[Index];
 float Value=Option.Value+Steps*Option.Step;
 if(Option.Choices)Value=Value>Option.Maximum?Option.Minimum:Value<Option.Minimum?Option.Maximum:Value;   // names wrap around
 Value=FMath::Clamp(Value,Option.Minimum,Option.Maximum);
 if(Index==Profile){UseProfile(FMath::RoundToInt(Value));return;}
 Option.Value=Value;
 Options[Profile].Value=0.f;      // changed by hand: this is the own profile now
}

// Number pad: switches on and off, and goes through the choices. Numbers jump between normal and the last value.
void Toggle(int32 Index)
{
 static TMap<int32,float> Last;
 auto& Option=Options[Index];
 if(Option.Choices){Change(Index,1.f);return;}
 if(Option.Value!=Option.Default){Last.Add(Index,Option.Value);Option.Value=Option.Default;}
 else Option.Value=Last.Contains(Index)?Last[Index]:FMath::Clamp(Option.Default+5.f*Option.Step,Option.Minimum,Option.Maximum);
 Options[Profile].Value=0.f;
}

void BindKey(int32 Index,int32 Digit)
{
 const bool Same=HotKeys[Index]==Digit;
 for(int32& Key:HotKeys)if(Key==Digit)Key=-1;
 HotKeys[Index]=Same?-1:Digit;
}

void SaveSettings()
{
 FString Text;
 const bool Own=Options[Profile].Value==0.f;
 for(int32 I=0;I<CheatCount;++I){
  if(I!=Profile)Text+=FString::Printf(TEXT("%s=%g\n"),Options[I].Id,Own?Options[I].Value:OwnValues[I]);
  if(HotKeys[I]>=0)Text+=FString::Printf(TEXT("key.%s=%d\n"),Options[I].Id,HotKeys[I]);
 }
 FFileHelper::SaveStringToFile(Text,*SettingsFile());
}

void LoadSettings()
{
 TArray<FString> Lines;
 if(!FFileHelper::LoadFileToStringArray(Lines,*SettingsFile()))return;
 for(const FString& Line:Lines){
  FString Id,Value;
  if(!Line.StartsWith(TEXT("key."))){SetOptions(Line);continue;}
  if(!Line.RightChop(4).Split(TEXT("="),&Id,&Value))continue;
  for(int32 I=0;I<CheatCount;++I)if(Id==Options[I].Id)HotKeys[I]=FMath::Clamp(FCString::Atoi(*Value),-1,9);
 }
}
