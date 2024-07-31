// Fill out your copyright notice in the Description page of Project Settings.


#include "HeatExchangers.h"

// Sets default values
AHeatExchangers::AHeatExchangers()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AHeatExchangers::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AHeatExchangers::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AHeatExchangers::Propagate_Json(FACoolingStruct CoolingPlant)
{
    // Update Text Render Components
	Display_Staging(CoolingPlant.n_ehxs_staged);
}
