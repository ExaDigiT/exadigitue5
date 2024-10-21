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
    TArray<int32> RowRegularIs = { 0, 1, 2, 3, 4 };
    FString InfoMessage;

    for (auto* AttachedActor : AttachedActors)
    {
        if (AttachedActor != nullptr) {
            ARowRegular* RowR = Cast<ARowRegular>(AttachedActor);
            //ARow_IrregularFour* RowIR4 = Cast<ARow_IrregularFour>(AttachedActor);
            //ARow_IrregularSeven* RowIR7 = Cast<ARow_IrregularSeven>(AttachedActor);
            if (RowR != nullptr) {
                InfoMessage = FString::Printf(TEXT("Propagating data in row %d"), RowR->Row_ID);
                GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, InfoMessage);
                if (RowR != nullptr && RowRegularIs.Contains(RowR->Row_ID)) {
                    RowR->Propagate_Json(*Cluster.GetRow(RowR->Row_ID));
                } /* else if (RowIR4 != nullptr && RowIR4->Row_ID == 3) {
                    RowIR4->Propagate_Json(*Cluster.GetRow(RowIR4->Row_ID));
                } else if (RowIR7 != nullptr && RowIR7->Row_ID == 6) {
                    RowIR7->Propagate_Json(*Cluster.GetRow(RowIR7->Row_ID));
                }*/
            }
        }
    }
}
