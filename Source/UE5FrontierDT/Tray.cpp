// Fill out your copyright notice in the Description page of Project Settings.


#include "Tray.h"

// Sets default values
ATray::ATray()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ATray::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ATray::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ATray::Propagate_Json(FAChassiStruct Chassi_Left, FAChassiStruct Chassi_Right){

    TArray<AActor*> AttachedActors;
    GetAttachedActors(AttachedActors);
    for (auto* AttachedActor : AttachedActors)
    {
        AChassi* Chassi = Cast<AChassi>(AttachedActor);
        // ACoolingManifold* CoolingManifold = Cast<ACoolingManifold>(AttachedActor);
        // APDU* PDU = Cast<APDU>(AttachedActor);

        if (Chassi != nullptr) {
            if (Chassi->Chassi_ID % 2 == 0) {
                Chassi->Propagate_Json(Chassi_Left);
            } else {
                Chassi->Propagate_Json(Chassi_Right);
            }
        }
        /*
        else if (CoolingManifold != nullptr) {
            ...
        } else if (PDU != nullptr) {
            ...
        }
        */
    }
}
