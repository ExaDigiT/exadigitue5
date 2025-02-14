#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Serialization/JsonSerializer.h"
#include "../Cluster/ComponentInterfaceLibrary.h"
#include "../Frontier/SystemDataComponent.h"
#include "HttpModule.h"
#include "Interfaces/IHttpRequest.h"
#include "Interfaces/IHttpResponse.h"
#include "JsonObjectConverter.h"
#include "DataInterfaceLibrary.h"
#include "../Cluster/MultiContainer.h"
#include "GeneralDataComponent.generated.h"

UCLASS(meta = (BlueprintSpawnableComponent))
class EXADIGITUE5_API UGeneralDataComponent : public USystemDataComponent
{
    GENERATED_BODY()

public:
    UPROPERTY(BlueprintReadWrite, Category = "Simulation")
    FSimulationStruct CurrentSim = FSimulationStruct();

    // Sets default values for this component's properties
    UGeneralDataComponent();

    // Called every frame
    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
    FString TokenPath;

    // List of simulations
    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Simulation")
    TArray<FSimulationStruct> SimList;

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
    // Time bounds for a simulation
    FDateTime MinTime = FDateTime::MinValue();

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
    FDateTime MaxTime = FDateTime::MaxValue();

    // Function to convert DateTime object to an isostring
    UFUNCTION(BlueprintCallable, Category = "Helper Methods")
    static FString DateTimeToISO8601String(const FDateTime& DateTime);

    // Function to convert DateTime to Unix time integer
    UFUNCTION(BlueprintCallable, Category = "Helper Methods")
    static int64 DateTimeToUnixTimestamp(const FDateTime& DateTime);

    //UFUNCTION(BlueprintCallable, Category = "Simulation")
    //void RunSim(const FSimulationConfig& SimulationConfig);

    UFUNCTION(BlueprintCallable, Category = "Simulation")
    void GetSimList(const TArray<FString>& Fields, const int32 Limit, const int32 Offset);

    //UFUNCTION(BlueprintCallable, Category = "Simulation")
    //void GetSimById(const FString& SimulationId);

    //UFUNCTION(BlueprintCallable, Category = "Simulation")
    //void GetCEPData(ACentralEnergyPlant* CoolingPlant, const FString& SimulationId, const FString& Start, const FString& End, const TArray<FString>& Fields, const FString& Granularity, const FString& Resolution);

    UFUNCTION(BlueprintCallable, Category = "Simulation")
    void GetCduData(AMultiContainer* Cluster, const FString& SimulationId, const FString& Start, const FString& End, const TArray<FString>& Fields, const FString& Granularity, const FString& Resolution);

    //UFUNCTION(BlueprintCallable, Category = "Simulation")
    //void GetSchedJobs(const FString& SimulationId, const FString& Start, const FString& End, const FString& TimeTravel, const int32 Limit, const int32 Offset, const TArray<FString>& Fields);

    //UFUNCTION(BlueprintCallable, Category = "Simulation")
    //void GetSchedSystemStats(const FString& SimulationId, const FString& Start, const FString& End, const FString& Granularity, const FString& Resolution);

    UFUNCTION(BlueprintCallable, Category = "Simulation")
    void SelectSim(FSimulationStruct selectedSim);

    //Function added for reading JSON file
    UFUNCTION(BlueprintCallable, Category = "Attributes")
    FString ReadFileData(AMultiContainer* Cluster, FString FilePath, bool& bOutSuccess, FString& OutInfoMessage);
    //Function added for reading CSV file
    FString ReadCSVFileData(AMultiContainer* Cluster, FString FilePath, bool& bOutSuccess, FString& OutInfoMessage);


private:
    // Called when the game starts
    virtual void BeginPlay() override;

    // Function to handle the HTTP response for RunSimulation
    //void OnRunSimulationResponse(FHttpRequestPtr Request, FHttpResponsePtr Response, bool bWasSuccessful);

    // Function to handle the HTTP response for GetSimulationById
    //void OnGetSimulationByIdResponse(FHttpRequestPtr Request, FHttpResponsePtr Response, bool bWasSuccessful);

    // Function to handle the HTTP response for GetSchedulerJobs
    //void OnGetSchedulerJobsResponse(FHttpRequestPtr Request, FHttpResponsePtr Response, bool bWasSuccessful);

    // Function to handle the HTTP response for GetSchedulerSystemStats
    //void OnGetSchedulerSystemStatsResponse(FHttpRequestPtr Request, FHttpResponsePtr Response, bool bWasSuccessful);

    //void PropagateCEPData(ACentralEnergyPlant* CoolingPlant, TSharedPtr<FJsonObject> Data);

    void PropagateCDUData(AMultiContainer* Cluster, TSharedPtr<FJsonObject> Data);

    //Function added for propagating JSON file data
    void PropagateFileData(AMultiContainer* Cluster, TSharedPtr<FJsonObject> Data);
    void PropagateFileDataTestCase1(AMultiContainer* Cluster, TSharedPtr<FJsonObject> Data);
    void PropagateFileDataTestCase2(AMultiContainer* Cluster, TSharedPtr<FJsonObject> Data);
};
