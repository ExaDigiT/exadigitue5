// Fill out your copyright notice in the Description page of Project Settings.


#include "GPU.h"

// Sets default values
AGPU::AGPU()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AGPU::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AGPU::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AGPU::Propagate_Json(FAGPUStruct GPU)
{
    double power_max = 480.0;
    double percentage = GPU.power / power_max;
    Update_Color_by_Power(percentage);
	Update_TextRender(GPU.power, "W");
}
