#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h" // Change this to ActorComponent
#include "UsdHelper.generated.h"

UCLASS(Blueprintable, ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class USDRUNTIMETOOLKIT_API UUsdHelper : public UActorComponent
{
    GENERATED_BODY()

public:
    // Constructor
    UUsdHelper();

    // Function to load a USD file
    UFUNCTION(BlueprintCallable, Category = "USD")
    void LoadUsdFile(const FString& FilePath, class AUsdStageActor* StageActor);
};
