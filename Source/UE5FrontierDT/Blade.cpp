// Fill out your copyright notice in the Description page of Project Settings.


#include "Blade.h"

// Sets default values
ABlade::ABlade()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ABlade::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ABlade::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ABlade::Propagate_Json(FABladeStruct Blade)
{
    // Color the Blade
    
    // Propagate to Children
    TArray<AActor*> AttachedActors;
    GetAttachedActors(AttachedActors);
    for (auto* AttachedActor : AttachedActors)
    {
        AComputeNode* Node = Cast<AComputeNode>(AttachedActor);
        if(Node != nullptr) {
            switch (Node->Node_ID){
                case 0:
                    Node->Propagate_Json(Blade.nodes.node_0);
                    break;
                case 1:
                    Node->Propagate_Json(Blade.nodes.node_1);
                default:
                    break;
            }
            continue;
        }
    }
}
