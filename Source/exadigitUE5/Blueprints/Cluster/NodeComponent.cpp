#include "NodeComponent.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Json.h"
#include "JsonUtilities.h"

// Sets default values
ANodeComponent::ANodeComponent()
{
    PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void ANodeComponent::BeginPlay()
{
    Super::BeginPlay();
}

// Called every frame
void ANodeComponent::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
}
