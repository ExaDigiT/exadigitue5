#include "RAPSDataComponent.h"

// Sets default values for this component's properties
URAPSDataComponent::URAPSDataComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
}

// Called when the game starts
void URAPSDataComponent::BeginPlay()
{
    Super::BeginPlay();
}

// Called every frame
void URAPSDataComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}
