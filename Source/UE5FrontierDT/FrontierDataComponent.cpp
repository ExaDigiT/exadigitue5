// Fill out your copyright notice in the Description page of Project Settings.


#include "FrontierDataComponent.h"
#include "Serialization/JsonSerializer.h"
#include "Misc/FileHelper.h"
#include "Misc/DateTime.h"
#include "Misc/DefaultValueHelper.h"


// Sets default values for this component's properties
UUFrontierDataComponent::UUFrontierDataComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UUFrontierDataComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...

}


// Called every frame
void UUFrontierDataComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}


TSharedPtr<FJsonObject> UUFrontierDataComponent::ReadFile(FString FilePath, bool& bOutSuccess, FString& OutInfoMessage) {
	if (!cachedFiles.Contains(FilePath)) {
		auto Content = UBlueprintInterfaceLibrary::ReadJson(FilePath, bOutSuccess, OutInfoMessage);
		if (bOutSuccess) {
			OutInfoMessage = FString::Printf(TEXT("Loaded %s"), *FilePath);
			cachedFiles.Add(FilePath, Content);
		} else {
			return nullptr;
		}
	}
	return *cachedFiles.Find(FilePath);
}


FARowStruct* GetRow(FAClusterStruct& Data, int32 Row) {
	switch (Row) {
		case 20: return &(Data.rows.row_0);
		case 21: return &(Data.rows.row_1);
		case 22: return &(Data.rows.row_2);
		case 23: return &(Data.rows.row_3);
		case 24: return &(Data.rows.row_4);
		case 25: return &(Data.rows.row_5);
		case 26: return &(Data.rows.row_6);
		default: return nullptr;
	}
}



FACabinetStruct* GetComputeRackCabinet(FAClusterStruct& Data, int32 Row, int32 Col) {
	FARowStruct* RowStruct = GetRow(Data, Row);
	if (RowStruct == nullptr) return nullptr;
	switch (Col) {
		case 0: return &(RowStruct->cabinets.cabinet_0);
		case 1: return &(RowStruct->cabinets.cabinet_1);
		case 2: return &(RowStruct->cabinets.cabinet_2);
			// cabinet_3, cabinet4 are CDUs and not part of xname numbering scheme
		case 3: return &(RowStruct->cabinets.cabinet_5);
		case 4: return &(RowStruct->cabinets.cabinet_6);
		case 5: return &(RowStruct->cabinets.cabinet_7);
			// cabinet_8 is a CDU
		case 6: return &(RowStruct->cabinets.cabinet_9);
		case 7: return &(RowStruct->cabinets.cabinet_10);
		case 8: return &(RowStruct->cabinets.cabinet_11);
			// cabinet_12 is a CDU
		case 9: return &(RowStruct->cabinets.cabinet_13);
		case 10: return &(RowStruct->cabinets.cabinet_14);
		case 11: return &(RowStruct->cabinets.cabinet_15);
		default: return nullptr;
	}
}


FAChassiStruct* GetChassis(FAClusterStruct& Data, int32 Row, int32 Col, int32 Chassis) {
	FACabinetStruct* CabinetStruct = GetComputeRackCabinet(Data, Row, Col);
	if (CabinetStruct == nullptr) return nullptr;
	switch (Chassis) {
		case 0: return &(CabinetStruct->chassis.chassis_0);
		case 1: return &(CabinetStruct->chassis.chassis_1);
		case 2: return &(CabinetStruct->chassis.chassis_2);
		case 3: return &(CabinetStruct->chassis.chassis_3);
		case 4: return &(CabinetStruct->chassis.chassis_4);
		case 5: return &(CabinetStruct->chassis.chassis_5);
		case 6: return &(CabinetStruct->chassis.chassis_6);
		case 7: return &(CabinetStruct->chassis.chassis_7);
		default: return nullptr;
	}
}


FACabinetStruct* GetCDUCabinet(FAClusterStruct& Data, int32 Row, int32 Col) {
	FARowStruct* RowStruct = GetRow(Data, Row);
	if (RowStruct == nullptr) return nullptr;
	switch (Col) {
		// xname of CDU is closest cabinet (there's also a "Dxxx" name on the diagrams, but the telemetry data doesn't use it)
		case 2: return &(RowStruct->cabinets.cabinet_3);
		case 3: return &(RowStruct->cabinets.cabinet_4);
		case 6: return &(RowStruct->cabinets.cabinet_8);
		case 9: return &(RowStruct->cabinets.cabinet_12);
		default: return nullptr;
	}
}


void UUFrontierDataComponent::GetData(FString DataPath, int64 Timestamp, FAClusterStruct& Data, bool& bOutSuccess, FString& OutInfoMessage) {
	int64 FileTimestamp = Timestamp - (Timestamp % (15 * 60)); // floor timestamp to 15 minutes
	FString FileName = FDateTime::FromUnixTimestamp(FileTimestamp).ToFormattedString(TEXT("%Y%m%dT%H%M%S")) + ".json";
	FAClusterStruct RetData = FAClusterStruct();
	GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Yellow, FString::Printf(TEXT("GetData %s"), *DataPath));

	if (!cachedFiles.Contains(DataPath + "/cduts/" + FileName)) {
		cachedFiles.Empty(); // clear the cache
	}

	TSharedPtr<FJsonObject> CDUData = ReadFile(DataPath + "/cduts/" + FileName, bOutSuccess, OutInfoMessage);
	if (!bOutSuccess) return;
	auto CDUTimestamps = CDUData->GetArrayField("timestamp");
	auto CDUXnames = CDUData->GetArrayField("xname");
	auto CDURows = CDUData->GetArrayField("row");
	auto CDUCols = CDUData->GetArrayField("col");
	auto CDUPowers = CDUData->GetArrayField("power");

	for (int32 i = 0; i < CDUTimestamps.Num(); i++) {
		if (Timestamp == CDUTimestamps[i]->AsNumber()) { // Timestamp should be floored to 15 seconds to match data
			auto Cabinet = GetCDUCabinet(RetData, CDURows[i]->AsNumber(), CDUCols[i]->AsNumber());
			if (Cabinet == nullptr) {
				bOutSuccess = false;
				OutInfoMessage = FString::Printf(TEXT("Invalid index %f %f"), CDURows[i]->AsNumber(), CDUCols[i]->AsNumber());
				return;
			};
			Cabinet->type = "CDU";
			Cabinet->power = CDUPowers[i]->AsNumber();
		}
	}

	TSharedPtr<FJsonObject> ChassisData = ReadFile(DataPath + "/chassists/" + FileName, bOutSuccess, OutInfoMessage);
	if (!bOutSuccess) return;
	auto ChassisTimestamps = ChassisData->GetArrayField("timestamp");
	auto ChassisXnames = ChassisData->GetArrayField("xname");
	auto ChassisRows = ChassisData->GetArrayField("row");
	auto ChassisCols = ChassisData->GetArrayField("col");
	auto ChassisChassis = ChassisData->GetArrayField("chassis");
	auto ChassisRect0Powers = ChassisData->GetArrayField("rectifier_0_power");
	auto ChassisRect1Powers = ChassisData->GetArrayField("rectifier_1_power");
	auto ChassisRect2Powers = ChassisData->GetArrayField("rectifier_2_power");
	auto ChassisRect3Powers = ChassisData->GetArrayField("rectifier_3_power");

	for (int32 i = 0; i < ChassisTimestamps.Num(); i++) {
		if (Timestamp == ChassisTimestamps[i]->AsNumber()) { // Timestamp should be floored to 15 seconds to match data
			auto Cabinet = GetComputeRackCabinet(RetData, ChassisRows[i]->AsNumber(), ChassisCols[i]->AsNumber());
			auto Chassis = GetChassis(RetData, ChassisRows[i]->AsNumber(), ChassisCols[i]->AsNumber(), ChassisChassis[i]->AsNumber());
			if (Chassis == nullptr) { // if chassis is valid, we know Cabinet is valid too
				bOutSuccess = false;
				OutInfoMessage = FString::Printf(TEXT("Invalid index %f %f"), ChassisRows[i]->AsNumber(), ChassisCols[i]->AsNumber(), ChassisChassis[i]->AsNumber());
				return;
			}
			Cabinet->type = "Compute Rack";
			Chassis->rectifiers.rectifier_0.power = ChassisRect0Powers[i]->AsNumber();
			Chassis->rectifiers.rectifier_1.power = ChassisRect1Powers[i]->AsNumber();
			Chassis->rectifiers.rectifier_2.power = ChassisRect2Powers[i]->AsNumber();
			Chassis->rectifiers.rectifier_3.power = ChassisRect3Powers[i]->AsNumber();
		}
	}

	// TSharedPtr<FJsonObject> NodeData = ReadFile(DataPath + "/nodets/" + FileName, bOutSuccess, OutInfoMessage);
	// if (!bOutSuccess) return;
	// auto NodeTimestamps = NodeData->GetArrayField("timestamp");
	// auto NodeXnames = NodeData->GetArrayField("xname");
	// auto NodeRows = NodeData->GetArrayField("row");
	// auto NodeCols = NodeData->GetArrayField("col");
	// auto NodeChassis = ChassisData->GetArrayField("chassis");
	// auto NodeBlades = NodeData->GetArrayField("blade");
	// auto NodeNodes = NodeData->GetArrayField("node");
	// for (int32 i = 0; i < NodeTimestamps.Num(); i++) {
	// 	if (Timestamp == NodeTimestamps[i]->AsNumber()) { // Timestamp should be floored to 15 seconds to match data
	// 		auto Cabinet = GetComputeRackCabinet(RetData, NodeRows[i]->AsNumber(), NodeCols[i]->AsNumber());
	// 		auto Chassis = GetChassis(RetData, NodeRows[i]->AsNumber(), NodeCols[i]->AsNumber(), NodeChassis[i]->AsNumber());
	// 		if (Chassis == nullptr) { // if chassis is valid, we know Cabinet is valid too
	//			bOutSuccess = false;
	//			OutInfoMessage = FString::Printf(TEXT("Invalid index %f %f"), ChassisRows[i]->AsNumber(), ChassisCols[i]->AsNumber(), ChassisChassis[i]->AsNumber());
	//			return;
	//		}
	// 		Cabinet->type = "Compute Rack";
	// 		Chassis->rectifiers.rectifier_0.power = ChassisRect0Powers[i]->AsNumber();
	// 		Chassis->rectifiers.rectifier_1.power = ChassisRect1Powers[i]->AsNumber();
	// 		Chassis->rectifiers.rectifier_2.power = ChassisRect2Powers[i]->AsNumber();
	// 		Chassis->rectifiers.rectifier_3.power = ChassisRect3Powers[i]->AsNumber();
	// 	}
	// }

	bOutSuccess = true;
	Data = RetData;
}
