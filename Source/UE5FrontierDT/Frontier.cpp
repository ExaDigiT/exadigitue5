// Fill out your copyright notice in the Description page of Project Settings.


#include "Frontier.h"

// Sets default values
AFrontier::AFrontier()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AFrontier::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AFrontier::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AFrontier::Propagate_Json(FAClusterStruct Cluster)
{
    TArray<AActor*> AttachedActors;
    GetAttachedActors(AttachedActors);
    for (auto* AttachedActor : AttachedActors)
    {
        ARowRegular* RowR = Cast<ARowRegular>(AttachedActor);
        if(RowR != nullptr) {
            switch (RowR->Row_ID){
                case 0:
                    RowR->Propagate_Json(Cluster.rows.row_0);
                    break;
                case 1:
                    RowR->Propagate_Json(Cluster.rows.row_1);
                    break;
                case 2:
                    RowR->Propagate_Json(Cluster.rows.row_2);
                    break;
                // case 3: IRRegalar
                case 4:
                    RowR->Propagate_Json(Cluster.rows.row_4);
                    break;
                case 5:
                    RowR->Propagate_Json(Cluster.rows.row_5);
                    break;
                // case 6: IRRegular
                default:
                    break;
            }
            continue;
        }
        ARow_IrregularFour* RowIR4 = Cast<ARow_IrregularFour>(AttachedActor);
        if(RowIR4 != nullptr) {
            switch (RowIR4->Row_ID){
                case 3:
                    RowIR4->Propagate_Json(Cluster.rows.row_3);
                    break;
                default:
                    break;
            }
            continue;
        }
        ARow_IrregularSeven* RowIR7 = Cast<ARow_IrregularSeven>(AttachedActor);
        if(RowIR7 != nullptr) {
            switch (RowIR7->Row_ID){
                case 6:
                    RowIR7->Propagate_Json(Cluster.rows.row_6);
                    break;
                default:
                    break;
            }
            continue;
        }
    }
}
