// EnvUtils.cpp

#include "EnvUtils.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "HAL/PlatformMisc.h"
#include "Logging/LogMacros.h"

void LoadEnvFile(const FString& FilePath)
{
    FString EnvFileContent;
    if (!FFileHelper::LoadFileToString(EnvFileContent, *FilePath))
    {
        UE_LOG(LogTemp, Error, TEXT("Failed to load .env file from %s"), *FilePath);
        return;
    }

    TArray<FString> Lines;
    EnvFileContent.ParseIntoArrayLines(Lines);

    for (const FString& Line : Lines)
    {
        FString Key, Value;
        if (Line.Split(TEXT("="), &Key, &Value))
        {
            // Trim any surrounding quotes from the value
            Value = Value.TrimQuotes();

            FPlatformMisc::SetEnvironmentVar(*Key, *Value);
            UE_LOG(LogTemp, Log, TEXT("Set environment variable: %s=%s"), *Key, *Value);
        }
    }
}

FString GetEnvVariable(const FString& VarName)
{
    // Allocate a buffer to store the environment variable value
    TCHAR Buffer[32767]; // Maximum size for an environment variable on Windows

    // Use the FPlatformMisc::GetEnvironmentVariable function to get the environment variable value
    FPlatformMisc::GetEnvironmentVariable(*VarName, Buffer, 32767);

    // Convert the TCHAR buffer to an FString and return it
    return FString(Buffer);
}
