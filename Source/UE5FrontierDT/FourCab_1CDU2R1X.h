// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "BlueprintInterfaceLibrary.h"
#include "Cabinet.h"
#include "CDU.h"

#include "FourCab_1CDU2R1X.generated.h"

UCLASS()
class UE5FRONTIERDT_API AFourCab_1CDU2R1X : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AFourCab_1CDU2R1X();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

    UFUNCTION(BlueprintCallable)
    void Propagate_Json(FACabinetStruct CDU, FACabinetStruct Rack0, FACabinetStruct Rack1, FACabinetStruct Empty);
    
    UPROPERTY(BlueprintReadWrite)
    int32 First_Cab_ID=0;
    
};
