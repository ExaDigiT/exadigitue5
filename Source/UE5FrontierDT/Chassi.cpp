// Fill out your copyright notice in the Description page of Project Settings.


#include "Chassi.h"

// Sets default values
AChassi::AChassi()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AChassi::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AChassi::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}



void AChassi::Propagate_Json(FAChassiStruct Chassi){
    TArray<AActor*> AttachedActors;
    GetAttachedActors(AttachedActors);
    for (auto* AttachedActor : AttachedActors)
    {
        APSU* Rectifier = Cast<APSU>(AttachedActor);
        ABlade* Blade = Cast<ABlade>(AttachedActor);

        if (Rectifier != nullptr) {
            Rectifier->Propagate_Json(*Chassi.GetRectifier(Rectifier->Rectifier_ID));
        } else if (Blade != nullptr) {
            Blade->Propagate_Json(*Chassi.GetBlade(Blade->Blade_ID));
        }
    }
}
