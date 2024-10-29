// Fill out your copyright notice in the Description page of Project Settings.


#include "HTWR.h"

// Sets default values
AHTWR::AHTWR()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AHTWR::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AHTWR::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AHTWR::Propagate_Json(FACoolingStruct CoolingPlant)
{
    // Update Text Render Components
	Update_Temperature(CoolingPlant.htw_return_temp, "C");
	Update_Pressure(CoolingPlant.htw_return_pressure, "psig");
	Update_Flowrate(CoolingPlant.htw_flowrate, "gpm");
}
