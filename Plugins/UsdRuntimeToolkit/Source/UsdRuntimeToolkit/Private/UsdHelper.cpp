#include "UsdHelper.h"
#include "USDStageActor.h" // Full header needed here to use AUsdStageActor methods

#include "UsdHelper.h"

UUsdHelper::UUsdHelper()
{
    // Optionally, set default properties for your component here
    PrimaryComponentTick.bCanEverTick = false; // Disable ticking unless needed
}

void UUsdHelper::LoadUsdFile(const FString& FilePath, AUsdStageActor* StageActor)
{
    if (!StageActor)
    {
        UE_LOG(LogTemp, Error, TEXT("Invalid USDStageActor provided!"));
        return;
    }

    if (!FPaths::FileExists(FilePath))
    {
        UE_LOG(LogTemp, Error, TEXT("USD file does not exist: %s"), *FilePath);
        return;
    }

    UE_LOG(LogTemp, Log, TEXT("Loading USD file: %s"), *FilePath);

    // Use the StageActor to load and render the USD file
    StageActor->SetRootLayer(FilePath);

    UE_LOG(LogTemp, Log, TEXT("USD file successfully loaded into USDStageActor: %s"), *FilePath);
}
