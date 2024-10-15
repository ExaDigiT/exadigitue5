// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Templates/UniquePtr.h"
#include "ClusterInterfaceLibrary.h"
#include "ComponentInterfaceLibrary.h"
#include "ClusterContainer.generated.h"

UCLASS()
class EXADIGITUE5_API AClusterContainer : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AClusterContainer();

	// Function to initialize with FilePath
	UFUNCTION(BlueprintCallable, Category = "Helper Methods")
	void InitializeComponent(const FString& InFilePath, const FString& CompName);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// JSON Loading Function
	UFUNCTION(BlueprintCallable, Category = "Helper Methods")
	void LoadFromJSON(FString FilePath);

	// Add Static Mesh Component
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mesh")
	UStaticMeshComponent* MeshComponent;

	// File path reference
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "File")
	FString RefFilePath = TEXT("cluster.json");

	// Component Name
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Name")
	FString ComponentName = TEXT("cluster");

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	FString SpawnType = TEXT("multi");

	// Properties to store spatial data
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	FVector Dimensions;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	FVector Position;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	FVector Rotation;

	// A list of child component structs
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	TArray<FAClusterChildComponent> ChildComponents;

	// Bool variable to indicate if children are spawned
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	bool areChildrenSpawned = false;

private:
	// Helper function to parse the JSON and populate properties
	void ParseJSON(TSharedPtr<FJsonObject> JsonObject);
};
