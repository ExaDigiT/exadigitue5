// Fill out your copyright notice in the Description page of Project Settings.


#include "CTWS.h"

// Sets default values
ACTWS::ACTWS()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ACTWS::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ACTWS::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ACTWS::Propagate_Json(FACoolingStruct CoolingPlant)
{
    // Update Text Render Components
	Update_Temperature(CoolingPlant.ctw_supply_temp, "C");
	Update_Pressure(CoolingPlant.ctw_supply_pressure, "psig");
	Update_Flowrate(CoolingPlant.ctw_flowrate, "gpm");
}
