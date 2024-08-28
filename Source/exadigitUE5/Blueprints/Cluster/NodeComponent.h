#pragma once

#include "CoreMinimal.h"
#include "ClusterComponent.h"
#include "NodeComponent.generated.h"

UCLASS()
class EXADIGITUE5_API ANodeComponent : public AClusterComponent
{
    GENERATED_BODY()

public:
    // Sets default values for this actor's properties
    ANodeComponent();

    UFUNCTION(BlueprintImplementableEvent)
    void SpawnChildren(FAClusterChildComponent ChildComponent);
protected:
    // Called when the game starts or when spawned
    virtual void BeginPlay() override;

public:
    // Called every frame
    virtual void Tick(float DeltaTime) override;

    // Function to spawn components based on JSON configuration
    /*UFUNCTION(BlueprintCallable, Category = "Spawning")
    void SpawnComponentInSlot(FString SlotName, FVector Position, FVector Rotation) override;*/
};
