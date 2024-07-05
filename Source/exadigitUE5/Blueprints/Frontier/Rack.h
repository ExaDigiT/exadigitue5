// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "BlueprintInterfaceLibrary.h"
#include "Tray.h"



#include "Rack.generated.h"


UCLASS()
class EXADIGITUE5_API ARack : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ARack();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	// Update text displayed on Rack component
	UFUNCTION(BlueprintImplementableEvent)
	void Update_TextRender(double Value, const FString& Unit);

	// Update rack color based on power percentage
	UFUNCTION(BlueprintImplementableEvent)
	void Update_Color_by_Power(double Percentage);

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
    
    UFUNCTION(BlueprintCallable)
    void Propagate_Json(FACabinetStruct Cabinet);
};
