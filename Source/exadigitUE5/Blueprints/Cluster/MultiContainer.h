#pragma once

#include "CoreMinimal.h"
#include "InputActionValue.h"
#include "GameFramework/Actor.h"
#include "Misc/OutputDeviceNull.h"
#include "Templates/UniquePtr.h"
#include "ComponentInterfaceLibrary.h"
#include "MultiContainer.generated.h"

class UInputMappingContext;

UCLASS()
class EXADIGITUE5_API AMultiContainer : public AActor //APawn, ACharacter
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AMultiContainer();

	// Function to initialize with FilePath
	UFUNCTION(BlueprintCallable, Category = "Helper Methods")
	void InitializeComponent(const FString& InFilePath, const FString& CompName);

	UPROPERTY(EditAnywhere, Category = "BlueprintClass")
	AActor *blueprintActor;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input)
	UInputMappingContext* ClusterMappingContext;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input)
	class UInputAction* CreateAction;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input)
	class UInputAction* DestroyAction;


public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// JSON Loading Function
	UFUNCTION(BlueprintCallable, Category = "Helper Methods")
	void LoadFromJSON(FString FilePath);

	// Custom event implemented in blueprints to update data display widget
	UFUNCTION(BlueprintImplementableEvent, Category = "Data Display")
	void OnUpdateDataDisplay(const FText& TextData);

	// Add Static Mesh Component
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Mesh")
	UStaticMeshComponent* ClusterMesh;

	// File path reference
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "File")
	FString RefFilePath;

	// Component Name
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Name")
	FString ComponentName;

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
	bool areChildrenSpawned;

	// Bool variable to indicate if it's a physical component
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	bool isPhysical;

	// Modify dimensions of the physical mesh
	UFUNCTION(BlueprintCallable, Category = "Helper Methods")
	void ModifyMesh();

	// Helper function to color the graphical object
	void ColorDataDisplay(int jobId);

	// Called to bind functionality to input
	void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent);

	//Blueprint functions for keyboard activations
	void CreateClstr(const FInputActionValue& Value);
	void DestroyClstr(const FInputActionValue& Value);

	//functions for blueprint keyboard activations
	UFUNCTION(BlueprintNativeEvent)
	void CreateClstr1();
	UFUNCTION(BlueprintNativeEvent)
	void DestroyClstr1();

	void CreateClstr1_Implementation();
	void DestroyClstr1_Implementation();

	void CreateClstr2(AMultiContainer* Cluster);
	void DestroyClstr2(AMultiContainer* Cluster);

private:
	// Helper function to parse the JSON and populate properties
	void ParseJSON(TSharedPtr<FJsonObject> JsonObject);

};
