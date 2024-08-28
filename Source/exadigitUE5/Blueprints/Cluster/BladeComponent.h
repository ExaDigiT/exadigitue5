#pragma once

#include "CoreMinimal.h"
#include "ClusterComponent.h"
#include "BladeComponent.generated.h"

UCLASS()
class EXADIGITUE5_API ABladeComponent : public AClusterComponent
{
    GENERATED_BODY()

public:
    // Sets default values for this actor's properties
    ABladeComponent();

protected:
    // Called when the game starts or when spawned
    virtual void BeginPlay() override;

public:
    // Called every frame
    virtual void Tick(float DeltaTime) override;

    // Function to spawn components based on JSON configuration
    /*UFUNCTION(BlueprintCallable, Category = "Spawning")
    void SpawnComponentInSlot(FString SlotName, FVector Position, FVector Rotation) override;*/


private:
    // Helper function to parse the JSON and populate properties
    void ParseJSON(TSharedPtr<FJsonObject> JsonObject);
};
