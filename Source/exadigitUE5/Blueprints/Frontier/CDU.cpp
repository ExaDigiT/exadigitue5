// Fill out your copyright notice in the Description page of Project Settings.


#include "CDU.h"

#include "Engine/Blueprint.h"
#include "Engine/World.h"
#include "Editor/EditorEngine.h"

// Sets default values
ACDU::ACDU()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ACDU::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ACDU::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}


void ACDU::Propagate_Json(FACabinetStruct CDU)
{
    UE_LOG(LogTemp, Warning, TEXT("TESTING CDU PROP JSON"));
    double power_max = 12000.0;
    double percentage = CDU.power / power_max;
    Update_Color_by_Power(percentage);
	Update_TextRender(CDU.power, "W");

    // Check that powers and losses have propagated down as expected
    GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Green, FString::Printf(TEXT("Rack Power: %f"), CDU.rack_return_temp));
    UE_LOG(LogTemp, Log, TEXT("Rack Return Temp: %f"), CDU.rack_return_temp);

    GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Green, FString::Printf(TEXT("Rack Loss: %f"), CDU.rack_supply_temp));
    UE_LOG(LogTemp, Log, TEXT("Rack Supply Temp: %f"), CDU.rack_supply_temp);
}
