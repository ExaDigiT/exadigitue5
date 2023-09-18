// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "BlueprintInterfaceLibrary.h"
#include "FourCab_1CDU1R2X.h"
#include "FourCab_1CDU3R.h"
#include "FourCab_1X2R1CDU.h"

#include "Row_IrregularSeven.generated.h"

UCLASS()
class UE5FRONTIERDT_API ARow_IrregularSeven : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ARow_IrregularSeven();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

    UFUNCTION(BlueprintCallable)
    void Propagate_Json(FARowStruct Row);
    
    UPROPERTY(BlueprintReadWrite)
    int32 Row_ID = 0;
    
};
