#pragma once
#include "CoreMinimal.h"
#include "TerrainLabMode.h"
#include "PortalLabMode.generated.h"
UCLASS()
class COLORLAB415_API APortalLabPawn : public ATerrainLabPawn
{
 GENERATED_BODY()
public:
 APortalLabPawn();
 virtual void SetupPlayerInputComponent(UInputComponent* Input) override;
 void ToggleResolution();
};
UCLASS()
class COLORLAB415_API APortalLabHUD : public AHUD
{
 GENERATED_BODY()
public: virtual void DrawHUD() override;
};
UCLASS()
class COLORLAB415_API APortalLabMode : public AGameModeBase
{
 GENERATED_BODY()
public: APortalLabMode();
 virtual void BeginPlay() override;
};
