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
	FString Name = "name";

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Cluster Child Component")
	FString Reference = "reference";

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Cluster Child Component")
	FString Type = "power";

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Cluster Child Component")
	FVector Position = FVector(0, 0, 0);

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Cluster Child Component")
	FRotator Rotation = FRotator(0, 0, 0);
};
