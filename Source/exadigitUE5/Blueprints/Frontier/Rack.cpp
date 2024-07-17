// Fill out your copyright notice in the Description page of Project Settings.


#include "Rack.h"

// Sets default values
ARack::ARack()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ARack::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ARack::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ARack::Propagate_Json(FACabinetStruct Cabinet) {
    TArray<AActor*> AttachedActors;
    GetAttachedActors(AttachedActors);
    for (auto* AttachedActor : AttachedActors) {
        ATray* Tray = Cast<ATray>(AttachedActor);
        if (Tray != nullptr) {
            FAChassiStruct* Chassi_Left = Cabinet.GetChassi(Tray->Chassi_ID_Left);
            FAChassiStruct* Chassi_Right = Cabinet.GetChassi(Tray->Chassi_ID_Right);
            Tray->Propagate_Json(*Chassi_Left, *Chassi_Right);
        }
    }

    // Update power value text
    Update_TextRender(Cabinet.rack_power, "kW");

    // Change color of rack based on power percentage
    double power_max = 118.0;
    double percentage = Cabinet.rack_power / power_max;

}
