// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/KismetStringLibrary.h"
#include "Components/ActorComponent.h"
#include "Serialization/JsonSerializer.h"
#include "BlueprintInterfaceLibrary.h"
#include "SystemDataComponent.h"
#include "HttpModule.h"
#include "Interfaces/IHttpRequest.h"
#include "Interfaces/IHttpResponse.h"
#include "FrontierTelemetryDataComponent.generated.h"



UCLASS(meta = (BlueprintSpawnableComponent))
class EXADIGITUE5_API UFrontierTelemetryDataComponent : public USystemDataComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UFrontierTelemetryDataComponent();

	// Path relative to Project Dir for the sample data
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	FString TokenPath = "";

protected:
	// Number of seconds to query at once
	int64 QuerySize = 5 * 60;
	// Number of seconds between time steps
	int64 QueryGranularity = 15;
	
	// A queue of timestamps we need telemetry data in the order they were submitted
	TArray<int64> TimestampQueue;
	// Timestamp of the data the current running queries are for
	int64 CurrentRequestTimestamp = 0;
	// List of currently running queries
	TArray<TSharedPtr<IHttpRequest>> pRequests;

	// Maps timestamp to data
	TMap<int64, FAClusterStruct> QueryCache = {{0, FAClusterStruct()}};

	void PropagateAvailable(AFrontier* Cluster);

	void CacheRequests(int64 QueryTimestamp, TSharedPtr<FJsonObject> Data, bool& bOutSuccess, FString& OutInfoMessage);

    // Used for to process JobData
	void PopulateClusterStructfromXnameArray(FAClusterStruct* ClusterStruct,const TArray<TSharedPtr<FJsonValue>>* XnameArray, const int allocId);
	void PropagateClusterStruct(AFrontier* Cluster, FAClusterStruct* ClusterStruct);
	void RowCabChasBladNodeFromXname(TTuple<int,int,int,int,int> *indexset, const FString xname);

	// Called when the game starts
	virtual void BeginPlay() override;
public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	// UFUNCTION(BlueprintCallable, Category = "MM | Get Data")
	virtual void GetData(AFrontier* Cluster, int64 Timestamp);
	
	UFUNCTION(BlueprintCallable, Category = "MM | Get Job Data")
	virtual void GetJobData(AFrontier* Cluster, int64 Timestamp);

};
