// see COPYRIGHT file.


#include "HandMenu_TimeRight.h"

// Sets default values
AHandMenu_TimeRight::AHandMenu_TimeRight()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AHandMenu_TimeRight::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AHandMenu_TimeRight::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}


FString AHandMenu_TimeRight::gethour(int64 Timestamp)
{
	FString PrettyTimestamp = FDateTime::FromUnixTimestamp(Timestamp).ToFormattedString(TEXT("%H"));
	return PrettyTimestamp;
}
FString AHandMenu_TimeRight::getminute(int64 Timestamp)
{
	FString PrettyTimestamp = FDateTime::FromUnixTimestamp(Timestamp).ToFormattedString(TEXT("%M"));
	return PrettyTimestamp;
}
FString AHandMenu_TimeRight::getsecond(int64 Timestamp)
{
	FString PrettyTimestamp = FDateTime::FromUnixTimestamp(Timestamp).ToFormattedString(TEXT("%S"));
	return PrettyTimestamp;
}
