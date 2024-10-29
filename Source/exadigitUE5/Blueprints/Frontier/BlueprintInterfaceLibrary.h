// Fill out your copyright notice in the Description page of Project Settings.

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
    double power = 0.0;
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    FString Remainder = "";
//    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
public:
//    FJsonObject JObject;
};

USTRUCT(BlueprintType,Category = "MM | Propagate Json")
struct FARectifierStruct
{
    GENERATED_BODY()
public:
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    double power = 0.0;
    double power_max = 4000.0;
};


USTRUCT(BlueprintType, Category = "MM | Propagate Json")
struct FACPUStruct
{
    GENERATED_BODY()
public:
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    double power = 0.0;
};


USTRUCT(BlueprintType, Category = "MM | Propagate Json")
struct FAGPUStruct
{
    GENERATED_BODY()
public:
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    double power = 0.0;
};


USTRUCT(BlueprintType, Category = "MM | Propagate Json")
struct FADIMMStruct
{
    GENERATED_BODY()
public:
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    double power = 0.0;
};

USTRUCT(BlueprintType, Category = "MM | Propagate Json")
struct FANodeStruct
{
    GENERATED_BODY()

protected:
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    TMap<int32, FACPUStruct> cpus;
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    TMap<int32, FAGPUStruct> gpus;
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    TMap<int32, FADIMMStruct> dimms;

public:
    FACPUStruct* GetCPU(int32 Index);
    FAGPUStruct* GetGPU(int32 Index);
    FADIMMStruct* GetDIMM(int32 Index);

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "MM | Node")
    int jobID = 0;
};


USTRUCT(BlueprintType, Category = "MM | Propagate Json")
struct FABladeStruct
{
    GENERATED_BODY()

protected:
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    TMap<int32, FANodeStruct> nodes;

public:
    FANodeStruct* GetNode(int32 Index);
};


USTRUCT(BlueprintType,Category = "MM | Propagate Json")
struct FAChassiStruct
{
    GENERATED_BODY()

protected:
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    TMap<int32, FARectifierStruct> rectifiers;
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    TMap<int32, FABladeStruct> blades;

public:
    FARectifierStruct* GetRectifier(int32 Index);
    FABladeStruct* GetBlade(int32 Index);
}; 


USTRUCT(BlueprintType,Category = "MM | Propagate Json")
struct FACabinetStruct
{
    GENERATED_BODY()

protected:
    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "MM | Propagate Json")
    TMap<int32, FAChassiStruct> chassis;

public:
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    FString type = "";
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    double power = 0.0;

    // From RAPS, to be displayed on rack cabinets
    double rack_power = 0.0;
    double rack_loss = 0.0;

    // From RAPS, to be displayed on cdu cabinets
    double total_power = 0.0;
    double total_loss = 0.0;

    // FMU Outputs that are on Frontier
    // Would only be populated on a CDU cabinet
    double work_done_by_cdup = 0.0;
    double rack_return_temp = 0.0;
    double rack_supply_temp = 0.0;
    double rack_supply_pressure = 0.0;
    double rack_return_pressure = 0.0;
    double rack_flowrate = 0.0;

    FAChassiStruct* GetChassi(int32 Index);
};


USTRUCT(BlueprintType,Category = "MM | Propagate Json")
struct FARowStruct
{
    GENERATED_BODY()

protected:
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    TMap<int32, FACabinetStruct> cabinets;

public:
    FACabinetStruct* GetComputeRackCabinet(int32 Index);
    FACabinetStruct* GetCDUCabinet(int32 Index);
};

USTRUCT(BlueprintType, Category = "MM | Propagate Json")
struct FACoolingStruct
{
    GENERATED_BODY()

public:
    // flowrates
    double htw_flowrate = 0.0;
    double ctw_flowrate = 0.0;
    double cdu_loop_bypass_flowrate = 0.0;

    // pressures
    double htw_return_pressure = 0.0;
    double htw_supply_pressure = 0.0;
    double ctw_return_pressure = 0.0;
    double ctw_supply_pressure = 0.0;

    // temperatures
    double htw_return_temp = 0.0;
    double htw_supply_temp = 0.0;
    double ctw_return_temp =0.0;
    double ctw_supply_temp = 0.0;
    double facility_return_temp = 0.0;

    // power consumption
    double power_consumption_htwps = 0.0;
    double power_consumption_ctwps = 0.0;
    double power_consumption_fan = 0.0;

    // staging
    double nehxs_staged = 0.0;
    double ncts_staged = 0.0;
    double nctwps_staged = 0.0;
    double nhtwps_staged = 0.0;

    // misc
    double htwp_speed = 0.0;
    double pue_output = 0.0;
};


USTRUCT(BlueprintType,Category = "MM | Propagate Json")
struct FAClusterStruct
{
    GENERATED_BODY()

protected:
    UPROPERTY(BlueprintReadWrite,EditAnywhere,Category = "MM | Propagate Json")
    TMap<int32, FARowStruct> rows;

public:
    FARowStruct* GetRow(int32 Index);
};


/**
 * 
 */
UCLASS()
class EXADIGITUE5_API UBlueprintInterfaceLibrary : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()
public:
    UFUNCTION(BlueprintCallable, Category = "MM | Read File")
    static FString ReadStringFromFile(FString FilePath, bool& bOutSuccess, FString& OutInfoMessage);

public:
    static TSharedPtr<FJsonObject> ReadJson(FString JsonFilePath, bool& bOutSuccess, FString& OutInfoMessage);

    UFUNCTION(BlueprintCallable)
    static FString ResolvePath(FString Path);
};
