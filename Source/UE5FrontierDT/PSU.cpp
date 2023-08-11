// Fill out your copyright notice in the Description page of Project Settings.

#include "PSU.h"

#include "Engine/Blueprint.h"
#include "Engine/World.h"
#include "Editor/EditorEngine.h"

// Sets default values
APSU::APSU()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void APSU::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void APSU::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

AActor* APSU::SpawnActorInWorld(FString ActorClassPath, FString WorldPath, bool bUseEditorWorld, bool& bOutSuccess, FString& OutInfoMessage){
    UBlueprint* BlueprintActor = Cast<UBlueprint>(StaticLoadObject(UBlueprint::StaticClass(),nullptr, *ActorClassPath));
    if (BlueprintActor == nullptr || !BlueprintActor->GeneratedClass->IsChildOf(AActor::StaticClass())){
        bOutSuccess=false;
        OutInfoMessage = FString::Printf(TEXT("Spawn Actor in World Failed - Path doesn't lead to a valid Actor. %s'"),*ActorClassPath);
        return nullptr;
    }
    UWorld* World = nullptr;
    if (bUseEditorWorld){
        World= GEditor->GetEditorWorldContext().World();
    } else {
        World = Cast<UWorld>(StaticLoadObject(UWorld::StaticClass(),nullptr,*WorldPath));
        if(World==nullptr){
            bOutSuccess=false;
            OutInfoMessage = FString::Printf(TEXT("Spawn Actor in World Failed - Path doesn't lead to a valid Actor. %s'"),*ActorClassPath);
            return nullptr;
            
        }
    }
    AActor* SpawnActor = World->SpawnActor(BlueprintActor->GeneratedClass);
    bOutSuccess=true;
    OutInfoMessage = FString::Printf(TEXT("Spawn Actor in World Succeeded '%s'"), *ActorClassPath);
    if(World != GEditor->GetEditorWorldContext().World()){
        OutInfoMessage += "\n--- Warning ---";
        OutInfoMessage += "\nThe world used isn't the same as the world opened in the editor.";
        OutInfoMessage += "\nIf you try to open it without saving it first, Unreal will crash.";
    }
    return SpawnActor;
}

/** Please add a function description */

void APSU::Propagate_Json(FARectifierStruct Rectifier){
    double power_max = 4000.0;// Rectifier->power_max;
    double percentage = Rectifier.power / power_max;
    //double percentage = Rectifier->power / Rectifier->power_max
    /** Please add a function description */
    Update_Color_According_to_Power(percentage);
    //
    //Update_Color_According_to_Power(percentage);
}
