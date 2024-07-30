// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "../Frontier/BlueprintInterfaceLibrary.h"

#include "HeatExchangers.generated.h"

UCLASS()
class EXADIGITUE5_API AHeatExchangers : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AHeatExchangers();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	// Update temp displayed on htwr component
	UFUNCTION(BlueprintImplementableEvent)
	void Display_Staging(int32 Value);

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

    UFUNCTION(BlueprintCallable)
    void Propagate_Json(FACoolingStruct CoolingPlant);
};
