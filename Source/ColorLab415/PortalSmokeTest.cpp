// Opt-in integration check: launch the saved map with -game -PortalSmokeTest.
#include "PortalLabMode.h"
#include "PortalGate.h"
#include "EngineUtils.h"
#include "Engine/World.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Components/SceneCaptureComponent2D.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetRenderingLibrary.h"
#include "GameFramework/PlayerController.h"
#include "TimerManager.h"
#include "Misc/Paths.h"
#include "HighResScreenshot.h"
#include "UnrealClient.h"
#include "ProceduralTerrain.h"
#include "Camera/CameraComponent.h"

void RunPortalSmokeTest(UWorld* World)
{
 FTimerHandle Start;
 World->GetTimerManager().SetTimer(Start,[World]()
 {
  TArray<APortalGate*> Gates;
  for(TActorIterator<APortalGate> It(World);It;++It)Gates.Add(*It);
  auto* PC=UGameplayStatics::GetPlayerController(World,0);
  APawn* Pawn=PC?PC->GetPawn().Get():nullptr;
  if(Gates.Num()!=2||!Pawn){UE_LOG(LogTemp,Error,TEXT("PORTAL_TEST FAIL missing gates/player"));return;}
  auto* A=Gates[0];auto* B=A->LinkedPortal.Get();
  const bool Linked=B&&B->LinkedPortal==A;
  UE_LOG(LogTemp,Display,TEXT("PORTAL_TEST links=%d targets=%d"),Linked,A->RenderTarget&&B&&B->RenderTarget&&A->RenderTarget!=B->RenderTarget);
  FScreenshotRequest::RequestScreenshot(FPaths::ProjectSavedDir()/TEXT("Screenshots/Week5-start.png"),false,false);
  FTimerHandle Near;
  World->GetTimerManager().SetTimer(Near,[World,Pawn,PC,A]()
  {
   Pawn->SetActorLocation(A->GetActorLocation()+A->GetActorForwardVector()*350-FVector(0,0,62),false);
   PC->SetControlRotation((-A->GetActorForwardVector()).Rotation());
   FTimerHandle Shot;
   World->GetTimerManager().SetTimer(Shot,[World,A]()
   {
    FScreenshotRequest::RequestScreenshot(FPaths::ProjectSavedDir()/TEXT("Screenshots/Week5-near.png"),false,false);
    UKismetRenderingLibrary::ExportRenderTarget(World,A->RenderTarget,FPaths::ProjectSavedDir()/TEXT("Screenshots"),TEXT("Week5-capture.png"));
    UE_LOG(LogTemp,Display,TEXT("PORTAL_TEST capture=%s rotation=%s"),*A->Capture->GetComponentLocation().ToString(),*A->Capture->GetComponentRotation().ToString());
    // Two actual GPU target exports with an unmoving camera prove that the world
    // animation reaches the texture; a non-null texture pointer alone cannot.
    UKismetRenderingLibrary::ExportRenderTarget(World,A->RenderTarget,FPaths::ProjectSavedDir()/TEXT("Screenshots"),TEXT("Week6-live-before.png"));
    FTimerHandle Live;
    World->GetTimerManager().SetTimer(Live,[World,A]()
    {
     UKismetRenderingLibrary::ExportRenderTarget(World,A->RenderTarget,FPaths::ProjectSavedDir()/TEXT("Screenshots"),TEXT("Week6-live-after.png"));
     FScreenshotRequest::RequestScreenshot(FPaths::ProjectSavedDir()/TEXT("Screenshots/Week6-live-view.png"),false,false);
    },.7f,false);
   },1.f,false);
  },1.f,false);
  FTimerHandle Sideways;
  World->GetTimerManager().SetTimer(Sideways,[World,Pawn,PC,A,B]()
  {
   const FVector OldCapture=A->Capture->GetComponentLocation();
   const FVector Offset=A->GetActorRightVector()*120;
   Pawn->SetActorLocation(Pawn->GetActorLocation()+Offset,false);
   PC->SetControlRotation((-A->GetActorForwardVector()).Rotation());
   FTimerHandle Check;
   World->GetTimerManager().SetTimer(Check,[World,A,B,OldCapture]()
   {
    const FVector ExpectedDelta=-B->GetActorRightVector()*120;
    const FVector ActualDelta=A->Capture->GetComponentLocation()-OldCapture;
    UE_LOG(LogTemp,Display,TEXT("PORTAL_TEST lateral_parallax=%d delta=%s"),(ActualDelta-ExpectedDelta).Size()<2,*ActualDelta.ToString());
    FScreenshotRequest::RequestScreenshot(FPaths::ProjectSavedDir()/TEXT("Screenshots/Week6-sideways.png"),false,false);
   },.5f,false);
  },3.f,false);
  FTimerHandle Enter;
  World->GetTimerManager().SetTimer(Enter,[World,Pawn,PC,A,B]()
  {
   // Move the real player capsule into the actual overlap volume; do not call Enter directly.
   Pawn->SetActorLocation(A->GetActorLocation()-FVector(0,0,62),false);
   FTimerHandle Verify;
   World->GetTimerManager().SetTimer(Verify,[World,Pawn,PC,A,B]()
   {
    const FVector Expected=B->GetActorLocation()+B->GetActorForwardVector()*155-FVector(0,0,62);
    const bool Arrived=FVector::Dist2D(Pawn->GetActorLocation(),Expected)<5&&A->Teleports==1;
    const bool Facing=FMath::Abs(FMath::FindDeltaAngleDegrees(PC->GetControlRotation().Yaw,B->GetActorRotation().Yaw))<1;
    A->SetResolution(2048);B->SetResolution(2048);
    UE_LOG(LogTemp,Display,TEXT("PORTAL_TEST outbound=%d facing=%d resolution=%d"),Arrived,Facing,A->RenderTarget->SizeX==2048&&B->RenderTarget->SizeY==2048);
    FScreenshotRequest::RequestScreenshot(FPaths::ProjectSavedDir()/TEXT("Screenshots/Week5-exit.png"),false,false);
    auto* Rifle=Cast<ATerrainLabPawn>(Pawn);
    Pawn->SetActorLocation(FVector(5550,0,98),false);
    PC->SetControlRotation((FVector(6100,0,0)-Rifle->Camera->GetComponentLocation()).Rotation());
    FTimerHandle Fire;
    World->GetTimerManager().SetTimer(Fire,[World,Rifle]()
    {
     Rifle->FireWeapon(-1);
     FTimerHandle Raise;
     World->GetTimerManager().SetTimer(Raise,[World,Rifle]()
     {
      UE_LOG(LogTemp,Display,TEXT("PORTAL_TEST terrain_dig=%d"),Rifle->Terrain&&Rifle->Terrain->EditCount==1);
      Rifle->FireWeapon(1);
      FTimerHandle VerifyTerrain;
      World->GetTimerManager().SetTimer(VerifyTerrain,[Rifle]()
      {
       UE_LOG(LogTemp,Display,TEXT("PORTAL_TEST terrain_raise=%d"),Rifle->Terrain&&Rifle->Terrain->EditCount==2);
       FScreenshotRequest::RequestScreenshot(FPaths::ProjectSavedDir()/TEXT("Screenshots/Week5-terrain.png"),false,false);
       Rifle->ResetTerrain();
       UE_LOG(LogTemp,Display,TEXT("PORTAL_TEST terrain_reset=%d"),Rifle->Terrain&&Rifle->Terrain->EditCount==0);
      },1.f,false);
     },1.f,false);
    },.3f,false);
    FTimerHandle Back;
    World->GetTimerManager().SetTimer(Back,[World,Pawn,PC,A,B]()
    {
     Pawn->SetActorLocation(B->GetActorLocation()-FVector(0,0,62),false);
     FTimerHandle Final;
     World->GetTimerManager().SetTimer(Final,[Pawn,PC,A,B]()
     {
      const FVector Expected=A->GetActorLocation()+A->GetActorForwardVector()*155-FVector(0,0,62);
      UE_LOG(LogTemp,Display,TEXT("PORTAL_TEST return=%d facing=%d no_bounce=%d"),FVector::Dist2D(Pawn->GetActorLocation(),Expected)<5,FMath::Abs(FMath::FindDeltaAngleDegrees(PC->GetControlRotation().Yaw,A->GetActorRotation().Yaw))<1,A->Teleports==1&&B->Teleports==1);
      UE_LOG(LogTemp,Display,TEXT("PORTAL_TEST COMPLETE"));
      FGenericPlatformMisc::RequestExit(false);
     },1.5f,false);
    },4.f,false);
   },1.5f,false);
  },5.f,false);
 },4.f,false);
}


