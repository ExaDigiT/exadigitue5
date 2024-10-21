// Fill out your copyright notice in the Description page of Project Settings.


#include "RowRegular.h"

// Sets default values
ARowRegular::ARowRegular()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ARowRegular::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ARowRegular::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ARowRegular::Propagate_Json(FARowStruct Row)
{
    TArray<AActor*> AttachedActors;
    GetAttachedActors(AttachedActors);
    TArray<int32> Combo1Is = { 0, 5 }; 
    TArray<int32> Combo2Is = { 0, 5 }; 

    for (auto* AttachedActor : AttachedActors)
    {
        AFourCab_3R1CDU* Combo1 = Cast<AFourCab_3R1CDU>(AttachedActor);
        AFourCab_1CDU3R* Combo2 = Cast<AFourCab_1CDU3R>(AttachedActor);

        if (Combo1 != nullptr && Combo1Is.Contains(Combo1->First_Cab_ID)) {
            int32 ID = Combo1->First_Cab_ID;
            FString InfoMessage = FString::Printf(TEXT("Combo 1 first cab Id: %d"), ID);
            GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, InfoMessage);
            //Combo1->Propagate_Json(*Ro    w.GetComputeRackCabinet(ID), *Row.GetComputeRackCabinet(ID + 1), *Row.GetComputeRackCabinet(ID + 2), *Row.GetCDUCabinet(ID + 3));
        } else if (Combo2 != nullptr && Combo2Is.Contains(Combo2->First_Cab_ID)) {
            int32 ID = Combo2->First_Cab_ID;
            FString InfoMessage = FString::Printf(TEXT("Combo 2 first cab Id: %d"), ID);
            GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, InfoMessage);
            //Combo2->Propagate_Json(*Row.GetCDUCabinet(ID), *Row.GetComputeRackCabinet(ID + 1), *Row.GetComputeRackCabinet(ID + 2), *Row.GetComputeRackCabinet(ID + 3));
        }
    }
}
