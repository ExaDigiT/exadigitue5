// Fill out your copyright notice in the Description page of Project Settings.


#include "Row_IrregularFour.h"

// Sets default values
ARow_IrregularFour::ARow_IrregularFour()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ARow_IrregularFour::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ARow_IrregularFour::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ARow_IrregularFour::Propagate_Json(FARowStruct Row)
{
    TArray<AActor*> AttachedActors;
    GetAttachedActors(AttachedActors);
    for (auto* AttachedActor : AttachedActors)
    {
        AFourCab_3R1CDU* Combo1 = Cast<AFourCab_3R1CDU>(AttachedActor);
        AFourCab_1CDU2R1X* Combo2 = Cast<AFourCab_1CDU2R1X>(AttachedActor);
        AFourCab_1CDU3R* Combo3 = Cast<AFourCab_1CDU3R>(AttachedActor);
        TArray<int32> Combo1Is = { 0 };
        TArray<int32> Combo2Is = { 4 };
        TArray<int32> Combo3Is = { 8, 12 };

        if (Combo1 != nullptr && Combo1Is.Contains(Combo1->First_Cab_ID)) {
            int32 ID = Combo1->First_Cab_ID;
            Combo1->Propagate_Json(*Row.GetComputeRackCabinet(ID), *Row.GetComputeRackCabinet(ID + 1), *Row.GetComputeRackCabinet(ID + 2), *Row.GetCDUCabinet(ID + 3));
            
            FString TotalPowerString = FString::Printf(TEXT("%f"), Row.GetComputeRackCabinet(2)->power);
            GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Green, FString::Printf(TEXT("Total Power: %s"), *TotalPowerString));
            UE_LOG(LogTemp, Log, TEXT("TESTING ROW IR4 PROP JSON Total Power: %s"), *TotalPowerString);

        } else if (Combo2 != nullptr && Combo2Is.Contains(Combo2->First_Cab_ID)) {
            int32 ID = Combo2->First_Cab_ID;
            Combo2->Propagate_Json(*Row.GetCDUCabinet(ID), *Row.GetComputeRackCabinet(ID + 1), *Row.GetComputeRackCabinet(ID + 2), *Row.GetComputeRackCabinet(ID + 3));
        } else if (Combo3 != nullptr && Combo3Is.Contains(Combo3->First_Cab_ID)) {
            int32 ID = Combo3->First_Cab_ID;
            Combo3->Propagate_Json(*Row.GetCDUCabinet(ID), *Row.GetComputeRackCabinet(ID + 1), *Row.GetComputeRackCabinet(ID + 2), *Row.GetComputeRackCabinet(ID + 3));
        }
    }
}
