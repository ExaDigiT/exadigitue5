// Fill out your copyright notice in the Description page of Project Settings.


#include "CDU_Internal.h"

#include "Engine/Blueprint.h"
#include "Engine/World.h"
#include "Editor/EditorEngine.h"

// Sets default values
ACDU_Internal::ACDU_Internal()
{
    // Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
    PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ACDU_Internal::BeginPlay()
{
    Super::BeginPlay();

}

// Called every frame
void ACDU_Internal::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

}


void ACDU_Internal::Propagate_Json(FACabinetStruct CDU)
{
    double power_max = 12000.0;
    double percentage = CDU.power / power_max;
    Update_Color_by_Power(percentage);

    // Update text components
    Update_Rack_Return_Temp(CDU.rack_return_temp, "C");
    Update_Rack_Supply_Temp(CDU.rack_supply_temp, "C");
    Update_Rack_Supply_Press(CDU.rack_supply_pressure, "psig");
    Update_Rack_Return_Press(CDU.rack_return_pressure, "psig");
    Update_Rack_Flowrate(CDU.rack_flowrate, "gpm");
}
