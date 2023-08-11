// Fill out your copyright notice in the Description page of Project Settings.


#include "BlueprintInterfaceLibrary.h"

#include "HAL/PlatformFileManager.h" // Core
#include "Serialization/JsonSerializer.h" // Json
#include "JsonObjectConverter.h" // JsonUtilities
#include "Misc/FileHelper.h"

FString UE5FRONTIERDT_API UBlueprintInterfaceLibrary ::ReadStringFromFile(FString FilePath, bool& bOutSuccess, FString& OutInfoMessage){
    if ( !FPlatformFileManager::Get().GetPlatformFile().FileExists(*FilePath))
    {
        bOutSuccess=false;
        OutInfoMessage = FString::Printf(TEXT("Read String From File Failed - File doesn't exist."));
        return "";
    }
    FString RetString = "";
    if(!FFileHelper::LoadFileToString(RetString, *FilePath))
    {
        bOutSuccess=false;
        OutInfoMessage = FString::Printf(TEXT("Read String From File Failed - File not readable."));
        return "";
    }
    bOutSuccess=true;
    OutInfoMessage = FString::Printf(TEXT("Read String From File Success - File read."));
    return RetString;
}

TSharedPtr<FJsonObject> UE5FRONTIERDT_API UBlueprintInterfaceLibrary ::ReadJson(FString JsonFilePath, bool& bOutSuccess, FString& OutInfoMessage){
    FString JsonString = UBlueprintInterfaceLibrary::ReadStringFromFile(JsonFilePath, bOutSuccess, OutInfoMessage);
    if(!bOutSuccess){
        return nullptr;
    }
    TSharedPtr<FJsonObject> RetJsonObject;
    if(!FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(JsonString),RetJsonObject)){
        bOutSuccess = false;
        OutInfoMessage = FString::Printf(TEXT("Read Json File Failure - Deserialize failed."));
        return nullptr;
  }
    bOutSuccess = true;
    OutInfoMessage = FString::Printf(TEXT("Read Json File Success - Json File read.'%s'"));
    return RetJsonObject;
    
}



FAClusterStruct   UE5FRONTIERDT_API UBlueprintInterfaceLibrary :: ReadClusterStructFromJsonFile(FString JsonFilePath, bool& bOutSuccess, FString& OutInfoMessage){
    
    TSharedPtr<FJsonObject> JsonObject = UBlueprintInterfaceLibrary ::ReadJson(JsonFilePath,bOutSuccess,OutInfoMessage);
    if(!bOutSuccess){
        return FAClusterStruct();
    }
    FAClusterStruct RetClusterStruct;
    if(!FJsonObjectConverter::JsonObjectToUStruct<FAClusterStruct>(JsonObject.ToSharedRef(), &RetClusterStruct)){
        bOutSuccess = false;
//        OutInfoMessage = FString::Printf(TEXT("Read Struct Json Failure - Not able to convert to FAClusterStruct: '%s'"),*JsonFilePath);
        OutInfoMessage = FString::Printf(TEXT("Read Struct Json Failure - Not able to convert to FAClusterStruct!"));

        return FAClusterStruct();
    }
    bOutSuccess = true;
    //OutInfoMessage = FString::Printf(TEXT("Read Struct Json Success - Read FAClusterStruct: '%s'"),*JsonFilePath);
    OutInfoMessage = FString::Printf(TEXT("Read Struct Json Success - Read FAClusterStruct!"));
    
    return RetClusterStruct;
}

FARowsStruct UE5FRONTIERDT_API UBlueprintInterfaceLibrary :: extractFARowsStruct(FAClusterStruct cluster, bool& bOutSuccess, FString& OutInfoMessage){
    FARowsStruct RetRowsStruct;
//    if(!FJsonObjectConverter::JsonObjectToUStruct<FARowsStruct>(FAClusterStruct.ToSharedRef(), &RetClusterStruct)
    
    return RetRowsStruct;
}
FARowStruct UE5FRONTIERDT_API UBlueprintInterfaceLibrary :: extractFARowStruct(FARowsStruct rows, bool& bOutSuccess, FString& OutInfoMessage){return FARowStruct();}
FACabinetsStruct UE5FRONTIERDT_API UBlueprintInterfaceLibrary :: extractFACabinetsStruct(FARowStruct row, bool& bOutSuccess, FString& OutInfoMessage){return FACabinetsStruct();}
FACabinetStruct UE5FRONTIERDT_API UBlueprintInterfaceLibrary :: extractFACabinetStruct(FACabinetsStruct cabinets, bool& bOutSuccess, FString& OutInfoMessage){return FACabinetStruct();}
FAChassisStruct UE5FRONTIERDT_API UBlueprintInterfaceLibrary :: extractFAChassisStruct(FACabinetStruct cabinet, bool& bOutSuccess, FString& OutInfoMessage){return FAChassisStruct();}
FAChassiStruct UE5FRONTIERDT_API UBlueprintInterfaceLibrary :: extractFAChassiStruct(FAChassisStruct chassis, bool& bOutSuccess, FString& OutInfoMessage){return FAChassiStruct();}
FARectifiersStruct UE5FRONTIERDT_API UBlueprintInterfaceLibrary :: extractFARectifiersStruct(FAChassiStruct chassi, bool& bOutSuccess, FString& OutInfoMessage){return FARectifiersStruct();}
FARectifierStruct UE5FRONTIERDT_API UBlueprintInterfaceLibrary :: extractFARectifierStruct(FARectifiersStruct rectifiers, bool& bOutSuccess, FString& OutInfoMessage){return FARectifierStruct();}
double UE5FRONTIERDT_API UBlueprintInterfaceLibrary :: extractPower(FARectifierStruct rectifier, bool& bOutSuccess, FString& OutInfoMessage){return 0.0;}
