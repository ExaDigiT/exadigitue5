// Fill out your copyright notice in the Description page of Project Settings.
#include "CentralEnergyPlant.h"
#include "HTWR.h"
#include "HTWS.h"
#include "CTWR.h"
#include "CTWS.h"
#include "HeatExchangers.h"
#include "CoolingTowers.h"
#include "HeatPumps.h"

// Sets default values
ACentralEnergyPlant::ACentralEnergyPlant()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ACentralEnergyPlant::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ACentralEnergyPlant::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ACentralEnergyPlant::Propagate_Json(FACoolingStruct CoolingPlant)
{
    TArray<AActor*> AttachedActors;
    GetAttachedActors(AttachedActors);

    for (auto* AttachedActor : AttachedActors)
    {
        if (AttachedActor)
        {
            //UE_LOG(LogTemp, Log, TEXT("Attached Actor: %s"), *AttachedActor->GetName());

            if (AHTWR* Htwr = Cast<AHTWR>(AttachedActor))
            {
                Htwr->Propagate_Json(CoolingPlant);
            }
            else if (AHTWS* Htws = Cast<AHTWS>(AttachedActor))
            {
                Htws->Propagate_Json(CoolingPlant);
            }
            else if (ACTWR* Ctwr = Cast<ACTWR>(AttachedActor))
            {
                Ctwr->Propagate_Json(CoolingPlant);
            }
            else if (ACTWS* Ctws = Cast<ACTWS>(AttachedActor))
            {
                Ctws->Propagate_Json(CoolingPlant);
            }
            else if (AHeatExchangers* HeatExchangers = Cast<AHeatExchangers>(AttachedActor))
            {
                HeatExchangers->Propagate_Json(CoolingPlant);
            }
            else if (ACoolingTowers* CoolingTowers = Cast<ACoolingTowers>(AttachedActor))
            {
                CoolingTowers->Propagate_Json(CoolingPlant);
            }
            else if (AHeatPumps* HeatPumps = Cast<AHeatPumps>(AttachedActor))
            {
                HeatPumps->Propagate_Json(CoolingPlant);
            }
            else
            {
                UE_LOG(LogTemp, Warning, TEXT("Attached Actor is not of expected type"));
            }
        }
        else
        {
            UE_LOG(LogTemp, Error, TEXT("Attached Actor is null"));
        }
    }
}

