///kjkjkjkj/:/// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "BlueprintInterfaceLibrary.generated.h"

class FJsonObject;

USTRUCT(BlueprintType,Category = "MM | Propagate Json")
struct FATelemetryStruct
{
    GENERATED_BODY()
public:
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    FString Key = "";
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    double Power = 0.0;
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    FString Remainder = "";
//    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
public:
    FJsonObject JObject;
};

USTRUCT(BlueprintType,Category = "MM | Propagate Json")
struct FARectifierStruct
{
    GENERATED_BODY()
public:
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    double power = 0.0;
};

USTRUCT(BlueprintType,Category = "MM | Propagate Json")
struct FARectifiersStruct
{
    GENERATED_BODY()
public:
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    FARectifierStruct rectifier_0 = FARectifierStruct();
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    FARectifierStruct rectifier_1 = FARectifierStruct();
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    FARectifierStruct rectifier_2 = FARectifierStruct();
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    FARectifierStruct rectifier_3 = FARectifierStruct();
};

USTRUCT(BlueprintType,Category = "MM | Propagate Json")
struct FAChassiStruct
{
    GENERATED_BODY()
public:
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    FARectifiersStruct rectifiers = FARectifiersStruct();
};

USTRUCT(BlueprintType,Category = "MM | Propagate Json")
struct FAChassisStruct
{
    GENERATED_BODY()
public:
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    FAChassiStruct chassis_0 = FAChassiStruct();
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    FAChassiStruct chassis_1 = FAChassiStruct();
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    FAChassiStruct chassis_2 = FAChassiStruct();
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    FAChassiStruct chassis_3 = FAChassiStruct();
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    FAChassiStruct chassis_4 = FAChassiStruct();
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    FAChassiStruct chassis_5 = FAChassiStruct();
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    FAChassiStruct chassis_6 = FAChassiStruct();
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    FAChassiStruct chassis_7 = FAChassiStruct();
};

USTRUCT(BlueprintType,Category = "MM | Propagate Json")
struct FACabinetStruct
{
    GENERATED_BODY()
public:
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    FString type = "";
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    double power = 0.0;
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    FAChassisStruct chassis = FAChassisStruct();
};

USTRUCT(BlueprintType,Category = "MM | Propagate Json")
struct FACabinetsStruct
{
    GENERATED_BODY()
public:
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    FACabinetStruct cabinet_0  = FACabinetStruct();
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    FACabinetStruct cabinet_1  = FACabinetStruct();
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    FACabinetStruct cabinet_2  = FACabinetStruct();
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    FACabinetStruct cabinet_3  = FACabinetStruct();
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    FACabinetStruct cabinet_4  = FACabinetStruct();
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    FACabinetStruct cabinet_5  = FACabinetStruct();
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    FACabinetStruct cabinet_6  = FACabinetStruct();
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    FACabinetStruct cabinet_7  = FACabinetStruct();
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    FACabinetStruct cabinet_8  = FACabinetStruct();
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    FACabinetStruct cabinet_9  = FACabinetStruct();
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    FACabinetStruct cabinet_10 = FACabinetStruct();
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    FACabinetStruct cabinet_11 = FACabinetStruct();
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    FACabinetStruct cabinet_12 = FACabinetStruct();
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    FACabinetStruct cabinet_13 = FACabinetStruct();
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    FACabinetStruct cabinet_14 = FACabinetStruct();
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    FACabinetStruct cabinet_15 = FACabinetStruct();
};

USTRUCT(BlueprintType,Category = "MM | Propagate Json")
struct FARowStruct
{
    GENERATED_BODY()
public:
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    FACabinetsStruct cabinets = FACabinetsStruct();
};
USTRUCT(BlueprintType,Category = "MM | Propagate Json")
struct FARowsStruct
{
    GENERATED_BODY()
public:
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    FARowStruct row_0 = FARowStruct();
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    FARowStruct row_1 = FARowStruct();
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    FARowStruct row_2 = FARowStruct();
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    FARowStruct row_3 = FARowStruct();
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    FARowStruct row_4 = FARowStruct();
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    FARowStruct row_5 = FARowStruct();
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    FARowStruct row_6 = FARowStruct();
};
USTRUCT(BlueprintType,Category = "MM | Propagate Json")
struct FAClusterStruct
{
    GENERATED_BODY()
public:
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    FARowsStruct rows = FARowsStruct();
};


/**
 * 
 */
UCLASS()
class UE5FRONTIERDT_API UBlueprintInterfaceLibrary : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()
public:
    UFUNCTION(BlueprintCallable, Category = "MM | Read File")
    static FString ReadStringFromFile(FString FilePath, bool& bOutSuccess, FString& OutInfoMessage);
    UFUNCTION(BlueprintCallable, Category = "MM | Read Json")
    static FAClusterStruct ReadClusterStructFromJsonFile(FString JsonFilePath, bool& bOutSuccess, FString& OutInfoMessage);
    
    UFUNCTION(BlueprintCallable, Category = "MM | Json")
    static FARowsStruct extractFARowsStruct(FAClusterStruct cluster, bool& bOutSuccess, FString& OutInfoMessage);
    UFUNCTION(BlueprintCallable, Category = "MM | Json")
    static FARowStruct extractFARowStruct(FARowsStruct rows, bool& bOutSuccess, FString& OutInfoMessage);
    UFUNCTION(BlueprintCallable, Category = "MM | Json")
    static FACabinetsStruct extractFACabinetsStruct(FARowStruct row, bool& bOutSuccess, FString& OutInfoMessage);
    UFUNCTION(BlueprintCallable, Category = "MM | Json")
    static FACabinetStruct extractFACabinetStruct(FACabinetsStruct cabinets, bool& bOutSuccess, FString& OutInfoMessage);
    UFUNCTION(BlueprintCallable, Category = "MM | Json")
    static FAChassisStruct extractFAChassisStruct(FACabinetStruct cabinet, bool& bOutSuccess, FString& OutInfoMessage);
    UFUNCTION(BlueprintCallable, Category = "MM | Json")
    static FAChassiStruct extractFAChassiStruct(FAChassisStruct chassis, bool& bOutSuccess, FString& OutInfoMessage);
    UFUNCTION(BlueprintCallable, Category = "MM | Json")
    static FARectifiersStruct extractFARectifiersStruct(FAChassiStruct chassi, bool& bOutSuccess, FString& OutInfoMessage);
    UFUNCTION(BlueprintCallable, Category = "MM | Json")
    static FARectifierStruct extractFARectifierStruct(FARectifiersStruct rectifiers, bool& bOutSuccess, FString& OutInfoMessage);
    UFUNCTION(BlueprintCallable, Category = "MM | Json")
    static double extractPower(FARectifierStruct rectifier, bool& bOutSuccess, FString& OutInfoMessage);
      
    
public:
    static TSharedPtr<FJsonObject> ReadJson(FString JsonFilePath, bool& bOutSuccess, FString& OutInfoMessage);
};
