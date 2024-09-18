// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "ComponentInterfaceLibrary.h"
#include "ClusterComponent.h"
#include "ClusterInterfaceLibrary.generated.h"

class FJsonObject;


USTRUCT(BlueprintType, Category = "Compute Cabinet")
struct FAComputeCabinet
{
	GENERATED_BODY()
public:
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Compute Cabinet")
	FString Name;	
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Compute Cabinet")
	AClusterComponent* Reference;	
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Compute Cabinet")
	FVector Position;	
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Compute Cabinet Component")
	FRotator Rotation;
};
