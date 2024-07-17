// Fill out your copyright notice in the Description page of Project Settings.


#include "CDU.h"

#include "Engine/Blueprint.h"
#include "Engine/World.h"
#include "Editor/EditorEngine.h"
#include "CDU_Internal.h"

// Sets default values
ACDU::ACDU()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ACDU::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ACDU::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}


void ACDU::Propagate_Json(FACabinetStruct CDU)
{
	TArray<AActor*> AttachedActors;
	GetAttachedActors(AttachedActors);

	for (auto* AttachedActor : AttachedActors)
	{
        ACDU_Internal* CduInternal = Cast<ACDU_Internal>(AttachedActor);
        if (CduInternal)
        {
            // Call the method only if the cast was successful
            CduInternal->Propagate_Json(CDU);
        }
        else
        {
            UE_LOG(LogTemp, Warning, TEXT("Failed to cast %s to ACDU_Internal"), *AttachedActor->GetName());
        }
	}

    double power_max = 12000.0;
    double percentage = CDU.power / power_max;
    Update_Color_by_Power(percentage);
	Update_TextRender(CDU.power, "W");
}
