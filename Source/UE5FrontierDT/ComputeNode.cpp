// Fill out your copyright notice in the Description page of Project Settings.


#include "ComputeNode.h"

// Sets default values
AComputeNode::AComputeNode()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AComputeNode::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AComputeNode::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AComputeNode::Propagate_Json(FANodeStruct Node){

}
