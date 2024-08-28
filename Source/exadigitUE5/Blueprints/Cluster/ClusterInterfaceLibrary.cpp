// Fill out your copyright notice in the Description page of Project Settings.


#include "ClusterInterfaceLibrary.h"

#include "HAL/PlatformFileManager.h" // Core
#include "Serialization/JsonSerializer.h" // Json
#include "JsonObjectConverter.h" // JsonUtilities
#include "Misc/FileHelper.h"


//FARowStruct* FAClusterStruct::GetRow(int32 Index) {
//    // Later we'll make FAClusterStruct an abstract base class or interface so that you can override the index checks
//    if (!rows.Contains(Index) && (0 <= Index && Index <= 6)) {
//        rows.Add(Index, FARowStruct());
//    }
//    return rows.Find(Index);
//}
//
//const TArray<int32> CDUCabinetIndexes = { 3, 4, 8, 12 };
//FACabinetStruct* FARowStruct::GetCDUCabinet(int32 Index) {
//    // TODO: Should we somehow check for the missing cabinets here?
//    if (!cabinets.Contains(Index) && CDUCabinetIndexes.Contains(Index)) {
//        cabinets.Add(Index, FACabinetStruct());
//        cabinets.Find(Index)->type = "CDU";
//    }
//    return cabinets.Find(Index);
//}
//
//const TArray<int32> ComputeRackCabinetIndexes = { 0, 1, 2, 5, 6, 7, 9, 10, 11, 13, 14, 15 };
//FACabinetStruct* FARowStruct::GetComputeRackCabinet(int32 Index) {
//    if (!cabinets.Contains(Index) && ComputeRackCabinetIndexes.Contains(Index)) {
//        cabinets.Add(Index, FACabinetStruct());
//        cabinets.Find(Index)->type = "Compute Rack";
//    }
//    return cabinets.Find(Index);
//}
//
//FARectifierStruct* FAChassiStruct::GetRectifier(int32 Index) {
//    if (!rectifiers.Contains(Index) && (0 <= Index && Index <= 3)) {
//        rectifiers.Add(Index, FARectifierStruct());
//    }
//    return rectifiers.Find(Index);
//}
//
//FAChassiStruct* FACabinetStruct::GetChassi(int32 Index) {
//    if (!chassis.Contains(Index) && (0 <= Index && Index <= 7)) {
//        chassis.Add(Index, FAChassiStruct());
//    }
//    return chassis.Find(Index);
//}
//
//FABladeStruct* FAChassiStruct::GetBlade(int32 Index) {
//    if (!blades.Contains(Index) && (0 <= Index && Index <= 7)) {
//        blades.Add(Index, FABladeStruct());
//    }
//    return blades.Find(Index);
//}
//
//FANodeStruct* FABladeStruct::GetNode(int32 Index) {
//    if (!nodes.Contains(Index) && (0 <= Index && Index <= 1)) {
//        nodes.Add(Index, FANodeStruct());
//    }
//    return nodes.Find(Index);
//}
//
//FACPUStruct* FANodeStruct::GetCPU(int32 Index) {
//    if (!cpus.Contains(Index) && (Index == 0)) {
//        cpus.Add(Index, FACPUStruct());
//    }
//    return cpus.Find(Index);
//}
//
//FAGPUStruct* FANodeStruct::GetGPU(int32 Index) {
//    if (!gpus.Contains(Index) && (0 <= Index && Index <= 3)) {
//        gpus.Add(Index, FAGPUStruct());
//    }
//    return gpus.Find(Index);
//}
//
//FADIMMStruct* FANodeStruct::GetDIMM(int32 Index) {
//    if (!dimms.Contains(Index) && (0 <= Index && Index <= 7)) {
//        dimms.Add(Index, FADIMMStruct());
//    }
//    return dimms.Find(Index);
//}
//
//FString EXADIGITUE5_API UBlueprintInterfaceLibrary::ReadStringFromFile(FString FilePath, bool& bOutSuccess, FString& OutInfoMessage){
//    if ( !FPlatformFileManager::Get().GetPlatformFile().FileExists(*FilePath))
//    {
//        bOutSuccess=false;
//        OutInfoMessage = FString::Printf(TEXT("Read String From File Failed - File doesn't exist."));
//        return "";
//    }
//    FString RetString = "";
//    if(!FFileHelper::LoadFileToString(RetString, *FilePath))
//    {
//        bOutSuccess=false;
//        OutInfoMessage = FString::Printf(TEXT("Read String From File Failed - File not readable."));
//        return "";
//    }
//    bOutSuccess=true;
//    OutInfoMessage = FString::Printf(TEXT("Read String From File Success - File read."));
//    return RetString;
//}
//
//TSharedPtr<FJsonObject> EXADIGITUE5_API UBlueprintInterfaceLibrary::ReadJson(FString JsonFilePath, bool& bOutSuccess, FString& OutInfoMessage){
//    FString JsonString = UBlueprintInterfaceLibrary::ReadStringFromFile(JsonFilePath, bOutSuccess, OutInfoMessage);
//    if(!bOutSuccess){
//        return nullptr;
//    }
//    TSharedPtr<FJsonObject> RetJsonObject;
//    if(!FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(JsonString),RetJsonObject)){
//        bOutSuccess = false;
//        OutInfoMessage = FString::Printf(TEXT("Read Json File Failure - Deserialize failed."));
//        return nullptr;
//  }
//    bOutSuccess = true;
//    OutInfoMessage = FString::Printf(TEXT("Read Json File Success - Json File read.'%s'"));
//    return RetJsonObject;
//    
//}
//
//FString EXADIGITUE5_API UBlueprintInterfaceLibrary::ResolvePath(FString Path) {
//    return IFileManager::Get().ConvertToAbsolutePathForExternalAppForRead(*FPaths::Combine(FPaths::ProjectDir(), Path));
//}

