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
        if(Chassi != nullptr) {
            switch (Chassi->Chassi_ID){
                case 0:
                case 2:
                case 4:
                case 6:
                    Chassi->Propagate_Json(Chassi_Left);
                    break;
                case 1:
                case 3:
                case 5:
                case 7:
                    Chassi->Propagate_Json(Chassi_Right);
                    break;
                default:
                    break;
            }
            //We matched Rectifier != nullptr, therefore, the rectifier was selected and propagated,
            continue;  // Continue the for loop with next attached actor!
        }
        /*
        ACoolingManifold* CoolingManifold = Cast<ACoolingManifold>(AttachedActor);
        if(CoolingManifold != nullptr) {
            continue;
        }
        APDU* PDU = Cast<APDU>(AttachedActor);
        if(PDU != nullptr) {
            continue;
        }
        */
        
        // Continue here with additional casts
    }
}
