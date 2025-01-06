// see COPYRIGHT file.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "UsdActor.generated.h"

UCLASS()
class EXADIGITUE5_API AUsdActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AUsdActor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
