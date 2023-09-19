// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "BlueprintInterfaceLibrary.h"

#include "DIMM.generated.h"

UCLASS()
class UE5FRONTIERDT_API ADIMM : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ADIMM();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
    
    UFUNCTION(BlueprintImplementableEvent)
    void Update_Color_by_Power(double Percentage);

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

    UFUNCTION(BlueprintCallable)
    void Propagate_Json(FADIMMStruct DIMM);    
    
    UPROPERTY(BlueprintReadWrite)
    int32 DIMM_ID=0;
    
};
