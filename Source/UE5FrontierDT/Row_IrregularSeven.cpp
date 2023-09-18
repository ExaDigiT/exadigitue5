// Fill out your copyright notice in the Description page of Project Settings.


#include "Row_IrregularSeven.h"

// Sets default values
ARow_IrregularSeven::ARow_IrregularSeven()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ARow_IrregularSeven::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ARow_IrregularSeven::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ARow_IrregularSeven::Propagate_Json(FARowStruct Row)
{
    TArray<AActor*> AttachedActors;
    GetAttachedActors(AttachedActors);
    for (auto* AttachedActor : AttachedActors)
    {
        AFourCab_1X2R1CDU* Combo1 = Cast<AFourCab_1X2R1CDU>(AttachedActor);
        if(Combo1 != nullptr) {
            switch (Combo1->First_Cab_ID){
                case 0:
                    Combo1->Propagate_Json(
                                           Row.cabinets.cabinet_0,
                                           Row.cabinets.cabinet_1,
                                           Row.cabinets.cabinet_2,
                                           Row.cabinets.cabinet_3
                                           );
                    break;
                default:
                    break;
            }
            continue;
        }
        AFourCab_1CDU1R2X* Combo2 = Cast<AFourCab_1CDU1R2X>(AttachedActor);
        if(Combo2 != nullptr) {
            switch (Combo2->First_Cab_ID){
                case 4:
                    Combo2->Propagate_Json(
                                           Row.cabinets.cabinet_4,
                                           Row.cabinets.cabinet_5,
                                           Row.cabinets.cabinet_6,
                                           Row.cabinets.cabinet_7
                                           );
                    break;
                default:
                    break;
            }
            continue;
        }
        // Combio3 is 4X_Spacer -> Nothing to do. Cabinets 8 to 11 do not get forwarded.
        AFourCab_1CDU3R* Combo3 = Cast<AFourCab_1CDU3R>(AttachedActor);
        if(Combo3 != nullptr) {
            switch (Combo3->First_Cab_ID){
                case 12:
                    Combo3->Propagate_Json(
                                           Row.cabinets.cabinet_12,
                                           Row.cabinets.cabinet_13,
                                           Row.cabinets.cabinet_14,
                                           Row.cabinets.cabinet_15
                                           );
                    break;
                default:
                    break;
            }
            continue;
        }
    }
}
