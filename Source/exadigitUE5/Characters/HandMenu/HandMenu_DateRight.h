// see COPYRIGHT file.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Misc/DateTime.h"

#include "HandMenu_DateRight.generated.h"

UCLASS()
class EXADIGITUE5_API AHandMenu_DateRight : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AHandMenu_DateRight();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;


private:
	UFUNCTION(BlueprintCallable, Category = "MM | HandMenu_DateRight ")
	FString getdate(int64 Timestamp);
	UFUNCTION(BlueprintCallable, Category = "MM | HandMenu_DateRight ")
	FString getyear(int64 Timestamp);
	UFUNCTION(BlueprintCallable, Category = "MM | HandMenu_DateRight ")
	FString getmonth(int64 Timestamp);
	UFUNCTION(BlueprintCallable, Category = "MM | HandMenu_DateRight ")
	FString getday(int64 Timestamp);
};
