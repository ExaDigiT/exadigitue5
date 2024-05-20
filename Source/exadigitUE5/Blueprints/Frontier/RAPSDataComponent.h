#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Serialization/JsonSerializer.h"
#include "BlueprintInterfaceLibrary.h"
#include "SystemDataComponent.h"
#include "HttpModule.h"
#include "Interfaces/IHttpRequest.h"
#include "Interfaces/IHttpResponse.h"
#include "RAPSDataComponent.generated.h"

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

UCLASS(meta = (BlueprintSpawnableComponent))
class EXADIGITUE5_API URAPSDataComponent : public USystemDataComponent
{
    GENERATED_BODY()

public:
    // Sets default values for this component's properties
    URAPSDataComponent();

    // Path relative to Project Dir for the sample data
    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
    FString TokenPath;

protected:
    // Number of seconds to query at once
    int64 QuerySize = 5 * 60;
    // Number of seconds between time steps
    int64 QueryGranularity = 15;

    // A queue of timestamps we need telemetry data in the order they were submitted
    TArray<int64> TimestampQueue;

    // A queue of simulations
    TArray<FSimulationResult> SimulationQueue;

    // Timestamp of the data the current running queries are for
    int64 CurrentRequestTimestamp = 0;
    // List of currently running queries
    TArray<TSharedPtr<IHttpRequest>> pRequests;

    // Maps timestamp to data
    TMap<int64, FAClusterStruct> QueryCache;

    // Called when the game starts
    virtual void BeginPlay() override;

public:
    // Called every frame
    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

    // UFUNCTION(BlueprintCallable, Category = "MM | Get Simulation List")
    virtual void GetSimulationList();

    // UFUNCTION(BlueprintCallable, Category = "MM | Get Simulation By ID")
    virtual void GetSimulationById();

    // UFUNCTION(BlueprintCallable, Category = "MM | Get Simulation Output")
    virtual void GetSimulationOutput();

    // UFUNCTION(BlueprintCallable, Category = "MM | Get Data")
    //virtual void GetData(AFrontier* Cluster, int64 Timestamp);
    // UFUNCTION(BlueprintCallable, Category = "MM | Get Job Data")
    //virtual void GetJobData(AFrontier* Cluster, int64 Timestamp);

    // Function to populate the simulation queue from a JSON response
    void PopulateSimulationQueueFromJson(const FString& JsonString);

private:
    // Function to handle the HTTP response for GetSimulationList
    void OnGetSimulationListResponse(FHttpRequestPtr Request, FHttpResponsePtr Response, bool bWasSuccessful);

    // Function to handle specific response codes
    void HandleResponseCode(int32 ResponseCode, const FString& ResponseContent);
};
