// Fill out your copyright notice in the Description page of Project Settings.


#include "ComputeNode.h"

// Sets default values
AComputeNode::AComputeNode()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AComputeNode::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AComputeNode::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AComputeNode::Propagate_Json(FANodeStruct Node)
{
    Job_ID = Node.jobID;
    Update_Color_by_Job_ID();
    GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Blue, TEXT("Job_ID: ") + FString::FromInt(Job_ID));
    TArray<AActor*> AttachedActors;
    GetAttachedActors(AttachedActors);
    for (auto* AttachedActor : AttachedActors)
    {
        ACPU* CPU = Cast<ACPU>(AttachedActor);
        AGPU* GPU = Cast<AGPU>(AttachedActor);
        ADIMM* DIMM = Cast<ADIMM>(AttachedActor);

        if (CPU != nullptr) {
            CPU->Propagate_Json(*Node.GetCPU(CPU->CPU_ID));
        } else if (GPU != nullptr) {
            GPU->Propagate_Json(*Node.GetGPU(GPU->GPU_ID));
        } else if (DIMM != nullptr) {
            DIMM->Propagate_Json(*Node.GetDIMM(DIMM->DIMM_ID));
        }
    }
}
