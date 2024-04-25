// Fill out your copyright notice in the Description page of Project Settings.


#include "CPU.h"

// Sets default values
ACPU::ACPU()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ACPU::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ACPU::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ACPU::Propagate_Json(FACPUStruct CPU)
{
    double power_max = 120.0; // Rectifier->power_max;
    double percentage = CPU.power / power_max;
    Update_Color_by_Power(percentage);
}

