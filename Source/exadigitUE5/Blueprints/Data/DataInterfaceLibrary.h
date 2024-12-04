#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "DataInterfaceLibrary.generated.h"

class FJsonObject;

USTRUCT(BlueprintType, Category = "Data")
struct FSimulationStruct
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Data")
    FString id = "";

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Data")
    FString user = "";

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Data")
    FString system = "";

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Data")
    FString state = "";

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Data")
    FString start = "";

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Data")
    FString end = "";

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Data")
    FString execution_start = "";

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Data")
    FString execution_end = "";

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Data")
    FString progress_date = "";

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Data")
    int32 progress = 0;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Data")
    TMap<FString, FString> Config = { { TEXT(""), TEXT("") } };
};
