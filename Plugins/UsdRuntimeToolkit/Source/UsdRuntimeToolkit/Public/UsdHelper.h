#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"

// USD Includes
#include "USDIncludesStart.h"
#include "pxr/usd/usd/stage.h"
#include "pxr/usd/usd/prim.h"
#include "USDIncludesEnd.h"

#include "UsdHelper.generated.h"

UCLASS(Blueprintable)
class USDRUNTIMETOOLKIT_API UUsdHelper : public UObject
{
    GENERATED_BODY()

private:
    pxr::UsdStageRefPtr UsdStage;

public:
    // Load a USD file
    UFUNCTION(BlueprintCallable, Category = "USD")
    void LoadUsdFile(const FString& FilePath);

    // Get the root prim path
    UFUNCTION(BlueprintCallable, Category = "USD")
    FString GetRootPrimPath() const;

    // Get children paths of a given prim
    UFUNCTION(BlueprintCallable, Category = "USD")
    TArray<FString> GetChildrenPaths(const FString& PrimPath) const;
};
