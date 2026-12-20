// Test cheat for Ant Wars: aimbot, trigger bot, player overlay and movement helpers like the
// "multihacks" of older shooters. It exists to test our own cheat detection.
//
// The code is only compiled into the separate cheat edition (build option
// -ProjectDefine:AW_TEST_CHEATS=1). Two locks keep it away from normal matches:
//  1. The cheat edition uses its own network protocol, so normal servers refuse the connection.
//  2. In a network match nothing works unless the server allows it.
#pragma once

#include "CoreMinimal.h"

class AAWAnt;
class AAWHUD;
class UCanvas;
class UWorld;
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
#else
 inline void Tick(AAWAnt&,float){}
 inline void Draw(AAWHUD&,UCanvas&,AAWAnt&){}
 inline bool InputKey(UWorld*,const FInputKeyEventArgs&){return false;}
#endif
}
