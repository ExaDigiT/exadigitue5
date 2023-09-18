// Fill out your copyright notice in the Description page of Project Settings.


#include "FourCab_3R1CDU.h"

// Sets default values
AFourCab_3R1CDU::AFourCab_3R1CDU()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AFourCab_3R1CDU::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AFourCab_3R1CDU::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AFourCab_3R1CDU::Propagate_Json(FACabinetStruct Rack0, FACabinetStruct Rack1, FACabinetStruct Rack2, FACabinetStruct CDU)
{
    TArray<AActor*> AttachedActors;
    GetAttachedActors(AttachedActors);
    for (auto* AttachedActor : AttachedActors)
    {
        ACabinet* RackCab = Cast<ACabinet>(AttachedActor);
        if(RackCab != nullptr) {
            switch (RackCab->Cabinet_ID%4){
                case 0:
                    RackCab->Propagate_Json(Rack0);
                    break;
                case 1:
                    RackCab->Propagate_Json(Rack1);
                    break;
                case 2:
                    RackCab->Propagate_Json(Rack2);
                    break;
                // case 3: CDU
                default:
                    break;
            }
            continue;
        }
        ACDU* CDUCab = Cast<ACDU>(AttachedActor);
        if(CDUCab != nullptr) {
            switch (CDUCab->Cabinet_ID%4){
                case 3:
                    CDUCab->Propagate_Json(CDU);
                    break;
                default:
                    break;
            }
            continue;
        }
    }
}
