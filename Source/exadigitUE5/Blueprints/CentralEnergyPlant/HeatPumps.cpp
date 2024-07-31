// Fill out your copyright notice in the Description page of Project Settings.


#include "HeatPumps.h"

// Sets default values
AHeatPumps::AHeatPumps()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AHeatPumps::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AHeatPumps::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AHeatPumps::Propagate_Json(FACoolingStruct CoolingPlant)
{
    // Update Text Render Components
	Display_Staging(CoolingPlant.n_htwps_staged);
}
