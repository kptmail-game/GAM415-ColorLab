#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LivePortalBeacon.generated.h"
class UStaticMeshComponent;
// A moving destination landmark makes a live capture distinguishable from a still image.
UCLASS()
class COLORLAB415_API ALivePortalBeacon : public AActor
{
 GENERATED_BODY()
public:
 ALivePortalBeacon();
 virtual void BeginPlay() override;
 virtual void Tick(float DeltaSeconds) override;
 UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> Mesh;
private:
 FVector RestPosition;
};
