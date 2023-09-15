// Fill out your copyright notice in the Description page of Project Settings.


#include "Rack.h"

// Sets default values
ARack::ARack()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ARack::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ARack::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ARack::Propagate_Json(FAChassisStruct Chassis){
    TArray<AActor*> AttachedActors;
    GetAttachedActors(AttachedActors);
    for (auto* AttachedActor : AttachedActors) {
        ATray* Tray = Cast<ATray>(AttachedActor);
        if (Tray != nullptr) {
            FAChassiStruct* Chassi_Left=nullptr;
            FAChassiStruct* Chassi_Right=nullptr;
            switch(Tray->Chassi_ID_Left) {
                case 0:
                    Chassi_Left=&Chassis.chassis_0;
                    break;
                case 1:
                    Chassi_Left=&Chassis.chassis_1;
                    break;
                case 2:
                    Chassi_Left=&Chassis.chassis_2;
                    break;
                case 3:
                    Chassi_Left=&Chassis.chassis_3;
                    break;
                case 4:
                    Chassi_Left=&Chassis.chassis_4;
                    break;
                case 5:
                    Chassi_Left=&Chassis.chassis_5;
                    break;
                case 6:
                    Chassi_Left=&Chassis.chassis_6;
                    break;
                case 7:
                    Chassi_Left=&Chassis.chassis_7;
                    break;
                default:
                    break;
            }
            switch(Tray->Chassi_ID_Right) {
                case 0:
                    Chassi_Right=&Chassis.chassis_0;
                    break;
                case 1:
                    Chassi_Right=&Chassis.chassis_1;
                    break;
                case 2:
                    Chassi_Right=&Chassis.chassis_2;
                    break;
                case 3:
                    Chassi_Right=&Chassis.chassis_3;
                    break;
                case 4:
                    Chassi_Right=&Chassis.chassis_4;
                    break;
                case 5:
                    Chassi_Right=&Chassis.chassis_5;
                    break;
                case 6:
                    Chassi_Right=&Chassis.chassis_6;
                    break;
                case 7:
                    Chassi_Right=&Chassis.chassis_7;
                    break;
                default:
                    break;
            }
            Tray->Propagate_Json(*Chassi_Left,*Chassi_Right);
        }
    }
}
