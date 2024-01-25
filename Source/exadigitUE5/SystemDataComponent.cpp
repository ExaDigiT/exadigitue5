// Fill out your copyright notice in the Description page of Project Settings.


#include "SystemDataComponent.h"


// Sets default values for this component's properties
USystemDataComponent::USystemDataComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}


// Called when the game starts
void USystemDataComponent::BeginPlay()
{
	Super::BeginPlay();
}


// Called every frame
void USystemDataComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}


void USystemDataComponent::GetData(int64 Timestamp, FAClusterStruct& Data, bool& bOutSuccess, FString& OutInfoMessage) {
}
