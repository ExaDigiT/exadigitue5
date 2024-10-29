// Fill out your copyright notice in the Description page of Project Settings.


#include "HTWS.h"

// Sets default values
AHTWS::AHTWS()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AHTWS::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AHTWS::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AHTWS::Propagate_Json(FACoolingStruct CoolingPlant)
{
    // Update Text Render Components
	Update_Temperature(CoolingPlant.htw_supply_temp, "C");
	Update_Pressure(CoolingPlant.htw_supply_pressure, "psig");
	Update_Flowrate(CoolingPlant.htw_flowrate, "gpm");
}
