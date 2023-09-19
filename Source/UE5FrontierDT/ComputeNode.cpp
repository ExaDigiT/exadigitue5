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
    TArray<AActor*> AttachedActors;
    GetAttachedActors(AttachedActors);
    for (auto* AttachedActor : AttachedActors)
    {
        ACPU* CPU = Cast<ACPU>(AttachedActor);
        if(CPU != nullptr) {
            switch (CPU->CPU_ID){
                case 0:
                    CPU->Propagate_Json(Node.cpus.cpu_0);
                    break;
                default:
                    break;
            }
            //We matched CPU != nullptr, therefore, the CPU was selected and propagated,
            continue;  // Continue the for loop with next attached actor!
        }
        AGPU* GPU = Cast<AGPU>(AttachedActor);
        if(GPU != nullptr) {
            switch (GPU->GPU_ID){
                case 0:
                    GPU->Propagate_Json(Node.gpus.gpu_0);
                    break;
                case 1:
                    GPU->Propagate_Json(Node.gpus.gpu_1);
                    break;
                case 2:
                    GPU->Propagate_Json(Node.gpus.gpu_0);
                    break;
                case 3:
                    GPU->Propagate_Json(Node.gpus.gpu_1);
                    break;
                default:
                    break;
            }
            continue;
        }
        ADIMM* DIMM = Cast<ADIMM>(AttachedActor);
        if(DIMM != nullptr) {
            switch (DIMM->DIMM_ID){
                case 0:
                    DIMM->Propagate_Json(Node.dimms.dimm_0);
                    break;
                case 1:
                    DIMM->Propagate_Json(Node.dimms.dimm_1);
                    break;
                case 2:
                    DIMM->Propagate_Json(Node.dimms.dimm_2);
                    break;
                case 3:
                    DIMM->Propagate_Json(Node.dimms.dimm_3);
                    break;
                case 4:
                    DIMM->Propagate_Json(Node.dimms.dimm_4);
                    break;
                case 5:
                    DIMM->Propagate_Json(Node.dimms.dimm_5);
                    break;
                case 6:
                    DIMM->Propagate_Json(Node.dimms.dimm_6);
                    break;
                case 7:
                    DIMM->Propagate_Json(Node.dimms.dimm_7);
                    break;
                default:
                    break;
            }
            continue;
        }
        // Continue here with additional casts
    }
}
