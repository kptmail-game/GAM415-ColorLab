#include "LivePortalBeacon.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "Engine/World.h"
ALivePortalBeacon::ALivePortalBeacon()
{
 PrimaryActorTick.bCanEverTick=true;
 Mesh=CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MovingLandmark"));
 SetRootComponent(Mesh);
 static ConstructorHelpers::FObjectFinder<UStaticMesh> Shape(TEXT("/Engine/BasicShapes/Cube.Cube"));
 Mesh->SetStaticMesh(Shape.Object);
 Mesh->SetRelativeScale3D(FVector(.65,.65,1.15));
 Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}
void ALivePortalBeacon::BeginPlay(){Super::BeginPlay();RestPosition=GetActorLocation();}
void ALivePortalBeacon::Tick(float DeltaSeconds)
{
 Super::Tick(DeltaSeconds);
 // World animation is captured by the remote gate; it is not a UV/material animation.
 const float Time=GetWorld()->GetTimeSeconds();
 SetActorLocation(RestPosition+FVector(0,0,35*FMath::Sin(Time*2)));
 SetActorRotation(FRotator(15,Time*65,25));
}
