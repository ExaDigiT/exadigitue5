#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "BlueprintInterfaceLibrary.h"
#include "CDU.h"

#include "CDU_Internal.generated.h"

UCLASS()
class EXADIGITUE5_API ACDU_Internal : public AActor
{
    GENERATED_BODY()

public:
    // Sets default values for this actor's properties
    ACDU_Internal();

protected:
    // Called when the game starts or when spawned
    virtual void BeginPlay() override;

    UFUNCTION(BlueprintImplementableEvent)
    void Update_Color_by_Power(double Percentage);

    UFUNCTION(BlueprintImplementableEvent)
    void Update_Rack_Return_Temp(double Value, const FString& Unit);

    UFUNCTION(BlueprintImplementableEvent)
    void Update_Rack_Supply_Temp(double Value, const FString& Unit);

    UFUNCTION(BlueprintImplementableEvent)
    void Update_Rack_Supply_Press(double Value, const FString& Unit);

    UFUNCTION(BlueprintImplementableEvent)
    void Update_Rack_Return_Press(double Value, const FString& Unit);

    UFUNCTION(BlueprintImplementableEvent)
    void Update_Rack_Flowrate(double Value, const FString& Unit);

public:
    // Called every frame
    virtual void Tick(float DeltaTime) override;

    UFUNCTION(BlueprintCallable)
    void Propagate_Json(FACabinetStruct CDU);

    UPROPERTY(BlueprintReadWrite)
    int32 Cabinet_ID = 0;

};
