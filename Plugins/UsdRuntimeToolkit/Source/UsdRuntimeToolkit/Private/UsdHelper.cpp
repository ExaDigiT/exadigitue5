#include "UsdHelper.h"

// USD Includes
#include "USDIncludesStart.h"
#include "pxr/usd/usd/stage.h"
#include "pxr/usd/usd/prim.h"
#include "pxr/usd/sdf/path.h"
#include "USDIncludesEnd.h"

#include "UsdHelper.h"

// USD Includes
#include "USDIncludesStart.h"
#include "pxr/usd/usd/stage.h"
#include "USDIncludesEnd.h"

void UUsdHelper::LoadUsdFile(const FString& FilePath)
{
    std::string UsdFilePath = TCHAR_TO_UTF8(*FilePath);
    UsdStage = pxr::UsdStage::Open(UsdFilePath);

    if (UsdStage)
    {
        UE_LOG(LogTemp, Log, TEXT("USD file loaded successfully: %s"), *FilePath);
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("Failed to load USD file: %s"), *FilePath);
    }
}

FString UUsdHelper::GetRootPrimPath() const
{
    if (UsdStage)
    {
        return FString(UsdStage->GetPseudoRoot().GetPath().GetText());
    }
    return FString();
}


TArray<FString> UUsdHelper::GetChildrenPaths(const FString& PrimPath) const
{
    TArray<FString> Children;

    if (UsdStage)
    {
        // Convert FString to std::string and then to pxr::SdfPath
        std::string PrimPathString = TCHAR_TO_UTF8(*PrimPath);
        pxr::SdfPath UsdPath(PrimPathString);

        // Get the parent prim
        pxr::UsdPrim ParentPrim = UsdStage->GetPrimAtPath(UsdPath);

        if (ParentPrim.IsValid())
        {
            // Iterate through children and collect their paths
            for (const pxr::UsdPrim& ChildPrim : ParentPrim.GetChildren())
            {
                if (ChildPrim.IsValid())
                {
                    Children.Add(FString(ChildPrim.GetPath().GetText()));
                }
            }
        }
        else
        {
            UE_LOG(LogTemp, Warning, TEXT("Invalid prim at path: %s"), *PrimPath);
        }
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("UsdStage is not initialized."));
    }

    return Children;
}
