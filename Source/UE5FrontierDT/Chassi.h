// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "BlueprintInterfaceLibrary.h"
#include "PSU.h"
#include "Blade.h"


#include "Chassi.generated.h"

UCLASS()
class UE5FRONTIERDT_API AChassi : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AChassi();

protected:
	
    // Called when the game starts or when spawned
	virtual void BeginPlay() override;
    
    
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
    
    /** Please add a function description */
    UFUNCTION(BlueprintCallable)
    void Propagate_Json(FAChassiStruct Chassi);

    UPROPERTY(BlueprintReadWrite)
    int32 Chassi_ID=0;
    
};
