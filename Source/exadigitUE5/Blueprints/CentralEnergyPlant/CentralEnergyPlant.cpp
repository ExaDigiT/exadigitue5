// Fill out your copyright notice in the Description page of Project Settings.
#include "CentralEnergyPlant.h"
#include "HTWR.h"
#include "HTWS.h"
#include "CTWR.h"
#include "CTWS.h"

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
    if (!this)
    {
        UE_LOG(LogTemp, Error, TEXT("Please spawn Central Energy Plant so all values can be displayed."));
        GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, FString::Printf(TEXT("Please spawn Central Energy Plant so all values can be displayed.")));
        return;
    }

    TArray<AActor*> AttachedActors;
    GetAttachedActors(AttachedActors);

    // Handle case when CEP isn't spawned yet
    UE_LOG(LogTemp, Warning, TEXT("ATTACHED ACTORS TEST"));

    if (AttachedActors.Num() == 0)
    {
        UE_LOG(LogTemp, Error, TEXT("No Attached Actors found"));
        return;
    }

    for (auto* AttachedActor : AttachedActors)
    {
        if (AttachedActor)
        {
            UE_LOG(LogTemp, Log, TEXT("Attached Actor: %s"), *AttachedActor->GetName());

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

