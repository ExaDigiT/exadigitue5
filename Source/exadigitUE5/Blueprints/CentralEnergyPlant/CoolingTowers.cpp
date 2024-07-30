// Fill out your copyright notice in the Description page of Project Settings.


#include "CoolingTowers.h"

// Sets default values
ACoolingTowers::ACoolingTowers()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ACoolingTowers::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ACoolingTowers::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ACoolingTowers::Propagate_Json(FACoolingStruct CoolingPlant)
{
    // Update Text Render Components
	Display_Staging(CoolingPlant.n_cts_staged);
}
