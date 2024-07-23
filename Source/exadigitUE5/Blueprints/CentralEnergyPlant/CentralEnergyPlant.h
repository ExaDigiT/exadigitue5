// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Templates/UniquePtr.h"

#include "../Frontier/BlueprintInterfaceLibrary.h"

#include "CentralEnergyPlant.generated.h"

UCLASS()
class EXADIGITUE5_API ACentralEnergyPlant : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ACentralEnergyPlant();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

    UFUNCTION(BlueprintCallable)
    void Propagate_Json(FACoolingStruct Cooling);
    
    //UPROPERTY(BlueprintReadWrite)
    //Unused?
    //TUniquePtr<FAClusterStruct> TelemetryData = MakeUnique<FAClusterStruct>();
    
};
