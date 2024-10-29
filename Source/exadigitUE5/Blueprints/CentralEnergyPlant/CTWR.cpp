// Fill out your copyright notice in the Description page of Project Settings.


#include "CTWR.h"

// Sets default values
ACTWR::ACTWR()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ACTWR::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ACTWR::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ACTWR::Propagate_Json(FACoolingStruct CoolingPlant)
{
    // Update Text Render Components
	Update_Temperature(CoolingPlant.ctw_return_temp, "C");
	Update_Pressure(CoolingPlant.ctw_return_pressure, "psig");
	Update_Flowrate(CoolingPlant.ctw_flowrate, "gpm");
}
