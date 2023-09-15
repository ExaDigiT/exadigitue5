// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "BlueprintInterfaceLibrary.h"
#include "Rack.h"

#include "Cabinet.generated.h"

UCLASS()
class UE5FRONTIERDT_API ACabinet : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ACabinet();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
    
    /** Please add a function description */
    UFUNCTION(BlueprintCallable)
    void Propagate_Json(FACabinetStruct Cabinet);

    UPROPERTY(BlueprintReadWrite)
    int32 Cabinet_ID=0;
    
};
