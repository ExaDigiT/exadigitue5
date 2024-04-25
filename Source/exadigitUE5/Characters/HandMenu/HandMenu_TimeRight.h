// see COPYRIGHT file.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Misc/DateTime.h"
#include "HandMenu_TimeRight.generated.h"

UCLASS()
class EXADIGITUE5_API AHandMenu_TimeRight : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AHandMenu_TimeRight();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

private:
	UFUNCTION(BlueprintCallable, Category = "MM | HandMenu_TimeRight ")
	FString gethour(int64 Timestamp);
	UFUNCTION(BlueprintCallable, Category = "MM | HandMenu_TimeRight ")
	FString getminute(int64 Timestamp);
	UFUNCTION(BlueprintCallable, Category = "MM | HandMenu_TimeRight ")
	FString getsecond(int64 Timestamp);
};
