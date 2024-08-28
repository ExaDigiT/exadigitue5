#include "GPUComponent.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Json.h"
#include "JsonUtilities.h"

// Sets default values
AGPUComponent::AGPUComponent()
{
    PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void AGPUComponent::BeginPlay()
{
    Super::BeginPlay();
}

// Called every frame
void AGPUComponent::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
}

void AGPUComponent::ParseJSON(TSharedPtr<FJsonObject> JsonObject)
{
}
