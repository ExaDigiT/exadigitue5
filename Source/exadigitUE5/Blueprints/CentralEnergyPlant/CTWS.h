// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "../Frontier/BlueprintInterfaceLibrary.h"

#include "CTWS.generated.h"

UCLASS()
class EXADIGITUE5_API ACTWS : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ACTWS();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	// Update temp displayed on htwr component
	UFUNCTION(BlueprintImplementableEvent)
	void Update_Temperature(double Value, const FString& Unit);

	// Update temp displayed on htwr component
	UFUNCTION(BlueprintImplementableEvent)
	void Update_Pressure(double Value, const FString& Unit);

	// Update temp displayed on htwr component
	UFUNCTION(BlueprintImplementableEvent)
	void Update_Flowrate(double Value, const FString& Unit);

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

    UFUNCTION(BlueprintCallable)
    void Propagate_Json(FACoolingStruct CoolingPlant);
};
