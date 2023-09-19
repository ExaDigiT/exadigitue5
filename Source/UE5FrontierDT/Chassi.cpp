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
        if(Rectifier != nullptr) {
            switch (Rectifier->Rectifier_ID){
                case 0:
                    Rectifier->Propagate_Json(Chassi.rectifiers.rectifier_0);
                    break;
                case 1:
                    Rectifier->Propagate_Json(Chassi.rectifiers.rectifier_1);
                    break;
                case 2:
                    Rectifier->Propagate_Json(Chassi.rectifiers.rectifier_2);
                    break;
                case 3:
                    Rectifier->Propagate_Json(Chassi.rectifiers.rectifier_3);
                    break;
                default:
                    break;
                    
            }
            //We matched Rectifier != nullptr, therefore, the rectifier was selected and propagated,
            continue;  // Continue the for loop with next attached actor!
        }
        
        ABlade* Blade = Cast<ABlade>(AttachedActor);
        if(Blade != nullptr) {
            switch (Blade->Blade_ID){
                case 0:
                    Blade->Propagate_Json(Chassi.blades.blade_0);
                    break;
                case 1:
                    Blade->Propagate_Json(Chassi.blades.blade_1);
                    break;
                case 2:
                    Blade->Propagate_Json(Chassi.blades.blade_2);
                    break;
                case 3:
                    Blade->Propagate_Json(Chassi.blades.blade_3);
                    break;
                case 4:
                    Blade->Propagate_Json(Chassi.blades.blade_4);
                    break;
                case 5:
                    Blade->Propagate_Json(Chassi.blades.blade_5);
                    break;
                case 6:
                    Blade->Propagate_Json(Chassi.blades.blade_6);
                    break;
                case 7:
                    Blade->Propagate_Json(Chassi.blades.blade_7);
                    break;
                default:
                    break;
                        
                }
                //We matched Rectifier != nullptr, therefore, the rectifier was selected and propagated,
                continue;  // Continue the for loop with next attached actor!
            }
        // Continue here with additional casts
    }
    
}
