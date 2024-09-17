// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "ComponentInterfaceLibrary.generated.h"

class FJsonObject;

USTRUCT(BlueprintType,Category = "Cluster Child Component")
struct FAClusterChildComponent
{
    GENERATED_BODY()
public:
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Cluster Child Component")
	FString Name;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Cluster Child Component")
	FString Reference;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Cluster Child Component")
	FVector Position;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Cluster Child Component")
	FRotator Rotation;
};
