// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "BlueprintInterfaceLibrary.h"

#include "PSU.generated.h"

UCLASS()
class UE5FRONTIERDT_API APSU : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	APSU();

protected:
	
    // Called when the game starts or when spawned
	virtual void BeginPlay() override;

    UFUNCTION(BlueprintImplementableEvent)
    void Update_Color_According_to_Power(double Percentage);
    
    
    
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

    UFUNCTION(BlueprintCallable, Category = "Frontier | Spawn | PSU")
    static AActor* SpawnActorInWorld(FString ActorClassPath, FString WorldPath, bool bUseEditorWorld, bool& bOutSuccess, FString& OutInfoMessage);

    /** Please add a function description */
    UFUNCTION(BlueprintCallable)
    void Propagate_Json(FARectifierStruct Rectifier);

    UFUNCTION(BlueprintImplementableEvent)
    void Update_TextRender(double Value, const FString& Unit);

    UPROPERTY(BlueprintReadWrite)
    int32 Rectifier_ID = 0;

    
};



