// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "BlueprintInterfaceLibrary.h"
#include "Cabinet.h"

#include "CDU.generated.h"

UCLASS()
class UE5FRONTIERDT_API ACDU : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ACDU();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
    
    UFUNCTION(BlueprintImplementableEvent)
    void Update_Color_by_Power(double Percentage);

	UFUNCTION(BlueprintImplementableEvent)
	void Update_TextRender(double Value, const FString & Unit);


public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

    UFUNCTION(BlueprintCallable)
    void Propagate_Json(FACabinetStruct CDU);

    UPROPERTY(BlueprintReadWrite)
    int32 Cabinet_ID=0;
    
};
