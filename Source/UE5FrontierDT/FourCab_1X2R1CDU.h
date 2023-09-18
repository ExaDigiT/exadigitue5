// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "BlueprintInterfaceLibrary.h"
#include "Cabinet.h"
#include "CDU.h"

#include "FourCab_1X2R1CDU.generated.h"

UCLASS()
class UE5FRONTIERDT_API AFourCab_1X2R1CDU : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AFourCab_1X2R1CDU();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

    UFUNCTION(BlueprintCallable)
    void Propagate_Json(FACabinetStruct Empty, FACabinetStruct Rack0, FACabinetStruct Rack1, FACabinetStruct CDU);
    
    UPROPERTY(BlueprintReadWrite)
    int32 First_Cab_ID=0;
    
};
