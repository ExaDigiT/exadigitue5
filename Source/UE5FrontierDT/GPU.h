// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "BlueprintInterfaceLibrary.h"

#include "GPU.generated.h"

UCLASS()
class UE5FRONTIERDT_API AGPU : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AGPU();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
    
    UFUNCTION(BlueprintImplementableEvent)
    void Update_Color_by_Power(double Percentage);

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

    UFUNCTION(BlueprintCallable)
    void Propagate_Json(FAGPUStruct GPU);
    
    UFUNCTION(BlueprintImplementableEvent)
    void Update_TextRender(double Value, const FString& Unit);

    UPROPERTY(BlueprintReadWrite)
    int32 GPU_ID=0;
    
};
