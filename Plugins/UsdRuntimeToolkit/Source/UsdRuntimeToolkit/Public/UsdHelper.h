#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "UsdHelper.generated.h"

// Forward declaration for AUsdStageActor
class AUsdStageActor;

UCLASS(Blueprintable)
class USDRUNTIMETOOLKIT_API UUsdHelper : public UObject
{
    GENERATED_BODY()

public:
    // Load a USD file and set it on the provided USDStageActor
    UFUNCTION(BlueprintCallable, Category = "USD")
    void LoadUsdFile(const FString& FilePath, AUsdStageActor* StageActor);
};
