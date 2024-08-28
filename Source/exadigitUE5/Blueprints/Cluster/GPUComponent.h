#pragma once

#include "CoreMinimal.h"
#include "ClusterComponent.h"
#include "GPUComponent.generated.h"

UCLASS()
class EXADIGITUE5_API AGPUComponent : public AClusterComponent
{
    GENERATED_BODY()

public:
    // Sets default values for this actor's properties
    AGPUComponent();

protected:
    // Called when the game starts or when spawned
    virtual void BeginPlay() override;

public:
    // Called every frame
    virtual void Tick(float DeltaTime) override;

private:
    // Helper function to parse the JSON and populate properties
    void ParseJSON(TSharedPtr<FJsonObject> JsonObject);
};
