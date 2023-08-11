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
    for (auto* Attached : AttachedActors)
    {
        /*FARectifierStruct& AA = dynamic_cast<FARectifierStruct*>(Attached);
        if(AA != nullptr)
            switch (Attached->Rectifier_ID) {
                case 0:
                    Attached->Propagage_Json(Chassi.rectifier_0);
                    break;
                case 1:
                    Attached->Propagage_Json(Chassi.rectifier_1);
                    break;
                case 2:
                    Attached->Propagage_Json(Chassi.rectifier_2);
                    break;
                case 3:
                    Attached->Propagage_Json(Chassi.rectifier_3);
                    break;
                default:
                    break;
            }
         */
    }
    
}
