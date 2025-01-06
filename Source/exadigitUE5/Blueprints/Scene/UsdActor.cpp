// see COPYRIGHT file.


#include "UsdActor.h"

// Sets default values
AUsdActor::AUsdActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AUsdActor::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AUsdActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

