#pragma once

#include "CoreMinimal.h"
#include "SystemDataComponent.h"
#include "RAPSDataComponent.generated.h"

UCLASS(meta = (BlueprintSpawnableComponent))
class EXADIGITUE5_API URAPSDataComponent : public USystemDataComponent
{
    GENERATED_BODY()

public:
    // Sets default values for this component's properties
    URAPSDataComponent();

protected:
    // Called when the game starts
    virtual void BeginPlay() override;

public:
    // Called every frame
    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
};
