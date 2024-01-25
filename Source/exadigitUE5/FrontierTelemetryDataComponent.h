// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Serialization/JsonSerializer.h"
#include "BlueprintInterfaceLibrary.h"
#include "SystemDataComponent.h"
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

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	TMap<FString, TSharedPtr<FJsonObject>> cachedFiles;
	virtual TSharedPtr<FJsonObject> ReadFile(FString FilePath, bool& bOutSuccess, FString& OutInfoMessage);

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	// UFUNCTION(BlueprintCallable, Category = "MM | Get Data")
	virtual void GetData(int64 Timestamp, FAClusterStruct& Data, bool& bOutSuccess, FString& OutInfoMessage);
};

