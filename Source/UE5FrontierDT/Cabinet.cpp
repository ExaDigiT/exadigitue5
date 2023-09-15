// Fill out your copyright notice in the Description page of Project Settings.


#include "Cabinet.h"

// Sets default values
ACabinet::ACabinet()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ACabinet::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ACabinet::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ACabinet::Propagate_Json(FACabinetStruct Cabinet){
    TArray<AActor*> AttachedActors;
    GetAttachedActors(AttachedActors);
    for (auto* AttachedActor : AttachedActors) {
        ARack* Rack = Cast<ARack>(AttachedActor);
        if (Rack != nullptr) {
            Rack->Propagate_Json(Cabinet.chassis);
        }
        /*
        ACableTray* CableTray = Cast<ACableTray>(AttachedActor);
        if (CableTray != nullptr) {
            CableTray->PropagateJson()
        }
        */
    }
}
