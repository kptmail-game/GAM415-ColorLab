#include "PortalLabMode.h"
#include "PortalGate.h"
#include "Components/InputComponent.h"
#include "Engine/Canvas.h"
#include "EngineUtils.h"
#include "ProceduralTerrain.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
void RunPortalSmokeTest(UWorld* World);
APortalLabPawn::APortalLabPawn(){bUseTerrainLabStart=false;}
void APortalLabPawn::SetupPlayerInputComponent(UInputComponent* Input)
{
 Super::SetupPlayerInputComponent(Input);
 Input->BindKey(EKeys::T,IE_Pressed,this,&APortalLabPawn::ToggleResolution);
}
void APortalLabPawn::ToggleResolution()
{
 for(TActorIterator<APortalGate> It(GetWorld());It;++It)It->SetResolution(It->Resolution==1024?2048:1024);
}
void APortalLabHUD::DrawHUD()
{
 Super::DrawHUD();if(!Canvas)return;
 int32 Count=0,Resolution=0;for(TActorIterator<APortalGate> It(GetWorld());It;++It){Count+=It->Teleports;Resolution=It->Resolution;}
 DrawRect(FLinearColor(0.015f,.025f,.04f,.85f),16,16,900,106);
 DrawText(TEXT("RELAY STATION | PORTAL LAB"),FLinearColor::White,28,24,nullptr,1.3);
 DrawText(TEXT("WASD move | Mouse aim | Left click dig | Right click raise | Space jump | T resolution | R reset"),FLinearColor(.65f,.85f,1),28,54);
 DrawText(FString::Printf(TEXT("Walk through the glowing gates | Teleports: %d | Live targets: %d x %d"),Count,Resolution,Resolution),FLinearColor(.8,1,.7),28,76);
 if(auto* P=Cast<ATerrainLabPawn>(GetOwningPawn());P&&P->Terrain)
  DrawText(FString::Printf(TEXT("Sculpting courtyard through orange room | Rifle shots: %d | Terrain impacts: %d"),P->ShotsFired,P->Terrain->EditCount),FLinearColor::White,28,98);
 DrawLine(Canvas->ClipX/2-6,Canvas->ClipY/2,Canvas->ClipX/2+6,Canvas->ClipY/2,FLinearColor::White);
 DrawLine(Canvas->ClipX/2,Canvas->ClipY/2-6,Canvas->ClipX/2,Canvas->ClipY/2+6,FLinearColor::White);
}
APortalLabMode::APortalLabMode(){DefaultPawnClass=APortalLabPawn::StaticClass();HUDClass=APortalLabHUD::StaticClass();}
void APortalLabMode::BeginPlay()
{
 Super::BeginPlay();
 if(FParse::Param(FCommandLine::Get(),TEXT("PortalSmokeTest")))RunPortalSmokeTest(GetWorld());
}

