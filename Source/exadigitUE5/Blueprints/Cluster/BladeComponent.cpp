#include "BladeComponent.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Json.h"
#include "JsonUtilities.h"

// Sets default values
ABladeComponent::ABladeComponent()
{
    PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void ABladeComponent::BeginPlay()
{
    Super::BeginPlay();
}

// Called every frame
void ABladeComponent::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
}

void ABladeComponent::ParseJSON(TSharedPtr<FJsonObject> JsonObject)
{
    // Parse dimensions
    /*const TSharedPtr<FJsonObject> DimensionsObject = JsonObject->GetObjectField("GPU")->GetObjectField("Dimensions");
    Dimensions.X = DimensionsObject->GetNumberField("Width");
    Dimensions.Y = DimensionsObject->GetNumberField("Height");
    Dimensions.Z = DimensionsObject->GetNumberField("Thickness");*/

    // Parse and spawn child components
    // Want to go through each child in json list, then add to a list of child component structs

    // Later when spawning children we can iterate through that list and call BP Event SpawnChild for each one
}
