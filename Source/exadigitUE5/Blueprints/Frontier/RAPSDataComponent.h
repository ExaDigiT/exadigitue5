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
#include "RAPSDataComponent.generated.h"

// Define the FSimulationResult struct
USTRUCT(BlueprintType)
struct FSimulationResult
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    FString Id;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    FString User;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    FString State;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    FString ErrorMessages;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    FString Start;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    FString End;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    FString ExecutionStart;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    FString ExecutionEnd;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    int32 Progress;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    TMap<FString, FString> Config;
};

USTRUCT(BlueprintType)
struct FJob
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    FString name;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    int32 allocation_nodes;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    FString time_submission;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    FString time_limit;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    int32 cpu_util;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    int32 gpu_util;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    TArray<int32> cpu_trace;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    TArray<int32> gpu_trace;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    FString end_state;
};

USTRUCT(BlueprintType)
struct FScheduler
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    bool Enabled;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    TArray<int32> DownNodes;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    FString JobsMode;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    TArray<FJob> Jobs;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    int32 Seed;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    int32 NumJobs;
};

USTRUCT(BlueprintType)
struct FCooling
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    bool Enabled;
};

USTRUCT(BlueprintType)
struct FSimulationConfig
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    FString Start;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    FString End;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    FScheduler Scheduler;

    UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Simulation")
    FCooling Cooling;
};

UCLASS(meta = (BlueprintSpawnableComponent))
class EXADIGITUE5_API URAPSDataComponent : public USystemDataComponent
{
    GENERATED_BODY()

public:
    // Sets default values for this component's properties
    URAPSDataComponent();

    // Called every frame
    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
    FString TokenPath;

    // Function to move to next timestamp given a String of Start Time
    UFUNCTION(BlueprintCallable, Category = "Helper Methods")
    TArray<FString> AdjustTimeStampWindow(const FString TimeStampStart, const FString TimeStampEnd, bool forward);

    // Function to convert an integer TimeStamp into IsoStrings Start and End
    UFUNCTION(BlueprintCallable, Category = "Helper Methods")
    TArray<FString> GetStartAndEnd(const int32 TimeStamp);

    UFUNCTION(BlueprintCallable, Category = "Simulation")
    void RunSimulation(const FSimulationConfig& SimulationConfig);

    UFUNCTION(BlueprintCallable, Category = "Simulation")
    void GetSimulationList(const TArray<FString>& Fields, const int32 Limit, const int32 offset);

    UFUNCTION(BlueprintCallable, Category = "Simulation")
    void GetSimulationById(const FString& SimulationId);

    UFUNCTION(BlueprintCallable, Category = "Simulation")
    void GetCoolingCdu(const FString& SimulationId, const FString& Start, const FString& End, const TArray<FString>& Fields, const FString& Granularity, const FString& Resolution);

    UFUNCTION(BlueprintCallable, Category = "Simulation")
    void GetSchedulerJobs(const FString& SimulationId, const FString& Start, const FString& End, const FString& TimeTravel, const int32 Limit, const int32 Offset, const TArray<FString>& Fields);

    UFUNCTION(BlueprintCallable, Category = "Simulation")
    void GetSchedulerSystemStats(const FString& SimulationId, const FString& Start, const FString& End, const FString& Granularity, const FString& Resolution);

    // Function to populate the simulation queue from a JSON response
    // void PopulateSimulationQueueFromJson(const FString& JsonString);

private:
    // Called when the game starts
    virtual void BeginPlay() override;

    // Function to handle the HTTP response for GetSimulationList
    void OnGetSimulationListResponse(FHttpRequestPtr Request, FHttpResponsePtr Response, bool bWasSuccessful);

    // Function to handle the HTTP response for RunSimulation
    void OnRunSimulationResponse(FHttpRequestPtr Request, FHttpResponsePtr Response, bool bWasSuccessful);

    // Function to handle the HTTP response for GetSimulationById
    void OnGetSimulationByIdResponse(FHttpRequestPtr Request, FHttpResponsePtr Response, bool bWasSuccessful);

    // Function to handle the HTTP response for GetCoolingCdu
    void OnGetCoolingCduResponse(FHttpRequestPtr Request, FHttpResponsePtr Response, bool bWasSuccessful);

    // Function to propagate cooling CDU data from a JSON object to relevant attributes
    void PropagateCoolingCduData(TSharedPtr<FJsonObject> JsonObject);

    // Function to handle the HTTP response for GetSchedulerJobs
    void OnGetSchedulerJobsResponse(FHttpRequestPtr Request, FHttpResponsePtr Response, bool bWasSuccessful);

    // Function to handle the HTTP response for GetSchedulerSystemStats
    void OnGetSchedulerSystemStatsResponse(FHttpRequestPtr Request, FHttpResponsePtr Response, bool bWasSuccessful);

    // Add the declaration for SimulationQueue
    TArray<FSimulationResult> SimulationQueue;

    // Time bounds for a simulation
    FDateTime MinTimeBound;
    FDateTime MaxTimeBound;
};
