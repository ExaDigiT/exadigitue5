// see COPYRIGHT file.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "ColorUtils.generated.h"

/**
 * 
 */
UCLASS()
class EXADIGITUE5_API UColorUtils : public UObject
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, Category = "Colors")
    static FLinearColor GetDistinguishableColor(int32 n);
};