// EnvUtils.h

#pragma once

#include "CoreMinimal.h"

// Declare the functions
extern void LoadEnvFile(const FString& FilePath);
extern FString GetEnvVariable(const FString& VarName);
