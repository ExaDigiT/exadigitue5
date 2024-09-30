// Fill out your copyright notice in the Description page of Project Settings.


#include "FrontierSampleDataComponent.h"
#include "Serialization/JsonSerializer.h"
#include "Misc/FileHelper.h"
#include "Misc/DateTime.h"
#include "Misc/DefaultValueHelper.h"


// Sets default values for this component's properties
UFrontierSampleDataComponent::UFrontierSampleDataComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UFrontierSampleDataComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...

}


// Called every frame
void UFrontierSampleDataComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}


TSharedPtr<FJsonObject> UFrontierSampleDataComponent::ReadFile(FString FilePath, bool& bOutSuccess, FString& OutInfoMessage) {
	if (!cachedFiles.Contains(FilePath)) {
		auto Content = UBlueprintInterfaceLibrary::ReadJson(FilePath, bOutSuccess, OutInfoMessage);
		if (bOutSuccess) {
			OutInfoMessage = FString::Printf(TEXT("Loaded %s"), *FilePath);
			cachedFiles.Add(FilePath, Content);
		}
		else {
			return nullptr;
		}
	}
	bOutSuccess = true;
	return *cachedFiles.Find(FilePath);
}

namespace FrontierSampleDataComponentHelpers {
	const TMap<int32, int32> CDUCabinetIndexes = {
		// xname of CDU is closest cabinet (there's also a "Dxxx" name on the diagrams, but the telemetry data doesn't use it)
		{2,  3},
		{3,  4},
		{6,  8},
		{9, 12},
	};

	const TMap<int32, int32> ComputeRackCabinetIndexes = {
		{ 0,  0},
		{ 1,  1},
		{ 2,  2},
		// cabinet_3 and cabinet_4 are CDUs and not part of xname numbering scheme
		{ 3,  5},
		{ 4,  6},
		{ 5,  7},
		// cabinet_8 is a CDU
		{ 6,  9},
		{ 7, 10},
		{ 8, 11},
		// cabinet_12 is a CDU
		{ 9, 13},
		{10, 14},
		{11, 15},
	};

	bool IsValidCDUIndex(int32 Row, int32 Col) {
		return (
			20 <= Row && Row <= 26 &&
			0 <= Col && Col <= 11 &&
			CDUCabinetIndexes.Contains(Col)
		);
	}

	bool IsValidComputeIndex(int32 Row, int32 Col, int32 Chassis, int32 Blade, int32 Node) {
		return (
			20 <= Row && Row <= 26 &&
			0 <= Col && Col <= 11 &&
			0 <= Chassis && Chassis <= 7 &&
			0 <= Blade && Blade <= 7 &&
			0 <= Node && Node <= 1
		);
	}
}

void UFrontierSampleDataComponent::GetData(AFrontier* Cluster, int64 Timestamp) {
	using namespace FrontierSampleDataComponentHelpers;
	bool bSuccess;
	FString InfoMessage;

	FString FullDataPath = UBlueprintInterfaceLibrary::ResolvePath(this->DataPath);

	int64 FileTimestamp = Timestamp - (Timestamp % (5 * 60)); // floor timestamp to 5 minutes
	FString FileName = FDateTime::FromUnixTimestamp(FileTimestamp).ToFormattedString(TEXT("%Y%m%dT%H%M%S")) + ".json";
	FString PrettyTimestamp = FDateTime::FromUnixTimestamp(Timestamp).ToFormattedString(TEXT("%Y-%m-%dT%H:%M:%S"));

	FAClusterStruct RetData = FAClusterStruct();

	if (!cachedFiles.Contains(FullDataPath + "/cduts/" + FileName)) {
		cachedFiles.Empty(); // clear the cache
		//GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Yellow, FString::Printf(TEXT("Loading data files %s/*/%s"), *FullDataPath, *FileName));
	}
	//GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Yellow, FString::Printf(TEXT("Loading timestamp %s"), *PrettyTimestamp));

	TSharedPtr<FJsonObject> CDUData = ReadFile(FullDataPath + "/cduts/" + FileName, bSuccess, InfoMessage);
	if (!bSuccess) {
		GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, InfoMessage);
		return;
	}

	// Validate CDUData fields
	if (!CDUData->HasTypedField<EJson::Array>(TEXT("timestamp")) ||
		!CDUData->HasTypedField<EJson::Array>(TEXT("xname")) ||
		!CDUData->HasTypedField<EJson::Array>(TEXT("row")) ||
		!CDUData->HasTypedField<EJson::Array>(TEXT("col")) ||
		!CDUData->HasTypedField<EJson::Array>(TEXT("power"))) {
		GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, TEXT("Missing or invalid fields in CDUData"));
		return;
	}

	auto CDUTimestamps = CDUData->GetArrayField("timestamp");
	auto CDUXnames = CDUData->GetArrayField("xname");
	auto CDURows = CDUData->GetArrayField("row");
	auto CDUCols = CDUData->GetArrayField("col");
	auto CDUPowers = CDUData->GetArrayField("power");

	for (int32 i = 0; i < CDUTimestamps.Num(); i++) {
		if (!CDUTimestamps[i].IsValid() || !CDURows[i].IsValid() || !CDUCols[i].IsValid() || !CDUPowers[i].IsValid()) {
			GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, TEXT("Null value in CDUData arrays"));
			continue;
		}

		if (Timestamp == CDUTimestamps[i]->AsNumber()) { // Timestamp should be floored to 15 seconds to match data
			int32 RowI = CDURows[i]->AsNumber(), ColI = CDUCols[i]->AsNumber();
			if (!IsValidCDUIndex(RowI, ColI)) {
				bSuccess = false;
				InfoMessage = FString::Printf(TEXT("Invalid index %d %d"), RowI, ColI);
				GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, InfoMessage);
				return;
			}
			FACabinetStruct* Cabinet = RetData.GetRow(RowI - 20)->GetCDUCabinet(FrontierSampleDataComponentHelpers::CDUCabinetIndexes[ColI]);
			Cabinet->power = CDUPowers[i]->AsNumber();
		}
	}

	TSharedPtr<FJsonObject> ChassisData = ReadFile(FullDataPath + "/chassists/" + FileName, bSuccess, InfoMessage);
	if (!bSuccess) {
		GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, InfoMessage);
		return;
	}

	// Validate ChassisData fields
	if (!ChassisData->HasTypedField<EJson::Array>(TEXT("timestamp")) ||
		!ChassisData->HasTypedField<EJson::Array>(TEXT("xname")) ||
		!ChassisData->HasTypedField<EJson::Array>(TEXT("row")) ||
		!ChassisData->HasTypedField<EJson::Array>(TEXT("col")) ||
		!ChassisData->HasTypedField<EJson::Array>(TEXT("chassis")) ||
		!ChassisData->HasTypedField<EJson::Array>(TEXT("rectifier_0_power")) ||
		!ChassisData->HasTypedField<EJson::Array>(TEXT("rectifier_1_power")) ||
		!ChassisData->HasTypedField<EJson::Array>(TEXT("rectifier_2_power")) ||
		!ChassisData->HasTypedField<EJson::Array>(TEXT("rectifier_3_power"))) {
		GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, TEXT("Missing or invalid fields in ChassisData"));
		return;
	}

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
		if (!ChassisTimestamps[i].IsValid() || !ChassisRows[i].IsValid() || !ChassisCols[i].IsValid() || !ChassisChassis[i].IsValid() || !ChassisRect0Powers[i].IsValid() || !ChassisRect1Powers[i].IsValid() || !ChassisRect2Powers[i].IsValid() || !ChassisRect3Powers[i].IsValid()) {
			GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, TEXT("Null value in ChassisData arrays"));
			continue;
		}

		if (Timestamp == ChassisTimestamps[i]->AsNumber()) { // Timestamp should be floored to 15 seconds to match data
			int32 RowI = ChassisRows[i]->AsNumber(), ColI = ChassisCols[i]->AsNumber(), ChassiI = ChassisChassis[i]->AsNumber();
			if (!IsValidComputeIndex(RowI, ColI, ChassiI, 0, 0)) {
				bSuccess = false;
				InfoMessage = FString::Printf(TEXT("Invalid index %d %d %d"), RowI, ColI, ChassiI);
				GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, InfoMessage);
				return;
			}
			auto Chassi = RetData.GetRow(RowI - 20)->GetComputeRackCabinet(FrontierSampleDataComponentHelpers::ComputeRackCabinetIndexes[ColI])->GetChassi(ChassiI);
			Chassi->GetRectifier(0)->power = ChassisRect0Powers[i]->AsNumber();
			Chassi->GetRectifier(1)->power = ChassisRect1Powers[i]->AsNumber();
			Chassi->GetRectifier(2)->power = ChassisRect2Powers[i]->AsNumber();
			Chassi->GetRectifier(3)->power = ChassisRect3Powers[i]->AsNumber();
		}
	}

	TSharedPtr<FJsonObject> NodeData = ReadFile(FullDataPath + "/nodets/" + FileName, bSuccess, InfoMessage);
	if (!bSuccess) {
		GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, InfoMessage);
		return;
	}

	// Validate NodeData fields
	if (!NodeData->HasTypedField<EJson::Array>(TEXT("timestamp")) ||
		!NodeData->HasTypedField<EJson::Array>(TEXT("xname")) ||
		!NodeData->HasTypedField<EJson::Array>(TEXT("row")) ||
		!NodeData->HasTypedField<EJson::Array>(TEXT("col")) ||
		!NodeData->HasTypedField<EJson::Array>(TEXT("chassis")) ||
		!NodeData->HasTypedField<EJson::Array>(TEXT("blade")) ||
		!NodeData->HasTypedField<EJson::Array>(TEXT("node")) ||
		!NodeData->HasTypedField<EJson::Array>(TEXT("allocation_id")) ||
		!NodeData->HasTypedField<EJson::Array>(TEXT("gpu_0_power")) ||
		!NodeData->HasTypedField<EJson::Array>(TEXT("gpu_1_power")) ||
		!NodeData->HasTypedField<EJson::Array>(TEXT("gpu_2_power")) ||
		!NodeData->HasTypedField<EJson::Array>(TEXT("gpu_3_power"))) {
		GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, TEXT("Missing or invalid fields in NodeData"));
		return;
	}

	auto NodeTimestamps = NodeData->GetArrayField("timestamp");
	auto NodeXnames = NodeData->GetArrayField("xname");
	auto NodeRows = NodeData->GetArrayField("row");
	auto NodeCols = NodeData->GetArrayField("col");
	auto NodeChassis = NodeData->GetArrayField("chassis");
	auto NodeBlades = NodeData->GetArrayField("blade");
	auto NodeNodes = NodeData->GetArrayField("node");
	auto NodeAllocationIds = NodeData->GetArrayField("allocation_id");
	auto NodeGPU0Powers = NodeData->GetArrayField("gpu_0_power");
	auto NodeGPU1Powers = NodeData->GetArrayField("gpu_1_power");
	auto NodeGPU2Powers = NodeData->GetArrayField("gpu_2_power");
	auto NodeGPU3Powers = NodeData->GetArrayField("gpu_3_power");

	for (int32 i = 0; i < NodeTimestamps.Num(); i++) {
		if (!NodeTimestamps[i].IsValid() || !NodeRows[i].IsValid() || !NodeCols[i].IsValid() || !NodeChassis[i].IsValid() || !NodeBlades[i].IsValid() || !NodeNodes[i].IsValid() || !NodeGPU0Powers[i].IsValid() || !NodeGPU1Powers[i].IsValid() || !NodeGPU2Powers[i].IsValid() || !NodeGPU3Powers[i].IsValid()) {
			GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, TEXT("Null value in NodeData arrays"));
			continue;
		}

		if (Timestamp == NodeTimestamps[i]->AsNumber()) { // Timestamp should be floored to 15 seconds to match data
			int32 RowI = NodeRows[i]->AsNumber(), ColI = NodeCols[i]->AsNumber(), ChassiI = NodeChassis[i]->AsNumber(), BladeI = NodeBlades[i]->AsNumber(), NodeI = NodeNodes[i]->AsNumber();
			if (!IsValidComputeIndex(RowI, ColI, ChassiI, BladeI, NodeI)) {
				bSuccess = false;
				InfoMessage = FString::Printf(TEXT("Invalid index %d %d %d %d %d"), RowI, ColI, ChassiI, BladeI, NodeI);
				GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, InfoMessage);
				return;
			}

			auto Node = RetData.GetRow(RowI - 20)->GetComputeRackCabinet(FrontierSampleDataComponentHelpers::ComputeRackCabinetIndexes[ColI])->GetChassi(ChassiI)->GetBlade(BladeI)->GetNode(NodeI);
			Node->GetGPU(0)->power = NodeGPU0Powers[i]->AsNumber();
			Node->GetGPU(1)->power = NodeGPU1Powers[i]->AsNumber();
			Node->GetGPU(2)->power = NodeGPU2Powers[i]->AsNumber();
			Node->GetGPU(3)->power = NodeGPU3Powers[i]->AsNumber();
		}
	}

	bSuccess = true;
	Cluster->Propagate_Json(RetData);
}
