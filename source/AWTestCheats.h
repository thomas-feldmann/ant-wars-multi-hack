// Test cheat for Ant Wars (Thomas, 2026-12-19): aimbot, trigger bot, player overlay and movement helpers like the
// "multihacks" of older shooters. It exists to test our own cheat detection (AWCheatDetection.cpp).
//
// The code is only compiled into the separate cheat edition (build option -ProjectDefine:AW_TEST_CHEATS=1, see
// AntWars.Build.cs). Two locks keep it away from normal matches:
//  1. Normal releases do not contain it (tools/check-no-cheats.py).
//  2. In a network match nothing works unless the server allows it (AWCheatDetection::MultiHackAllowed).
#pragma once

#include "CoreMinimal.h"

class AAWAnt;
class AAWHUD;
class UCanvas;
class UWorld;
class FSavedMove_Character;
enum class EAWCombatInput : uint8;
struct FInputKeyEventArgs;

#ifndef AW_TEST_CHEATS
#define AW_TEST_CHEATS 0
#endif

namespace AWTestCheats
{
#if AW_TEST_CHEATS
 bool Allowed(const UWorld* World);
 void Tick(AAWAnt& Own,float DeltaTime);
 void Draw(AAWHUD& HUD,UCanvas& Canvas,AAWAnt& Own);
 bool InputKey(UWorld* World,const FInputKeyEventArgs& Event);   // true: the menu used the key
 // Silent aim, anti-aim and fake lag only change what is sent to the server, the own picture stays as it is.
 bool SendMove(AAWAnt& Own,FSavedMove_Character& Move);                // false: keep the packet for now
 void MoveSent(AAWAnt& Own);
 bool HoldInput(AAWAnt& Own,EAWCombatInput Input);                     // true: is sent as soon as the server has the right view
 FVector ShotDirection(const AAWAnt& Own,const FVector& Forward);      // the same for single player and the own host
#else
 inline void Tick(AAWAnt&,float){}
 inline void Draw(AAWHUD&,UCanvas&,AAWAnt&){}
 inline bool InputKey(UWorld*,const FInputKeyEventArgs&){return false;}
 inline bool SendMove(AAWAnt&,FSavedMove_Character&){return true;}
 inline void MoveSent(AAWAnt&){}
 inline bool HoldInput(AAWAnt&,EAWCombatInput){return false;}
 inline FVector ShotDirection(const AAWAnt&,const FVector& Forward){return Forward;}
#endif
}
