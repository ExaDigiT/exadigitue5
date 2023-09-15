// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "BlueprintInterfaceLibrary.h"
#include "Chassi.h"

#include "Tray.generated.h"

UCLASS()
class UE5FRONTIERDT_API ATray : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ATray();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

    /** Please add a function description */
    UFUNCTION(BlueprintCallable)
    void Propagate_Json(FAChassiStruct Chassi_Left, FAChassiStruct Chassi_Right);

    UPROPERTY(BlueprintReadWrite)
    int32 Chassi_ID_Left = 0;
    UPROPERTY(BlueprintReadWrite)
    int32 Chassi_ID_Right = 0;
    
};
