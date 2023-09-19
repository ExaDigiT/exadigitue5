// Fill out your copyright notice in the Description page of Project Settings.


#include "DIMM.h"

// Sets default values
ADIMM::ADIMM()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ADIMM::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ADIMM::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ADIMM::Propagate_Json(FADIMMStruct DIMM)
{
    double power_max = 20.0;// Rectifier->power_max;
    double percentage = DIMM.power / power_max;
    Update_Color_by_Power(percentage);
}
