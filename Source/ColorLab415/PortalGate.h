#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PortalGate.generated.h"
class UBoxComponent;
class UStaticMeshComponent;
class USceneCaptureComponent2D;
class UTextureRenderTarget2D;
class UMaterialInstanceDynamic;
class APawn;
// Each gate renders the destination using the player's transformed viewpoint.
UCLASS()
class COLORLAB415_API APortalGate : public AActor
{
 GENERATED_BODY()
public:
 APortalGate();
 virtual void BeginPlay() override;
 virtual void Tick(float DeltaSeconds) override;
 UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> Surface;
 UPROPERTY(VisibleAnywhere) TObjectPtr<UBoxComponent> Trigger;
 UPROPERTY(VisibleAnywhere) TObjectPtr<USceneCaptureComponent2D> Capture;
 UPROPERTY(EditInstanceOnly,Category="Portal") TObjectPtr<APortalGate> LinkedPortal;
 UPROPERTY(EditAnywhere,Category="Portal") TObjectPtr<UMaterialInterface> PortalMaterial;
 UPROPERTY(EditAnywhere,Category="Portal",meta=(ClampMin="256",ClampMax="2048")) int32 Resolution=1024;
 UPROPERTY(VisibleAnywhere,Category="Portal") TObjectPtr<UTextureRenderTarget2D> RenderTarget;
 UPROPERTY(Transient) TObjectPtr<UMaterialInstanceDynamic> DisplayMaterial;
 UPROPERTY(EditAnywhere,Category="Portal") FString DestinationName=TEXT("Destination");
 void SetResolution(int32 NewResolution);
 int32 Teleports=0;
private:
 TMap<TWeakObjectPtr<APawn>,double> Cooldowns;
 UFUNCTION() void Enter(UPrimitiveComponent* Component,AActor* Other,UPrimitiveComponent* OtherComponent,int32 BodyIndex,bool bFromSweep,const FHitResult& Hit);
};
