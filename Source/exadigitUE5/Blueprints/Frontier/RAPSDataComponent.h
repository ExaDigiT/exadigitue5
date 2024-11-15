#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Serialization/JsonSerializer.h"
#include "BlueprintInterfaceLibrary.h"
#include "SystemDataComponent.h"
#include "HttpModule.h"
#include "Interfaces/IHttpRequest.h"
#include "Interfaces/IHttpResponse.h"
#include "JsonObjectConverter.h"
#include "../CentralEnergyPlant/CentralEnergyPlant.h"
#include "RAPSDataComponent.generated.h"

// Define the FSimulationResult struct
USTRUCT(BlueprintType)
struct FSimulationResult
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    FString Id = "";

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    FString User = "";

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    FString State = "";

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    FString ErrorMessages = "";

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    FString Start = "";

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    FString End = "";

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    FString ExecutionStart = "";

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    FString ExecutionEnd = "";

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    int32 Progress = 0;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    TMap<FString, FString> Config = {{ TEXT(""), TEXT("") }};
};

USTRUCT(BlueprintType)
struct FJob
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    FString name = "";

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    int32 allocation_nodes = 0;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    FString time_submission = "";

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    FString time_limit = "";

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    int32 cpu_util = 0;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    int32 gpu_util = 0;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    TArray<int32> cpu_trace = { {0} };

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    TArray<int32> gpu_trace = { {0} };

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    FString end_state = "";
};

USTRUCT(BlueprintType)
struct FScheduler
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    bool Enabled = false;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    TArray<int32> DownNodes = { {0} };

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    FString JobsMode = "";

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    TArray<FJob> Jobs = { {""}};

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    int32 Seed = 0;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    int32 NumJobs = 0;
};

USTRUCT(BlueprintType)
struct FCooling
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    bool Enabled = false;
};

USTRUCT(BlueprintType)
struct FSimulationConfig
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    FString Start = "";

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    FString End = "";

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    FString System = "";

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    FScheduler Scheduler = FScheduler();

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    FCooling Cooling = FCooling();
};

UCLASS(meta = (BlueprintSpawnableComponent))
class EXADIGITUE5_API URAPSDataComponent : public USystemDataComponent
{
    GENERATED_BODY()

public:
    UPROPERTY(BlueprintReadWrite, Category = "Simulation")
    FString CurrentSimId = "";

    // Sets default values for this component's properties
    URAPSDataComponent();

    // Called every frame
    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
    FString TokenPath;

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
    // Time bounds for a simulation
    FDateTime MinTimeBound = FDateTime::MinValue();

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
    FDateTime MaxTimeBound = FDateTime::MaxValue();

    // Function to convert DateTime object to an isostring
    UFUNCTION(BlueprintCallable, Category = "Helper Methods")
    static FString DateTimeToISO8601String(const FDateTime& DateTime);

    // Function to convert DateTime to Unix time integer
    UFUNCTION(BlueprintCallable, Category = "Helper Methods")
    static int64 DateTimeToUnixTimestamp(const FDateTime& DateTime);

    UFUNCTION(BlueprintCallable, Category = "Simulation")
    void RunSimulation(const FSimulationConfig& SimulationConfig);

    UFUNCTION(BlueprintCallable, Category = "Simulation")
    void GetSimulationList(const TArray<FString>& Fields, const int32 Limit, const int32 offset);

    UFUNCTION(BlueprintCallable, Category = "Simulation")
    void GetSimulationById(const FString& SimulationId);

    UFUNCTION(BlueprintCallable, Category = "Simulation")
    void GetCEPCoolingData(ACentralEnergyPlant* CoolingPlant, const FString& SimulationId, const FString& Start, const FString& End, const TArray<FString>& Fields, const FString& Granularity, const FString& Resolution);

    UFUNCTION(BlueprintCallable, Category = "Simulation")
    void GetCduCoolingData(AFrontier* Cluster, const FString& SimulationId, const FString& Start, const FString& End, const TArray<FString>& Fields, const FString& Granularity, const FString& Resolution);

    UFUNCTION(BlueprintCallable, Category = "Simulation")
    void GetSchedulerJobs(const FString& SimulationId, const FString& Start, const FString& End, const FString& TimeTravel, const int32 Limit, const int32 Offset, const TArray<FString>& Fields);

    UFUNCTION(BlueprintCallable, Category = "Simulation")
    void GetSchedulerSystemStats(const FString& SimulationId, const FString& Start, const FString& End, const FString& Granularity, const FString& Resolution);

private:
    // Called when the game starts
    virtual void BeginPlay() override;

    // Function to handle the HTTP response for RunSimulation
    void OnRunSimulationResponse(FHttpRequestPtr Request, FHttpResponsePtr Response, bool bWasSuccessful);

    // Function to handle the HTTP response for GetSimulationById
    void OnGetSimulationByIdResponse(FHttpRequestPtr Request, FHttpResponsePtr Response, bool bWasSuccessful);

    // Function to handle the HTTP response for GetSchedulerJobs
    void OnGetSchedulerJobsResponse(FHttpRequestPtr Request, FHttpResponsePtr Response, bool bWasSuccessful);

    // Function to handle the HTTP response for GetSchedulerSystemStats
    void OnGetSchedulerSystemStatsResponse(FHttpRequestPtr Request, FHttpResponsePtr Response, bool bWasSuccessful);


    void PropagateCEPData(ACentralEnergyPlant* CoolingPlant, TSharedPtr<FJsonObject> Data);

    void PropagateCDUData(AFrontier* Cluster, TSharedPtr<FJsonObject> Data);

    void LogArray(const TArray<double>& Array, const FString& ArrayName);

    // Add the declaration for SimulationQueue
    TArray<FSimulationResult> SimulationQueue;
};
