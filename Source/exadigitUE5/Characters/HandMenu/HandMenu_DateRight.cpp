// see COPYRIGHT file.


#include "HandMenu_DateRight.h"

// Sets default values
AHandMenu_DateRight::AHandMenu_DateRight()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AHandMenu_DateRight::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AHandMenu_DateRight::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}


/*
//AHandMenu_DateRight::dateTriple
FString AHandMenu_DateRight::getdateNtime(int64 Timestamp)
{
    FString PrettyTimestamp = FDateTime::FromUnixTimestamp(Timestamp).ToFormattedString(TEXT("%Y-%m-%dT%H:%M:%S"));
    return PrettyTimestamp;
}*/
FString AHandMenu_DateRight::getdate(int64 Timestamp)
{
    FString PrettyTimestamp = FDateTime::FromUnixTimestamp(Timestamp).ToFormattedString(TEXT("%Y-%m-%dT"));
    return PrettyTimestamp;
}
FString AHandMenu_DateRight::getyear(int64 Timestamp)
{
    FString PrettyTimestamp = FDateTime::FromUnixTimestamp(Timestamp).ToFormattedString(TEXT("%Y"));
    return PrettyTimestamp;
}
FString AHandMenu_DateRight::getmonth(int64 Timestamp)
{
    FString PrettyTimestamp = FDateTime::FromUnixTimestamp(Timestamp).ToFormattedString(TEXT("%m"));
    return PrettyTimestamp;
}
FString AHandMenu_DateRight::getday(int64 Timestamp)
{
    FString PrettyTimestamp = FDateTime::FromUnixTimestamp(Timestamp).ToFormattedString(TEXT("%d"));
    return PrettyTimestamp;
}
