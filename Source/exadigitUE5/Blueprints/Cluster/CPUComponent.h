#pragma once

#include "CoreMinimal.h"
#include "ClusterComponent.h"
#include "CPUComponent.generated.h"

UCLASS()
class EXADIGITUE5_API ACPUComponent : public AClusterComponent
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ACPUComponent();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
    
private:
	// Helper funciton to parse the JSON and populate properties
	void ParseJSON(TSharedPtr<FJsonObject> JsonObject);
    
};
