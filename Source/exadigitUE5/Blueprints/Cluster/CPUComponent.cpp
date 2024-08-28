#include "CPUComponent.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Json.h"
#include "JsonUtilities.h"

// Sets default values
ACPUComponent::ACPUComponent()
{
    PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void ACPUComponent::BeginPlay()
{
    Super::BeginPlay();
}

// Called every frame
void ACPUComponent::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
}

void ACPUComponent::ParseJSON(TSharedPtr<FJsonObject> JsonObject)
{
}
