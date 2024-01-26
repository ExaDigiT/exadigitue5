// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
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
    FString DataPath;

	// Path relative to Project Dir for the sample data
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	FString TokenPath;
protected:
	TSharedPtr<IHttpRequest, ESPMode::ThreadSafe> pRequest;

	// Called when the game starts
	virtual void BeginPlay() override;

	TMap<FString, TSharedPtr<FJsonObject>> cachedFiles;
	virtual TSharedPtr<FJsonObject> ReadFile(FString FilePath, bool& bOutSuccess, FString& OutInfoMessage);

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	// UFUNCTION(BlueprintCallable, Category = "MM | Get Data")
	virtual void GetData(AFrontier* Cluster, int64 Timestamp);
};
