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
    //UE_LOG(LogTemp, Log, TEXT("TESTING CLUSTER PROP JSON"));

    TArray<AActor*> AttachedActors;
    GetAttachedActors(AttachedActors);

    // Log the number of attached actors
    //UE_LOG(LogTemp, Log, TEXT("Number of Attached Actors: %d"), AttachedActors.Num());

    TArray<int32> RowRegularIs = { 0, 1, 2, 4, 5 };

    for (auto* AttachedActor : AttachedActors)
    {
        // Log each attached actor's name
        UE_LOG(LogTemp, Log, TEXT("Attached Actor: %s"), *AttachedActor->GetName());

        ARowRegular* RowR = Cast<ARowRegular>(AttachedActor);
        ARow_IrregularFour* RowIR4 = Cast<ARow_IrregularFour>(AttachedActor);
        ARow_IrregularSeven* RowIR7 = Cast<ARow_IrregularSeven>(AttachedActor);

        /*UE_LOG(LogTemp, Log, TEXT("Row Regular ID: %d"), RowR->Row_ID);
        UE_LOG(LogTemp, Log, TEXT("Row Iregular 4 ID: %d"), RowIR4->Row_ID);
        UE_LOG(LogTemp, Log, TEXT("Row Regular ID: %d"), RowR->Row_ID);*/

        // Additional Logging
        /*if (RowR != nullptr)
        {
            UE_LOG(LogTemp, Log, TEXT("Row Regular ID: %d"), RowR->Row_ID);
        }
        if (RowIR4 != nullptr)
        {
            UE_LOG(LogTemp, Log, TEXT("Row Irregular 4 ID: %d"), RowIR4->Row_ID);
        }
        if (RowIR7 != nullptr)
        {
            UE_LOG(LogTemp, Log, TEXT("Row Irregular 7 ID: %d"), RowIR7->Row_ID);
        }*/

        if (RowR != nullptr && RowRegularIs.Contains(RowR->Row_ID)) {
            UE_LOG(LogTemp, Log, TEXT("Row regular"));
            RowR->Propagate_Json(*Cluster.GetRow(RowR->Row_ID));
        } else if (RowIR4 != nullptr && RowIR4->Row_ID == 3) {
            UE_LOG(LogTemp, Log, TEXT("Row irregular 4"));
            RowIR4->Propagate_Json(*Cluster.GetRow(RowIR4->Row_ID));
        } else if (RowIR7 != nullptr && RowIR7->Row_ID == 6) {
            UE_LOG(LogTemp, Log, TEXT("Row irregular 7"));
            RowIR7->Propagate_Json(*Cluster.GetRow(RowIR7->Row_ID));
        }
        else
        {
            UE_LOG(LogTemp, Log, TEXT("NULL ERROR"));
        }
    }
}
