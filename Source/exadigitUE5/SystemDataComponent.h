// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "BlueprintInterfaceLibrary.h"
#include "SystemDataComponent.generated.h"


UCLASS(Abstract, meta=(BlueprintSpawnableComponent))
class EXADIGITUE5_API USystemDataComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	USystemDataComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;
public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION(BlueprintCallable, Category = "MM | Get Data")
	virtual void GetData(int64 Timestamp, FAClusterStruct& Data, bool& bOutSuccess, FString& OutInfoMessage);
};
