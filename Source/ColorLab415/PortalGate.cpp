#include "PortalGate.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SceneCaptureComponent2D.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Camera/PlayerCameraManager.h"
#include "Kismet/GameplayStatics.h"
#include "UObject/ConstructorHelpers.h"
#include "EngineUtils.h"

APortalGate::APortalGate()
{
 PrimaryActorTick.bCanEverTick=true;
 PrimaryActorTick.TickGroup=TG_PostUpdateWork;
 auto* Root=CreateDefaultSubobject<USceneComponent>(TEXT("PortalRoot"));SetRootComponent(Root);
 Surface=CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PortalDisplay"));Surface->SetupAttachment(Root);
 static ConstructorHelpers::FObjectFinder<UStaticMesh> Plane(TEXT("/Engine/BasicShapes/Plane.Plane"));
 Surface->SetStaticMesh(Plane.Object);Surface->SetRelativeRotation(FRotator(90,0,0));
 Surface->SetRelativeScale3D(FVector(3.2,2.2,1));Surface->SetCollisionEnabled(ECollisionEnabled::NoCollision);
 Trigger=CreateDefaultSubobject<UBoxComponent>(TEXT("PortalOverlap"));Trigger->SetupAttachment(Root);
 Trigger->SetBoxExtent(FVector(22,105,155));Trigger->SetCollisionProfileName(TEXT("Trigger"));
 Trigger->OnComponentBeginOverlap.AddDynamic(this,&APortalGate::Enter);
 Capture=CreateDefaultSubobject<USceneCaptureComponent2D>(TEXT("DestinationCapture"));Capture->SetupAttachment(Root);
 Capture->bCaptureEveryFrame=false;Capture->bCaptureOnMovement=false;
 Capture->CaptureSource=ESceneCaptureSource::SCS_FinalColorLDR;
 Capture->bEnableClipPlane=true;
}
void APortalGate::BeginPlay()
{
 Super::BeginPlay();
 // Runtime targets are unique per gate. Increasing resolution reallocates this target.
 RenderTarget=NewObject<UTextureRenderTarget2D>(this);
 RenderTarget->RenderTargetFormat=RTF_RGBA8;RenderTarget->ClearColor=FLinearColor::Black;
 RenderTarget->InitAutoFormat(Resolution,Resolution);RenderTarget->UpdateResourceImmediate(true);
 Capture->TextureTarget=RenderTarget;
 if(PortalMaterial)
 {
  DisplayMaterial=UMaterialInstanceDynamic::Create(PortalMaterial,this);
  DisplayMaterial->SetTextureParameterValue(TEXT("PortalView"),RenderTarget);
  Surface->SetMaterial(0,DisplayMaterial);
 }
 // Hide portal displays in captures to avoid feedback loops from recursive capture.
 for(TActorIterator<APortalGate> It(GetWorld());It;++It)Capture->HideComponent(It->Surface);
}
void APortalGate::SetResolution(int32 NewResolution)
{
 Resolution=FMath::Clamp(NewResolution,256,2048);
 if(RenderTarget)RenderTarget->ResizeTarget(Resolution,Resolution);
 UE_LOG(LogTemp,Display,TEXT("PORTAL_RESOLUTION %s %d"),*GetName(),Resolution);
}
void APortalGate::Tick(float DeltaSeconds)
{
 Super::Tick(DeltaSeconds);
 auto* PC=UGameplayStatics::GetPlayerController(this,0);
 if(!LinkedPortal||!PC||!PC->PlayerCameraManager||!RenderTarget)return;
 const APlayerCameraManager* Camera=PC->PlayerCameraManager.Get();
 // Preserve the player's distance and lateral/vertical offsets in source-local space.
 // A 180-degree turn maps looking into the source to looking outward from the exit.
 const FQuat HalfTurn(FVector::UpVector,PI);
 const FTransform Source=GetActorTransform(),Dest=LinkedPortal->GetActorTransform();
 const FVector Local=Source.InverseTransformPosition(Camera->GetCameraLocation());
 const FVector Remote=Dest.TransformPosition(HalfTurn.RotateVector(Local));
 const FQuat Relative=Source.GetRotation().Inverse()*Camera->GetCameraRotation().Quaternion();
 Capture->SetWorldLocationAndRotation(Remote,Dest.GetRotation()*HalfTurn*Relative);
 Capture->FOVAngle=Camera->GetFOVAngle();
 // Match the player's viewport aspect so screen-space material UVs align the live view.
 int32 Width=0,Height=0;PC->GetViewportSize(Width,Height);
 if(Width>0&&Height>0)
 {
  const float HalfFov=FMath::DegreesToRadians(Capture->FOVAngle*.5f);
  Capture->bUseCustomProjectionMatrix=true;
  Capture->CustomProjectionMatrix=FReversedZPerspectiveMatrix(HalfFov,float(Width),float(Height),10.f);
 }
 Capture->ClipPlaneBase=LinkedPortal->GetActorLocation()+LinkedPortal->GetActorForwardVector()*2;
 Capture->ClipPlaneNormal=LinkedPortal->GetActorForwardVector();
 Capture->CaptureScene();
}
void APortalGate::Enter(UPrimitiveComponent*,AActor* Other,UPrimitiveComponent*,int32,bool,const FHitResult&)
{
 auto* Pawn=Cast<APawn>(Other);
 if(!LinkedPortal||!Pawn||!Pawn->IsPlayerControlled())return;
 const double Now=GetWorld()->GetTimeSeconds();
 if(const double* Until=Cooldowns.Find(Pawn);Until&&Now<*Until)return;
 // Place the capsule outside the exit trigger and suppress immediate return overlaps.
 Cooldowns.Add(Pawn,Now+1.0);LinkedPortal->Cooldowns.Add(Pawn,Now+1.0);
 FVector Exit=LinkedPortal->GetActorLocation()+LinkedPortal->GetActorForwardVector()*155;
 Exit.Z=LinkedPortal->GetActorLocation().Z-62;
 const FRotator Facing(0,LinkedPortal->GetActorRotation().Yaw,0);
 if(Pawn->TeleportTo(Exit,Facing,false,false))
 {
  if(Pawn->GetController())Pawn->GetController()->SetControlRotation(Facing);
  if(auto* Character=Cast<ACharacter>(Pawn))Character->GetCharacterMovement()->StopMovementImmediately();
  ++Teleports;
  UE_LOG(LogTemp,Display,TEXT("PORTAL_TELEPORT %s -> %s location=%s facingYaw=%.1f"),*GetName(),*LinkedPortal->GetName(),*Exit.ToString(),Facing.Yaw);
 }
}
