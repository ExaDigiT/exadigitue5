// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "BlueprintInterfaceLibrary.h"
#include "CPU.h"
#include "GPU.h"
#include "DIMM.h"

#include "ComputeNode.generated.h"

UCLASS()
class EXADIGITUE5_API AComputeNode : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AComputeNode();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

    UFUNCTION(BlueprintCallable)
    void Propagate_Json(FANodeStruct Node);
    
	UFUNCTION(BlueprintImplementableEvent)
	void Update_Color_by_Job_ID();

	UPROPERTY(BlueprintReadWrite)
	int32 Job_ID = 0;

    UPROPERTY(BlueprintReadWrite)
    int32 Node_ID=0;
    
};
