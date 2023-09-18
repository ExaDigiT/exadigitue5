// Fill out your copyright notice in the Description page of Project Settings.


#include "FourCab_1CDU1R2X.h"

// Sets default values
AFourCab_1CDU1R2X::AFourCab_1CDU1R2X()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AFourCab_1CDU1R2X::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AFourCab_1CDU1R2X::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AFourCab_1CDU1R2X::Propagate_Json(FACabinetStruct CDU, FACabinetStruct Rack0, FACabinetStruct Empty, FACabinetStruct Empty2)
{
    TArray<AActor*> AttachedActors;
    GetAttachedActors(AttachedActors);
    for (auto* AttachedActor : AttachedActors)
    {
        ACabinet* RackCab = Cast<ACabinet>(AttachedActor);
        if(RackCab != nullptr) {
            switch (RackCab->Cabinet_ID%4){
                case 1:
                    RackCab->Propagate_Json(Rack0);
                    break;
                //case 2,3: empty
                default:
                    break;
            }
            continue;
        }
        ACDU* CDUCab = Cast<ACDU>(AttachedActor);
        if(CDUCab != nullptr) {
            switch (CDUCab->Cabinet_ID%4){
                case 0:
                    CDUCab->Propagate_Json(CDU);
                    break;
                default:
                    break;
            }
            continue;
        }
    }
}
