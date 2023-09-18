// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "BlueprintInterfaceLibrary.h"
#include "FourCab_3R1CDU.h"
#include "FourCab_1CDU3R.h"
#include "FourCab_1CDU2R1X.h"

#include "Row_IrregularFour.generated.h"

UCLASS()
class UE5FRONTIERDT_API ARow_IrregularFour : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ARow_IrregularFour();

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
