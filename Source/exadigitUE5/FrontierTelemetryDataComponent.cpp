// Fill out your copyright notice in the Description page of Project Settings.


#include "FrontierTelemetryDataComponent.h"
#include "Serialization/JsonSerializer.h"
#include "Misc/FileHelper.h"
#include "Misc/DateTime.h"
#include "Misc/DefaultValueHelper.h"
#include "HttpModule.h"
#include "Interfaces/IHttpRequest.h"
#include "Interfaces/IHttpResponse.h"
#include "Frontier.h"


// Sets default values for this component's properties
UFrontierTelemetryDataComponent::UFrontierTelemetryDataComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UFrontierTelemetryDataComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...

}


// Called every frame
void UFrontierTelemetryDataComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}


namespace FrontierTelemetryDataComponentHelpers {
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

	TSharedPtr<IHttpRequest> MakeLVARequest(FString Token, FString Url) {
		// Docs for API available at: https://obsidian.ccs.ornl.gov/lva/api/docs
		FString ApiBase = TEXT("https://obsidian.ccs.ornl.gov/lva/api/v1");
		FHttpModule& HttpModule = FHttpModule::Get();
		TSharedPtr<IHttpRequest> request = HttpModule.CreateRequest();
		request->SetVerb(TEXT("GET"));
		request->SetHeader(TEXT("Authorization"), TEXT("Bearer ") + Token);
		request->SetURL(ApiBase + Url);
		return request;
	}
}


void UFrontierTelemetryDataComponent::PropagateAvailable(AFrontier* Cluster) {
	// Find latest enetry in queue that had data in the QueryCache
	int64 LatestAvailableIndex = -1;
	for (int32 Index = this->TimestampQueue.Num() - 1; Index >= 0; --Index) {
		if (this->QueryCache.Contains(this->TimestampQueue[Index])) {
			LatestAvailableIndex = Index;
			break;
		}
	}

	// If we found available data, remove that timestamp and all before from the queue and propogate the latest one
	if (LatestAvailableIndex >= 0) {
		int64 LastAvailableTimestamp = this->TimestampQueue[LatestAvailableIndex];
		FAClusterStruct LatestAvailableData = this->QueryCache[LastAvailableTimestamp];
		this->TimestampQueue.RemoveAt(0, LatestAvailableIndex + 1);

		FString PrettyTimestamp = FDateTime::FromUnixTimestamp(LastAvailableTimestamp).ToFormattedString(TEXT("%Y-%m-%dT%H:%M:%S"));
		GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Yellow, FString::Printf(TEXT("Showing data for %s"), *PrettyTimestamp));
		Cluster->Propagate_Json(LatestAvailableData);
	}
}


void UFrontierTelemetryDataComponent::CacheRequests(int64 QueryTimestamp, TSharedPtr<FJsonObject> Data, bool& bOutSuccess, FString& OutInfoMessage) {
	GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, FString::Printf(TEXT("CDU %s"), *Data->GetObjectField("cdu")->GetStringField("start")));
	GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, FString::Printf(TEXT("Chassis %s"), *Data->GetObjectField("chassis")->GetStringField("start")));
	GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, FString::Printf(TEXT("Node %s"), *Data->GetObjectField("node")->GetStringField("start")));
	this->QueryCache.Empty();

	for (int64 Offset = 0; Offset < this->QuerySize; Offset += this->QueryGranularity) {
		this->QueryCache.Add(QueryTimestamp + Offset, FAClusterStruct());
	}

	bOutSuccess = true;
	OutInfoMessage = "Success";

	//FString FullDataPath = FPaths::Combine(FPaths::ProjectDir(), this->DataPath);
	//// Absolute path probably isn't necessary but makes the path easier to read
	//FullDataPath = IFileManager::Get().ConvertToAbsolutePathForExternalAppForRead(*FullDataPath);

	//int64 FileTimestamp = Timestamp - (Timestamp % (5 * 60)); // floor timestamp to 5 minutes
	//FString FileName = FDateTime::FromUnixTimestamp(FileTimestamp).ToFormattedString(TEXT("%Y%m%dT%H%M%S")) + ".json";
	//FString PrettyTimestamp = FDateTime::FromUnixTimestamp(Timestamp).ToFormattedString(TEXT("%Y-%m-%dT%H:%M:%S"));

	//FAClusterStruct RetData = FAClusterStruct();

	//if (!cachedFiles.Contains(FullDataPath + "/cduts/" + FileName)) {
	//	cachedFiles.Empty(); // clear the cache
	//	GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Yellow, FString::Printf(TEXT("Loading data files %s/*/%s"), *FullDataPath, *FileName));
	//}
	//GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Yellow, FString::Printf(TEXT("Loading timestamp %s"), *PrettyTimestamp));

	//TSharedPtr<FJsonObject> CDUData = ReadFile(FullDataPath + "/cduts/" + FileName, bSuccess, InfoMessage);
	//if (!bSuccess) {
	//	GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, InfoMessage);
	//	return;
	//}
	//auto CDUTimestamps = CDUData->GetArrayField("timestamp");
	//auto CDUXnames = CDUData->GetArrayField("xname");
	//auto CDURows = CDUData->GetArrayField("row");
	//auto CDUCols = CDUData->GetArrayField("col");
	//auto CDUPowers = CDUData->GetArrayField("power");

	//for (int32 i = 0; i < CDUTimestamps.Num(); i++) {
	//	if (Timestamp == CDUTimestamps[i]->AsNumber()) { // Timestamp should be floored to 15 seconds to match data
	//		int32 RowI = CDURows[i]->AsNumber(), ColI = CDUCols[i]->AsNumber();
	//		if (!IsValidCDUIndex(RowI, ColI)) {
	//			bSuccess = false;
	//			InfoMessage = FString::Printf(TEXT("Invalid index %d %d"), RowI, ColI);
	//			GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, InfoMessage);
	//			return;
	//		};
	//		FACabinetStruct* Cabinet = RetData.GetRow(RowI - 20)->GetCDUCabinet(CDUCabinetIndexes[ColI]);
	//		Cabinet->power = CDUPowers[i]->AsNumber();
	//	}
	//}

	//TSharedPtr<FJsonObject> ChassisData = ReadFile(FullDataPath + "/chassists/" + FileName, bSuccess, InfoMessage);
	//if (!bSuccess) {
	//	GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, InfoMessage);
	//	return;
	//}
	//auto ChassisTimestamps = ChassisData->GetArrayField("timestamp");
	//auto ChassisXnames = ChassisData->GetArrayField("xname");
	//auto ChassisRows = ChassisData->GetArrayField("row");
	//auto ChassisCols = ChassisData->GetArrayField("col");
	//auto ChassisChassis = ChassisData->GetArrayField("chassis");
	//auto ChassisRect0Powers = ChassisData->GetArrayField("rectifier_0_power");
	//auto ChassisRect1Powers = ChassisData->GetArrayField("rectifier_1_power");
	//auto ChassisRect2Powers = ChassisData->GetArrayField("rectifier_2_power");
	//auto ChassisRect3Powers = ChassisData->GetArrayField("rectifier_3_power");

	//for (int32 i = 0; i < ChassisTimestamps.Num(); i++) {
	//	if (Timestamp == ChassisTimestamps[i]->AsNumber()) { // Timestamp should be floored to 15 seconds to match data
	//		int32 RowI = ChassisRows[i]->AsNumber(), ColI = ChassisCols[i]->AsNumber(), ChassiI = ChassisChassis[i]->AsNumber();
	//		if (!IsValidComputeIndex(RowI, ColI, ChassiI, 0, 0)) {
	//			bSuccess = false;
	//			InfoMessage = FString::Printf(TEXT("Invalid index %d %d %d"), RowI, ColI, ChassiI);
	//			GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, InfoMessage);
	//			return;
	//		};
	//		auto Chassi = RetData.GetRow(RowI - 20)->GetComputeRackCabinet(ComputeRackCabinetIndexes[ColI])->GetChassi(ChassiI);
	//		Chassi->GetRectifier(0)->power = ChassisRect0Powers[i]->AsNumber();
	//		Chassi->GetRectifier(1)->power = ChassisRect1Powers[i]->AsNumber();
	//		Chassi->GetRectifier(2)->power = ChassisRect2Powers[i]->AsNumber();
	//		Chassi->GetRectifier(3)->power = ChassisRect3Powers[i]->AsNumber();
	//	}
	//}

	//TSharedPtr<FJsonObject> NodeData = ReadFile(FullDataPath + "/nodets/" + FileName, bSuccess, InfoMessage);
	//if (!bSuccess) {
	//	GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, InfoMessage);
	//	return;
	//}
	//auto NodeTimestamps = NodeData->GetArrayField("timestamp");
	//auto NodeXnames = NodeData->GetArrayField("xname");
	//auto NodeRows = NodeData->GetArrayField("row");
	//auto NodeCols = NodeData->GetArrayField("col");
	//auto NodeChassis = NodeData->GetArrayField("chassis");
	//auto NodeBlades = NodeData->GetArrayField("blade");
	//auto NodeNodes = NodeData->GetArrayField("node");
	//auto NodeAllocationIds = NodeData->GetArrayField("allocation_id");
	//auto NodeGPU0Powers = NodeData->GetArrayField("gpu_0_power");
	//auto NodeGPU1Powers = NodeData->GetArrayField("gpu_1_power");
	//auto NodeGPU2Powers = NodeData->GetArrayField("gpu_2_power");
	//auto NodeGPU3Powers = NodeData->GetArrayField("gpu_3_power");

	//for (int32 i = 0; i < NodeTimestamps.Num(); i++) {
	//	if (Timestamp == NodeTimestamps[i]->AsNumber()) { // Timestamp should be floored to 15 seconds to match data
	//		int32 RowI = NodeRows[i]->AsNumber(), ColI = NodeCols[i]->AsNumber(), ChassiI = NodeChassis[i]->AsNumber(), BladeI = NodeBlades[i]->AsNumber(), NodeI = NodeNodes[i]->AsNumber();
	//		if (!IsValidComputeIndex(RowI, ColI, ChassiI, BladeI, NodeI)) {
	//			bSuccess = false;
	//			InfoMessage = FString::Printf(TEXT("Invalid index %d %d %d %d %d"), RowI, ColI, ChassiI, BladeI, NodeI);
	//			GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, InfoMessage);
	//			return;
	//		};

	//		auto Node = RetData.GetRow(RowI - 20)->GetComputeRackCabinet(ComputeRackCabinetIndexes[ColI])->GetChassi(ChassiI)->GetBlade(BladeI)->GetNode(NodeI);
	//		Node->GetGPU(0)->power = NodeGPU0Powers[i]->AsNumber();
	//		Node->GetGPU(1)->power = NodeGPU1Powers[i]->AsNumber();
	//		Node->GetGPU(2)->power = NodeGPU2Powers[i]->AsNumber();
	//		Node->GetGPU(3)->power = NodeGPU3Powers[i]->AsNumber();
	//	}
	//}

	//bSuccess = true;
}


void UFrontierTelemetryDataComponent::GetData(AFrontier* Cluster, int64 Timestamp) {
	using namespace FrontierTelemetryDataComponentHelpers;
	bool bSuccess;
	FString InfoMessage;

	FString Token = UBlueprintInterfaceLibrary::ReadStringFromFile(UBlueprintInterfaceLibrary::ResolvePath(this->TokenPath), bSuccess, InfoMessage);
	if (!bSuccess) {
		GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, InfoMessage);
		return;
	}

	this->TimestampQueue.Add(Timestamp);
	int64 QueryTimestamp = Timestamp - (Timestamp % this->QuerySize); // floor timestamp

	if (this->QueryCache.Contains(Timestamp)) {
		// Will find and propogate the newly added Timestamp in TimestampQueue immediately
		this->PropagateAvailable(Cluster);
	} else if (this->CurrentRequestTimestamp != QueryTimestamp) { // A request for this timestamp isn't already running
		// Cancel any existing requests
		for (auto& Request : this->pRequests) {
			Request->CancelRequest();
		}
		// This will already be empty as CancelRequests seems to trigger OnProcessRequestComplete immediately which removes request from the list.
		this->pRequests.Empty();
		this->CurrentRequestTimestamp = QueryTimestamp;

		// We will collect the results of the 3 queries in here, and then trigger propagate when they are all ready
		TSharedPtr<FJsonObject> Responses = MakeShareable(new FJsonObject());

		auto HandleResponse = [this, Cluster, QueryTimestamp, Responses](FString Key, FHttpRequestPtr pRequest, FHttpResponsePtr pResponse, bool bConnectedSuccessfully) mutable {
			bool bSuccess;
			FString InfoMessage;
			TSharedPtr<FJsonObject> ResponseObject;
			this->pRequests.Remove(pRequest); // Remove the request now that it's complete

			if (bConnectedSuccessfully) {
				auto ResponseCode = pResponse->GetResponseCode();
				FString ResponseContent = pResponse->GetContentAsString();
				bool bParseable = FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(ResponseContent), ResponseObject);

				if (200 <= ResponseCode && ResponseCode < 300 && bParseable) {
					bSuccess = true;
				} else {
					bSuccess = false;
					if (bParseable && ResponseObject->HasField("message")) {
						InfoMessage = FString::Printf(TEXT("Request failed: %s"), *ResponseObject->GetStringField("message"));
					} else {
						InfoMessage = FString::Printf(TEXT("Request failed: %s"), *ResponseContent);
					}
				}
			} else {
				bSuccess = false;
				InfoMessage = TEXT("Request Failed");
			}

			if (bSuccess) {
				Responses->SetObjectField(Key, ResponseObject);
			} else {
				GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, InfoMessage);
				Responses->SetObjectField(Key, nullptr);
			}

			// Check if all three requests have finished, if so cache and propagate the data
			if (Responses->HasField("cdu") && Responses->HasField("chassis") && Responses->HasField("node")) {
				this->CurrentRequestTimestamp = 0;
				this->CacheRequests(QueryTimestamp, Responses, bSuccess, InfoMessage);
				if (bSuccess) {
					this->PropagateAvailable(Cluster);
				} else {
					GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, InfoMessage);
				}
			}
		};

		FString Fields = TEXT("pos,ac_input_power");
		auto request = MakeLVARequest(Token, FString::Printf(
			TEXT("/frontier/hpc-system/cdu/compact?fields=%s&start=%d&end=%d&granularity=PT%dS"),
			*Fields, QueryTimestamp, QueryTimestamp + this->QueryGranularity, this->QueryGranularity
		));
		// requests are async, callback executes when complete
		request->OnProcessRequestComplete().BindLambda([HandleResponse](FHttpRequestPtr pRequest, FHttpResponsePtr pResponse, bool bConnectedSuccessfully) mutable {
			HandleResponse("cdu", pRequest, pResponse, bConnectedSuccessfully);
		});
		request->ProcessRequest();
		this->pRequests.Add(request);

		Fields = TEXT("pos,rectifier0_input_power,rectifier1_input_power,rectifier2_input_power,rectifier3_input_power");
		request = MakeLVARequest(Token, FString::Printf(
			TEXT("/frontier/hpc-system/chassis/compact?fields=%s&start=%d&end=%d&granularity=PT%dS"),
			*Fields, QueryTimestamp, QueryTimestamp + this->QueryGranularity, this->QueryGranularity
		));
		request->OnProcessRequestComplete().BindLambda([HandleResponse](FHttpRequestPtr pRequest, FHttpResponsePtr pResponse, bool bConnectedSuccessfully) mutable {
			HandleResponse("chassis", pRequest, pResponse, bConnectedSuccessfully);
		});
		request->ProcessRequest();
		this->pRequests.Add(request);

		Fields = TEXT("pos,allocation_id,cpu0_power,gpu0_power,gpu1_power,gpu2_power,gpu3_power,node_power,ram_power");
		request = MakeLVARequest(Token, FString::Printf(
			TEXT("/frontier/hpc-system/nodes/compact?fields=%s&start=%d&end=%d&granularity=PT%dS"),
			*Fields, QueryTimestamp, QueryTimestamp + this->QueryGranularity, this->QueryGranularity
		));
		request->OnProcessRequestComplete().BindLambda([HandleResponse](FHttpRequestPtr pRequest, FHttpResponsePtr pResponse, bool bConnectedSuccessfully) mutable {
			HandleResponse("node", pRequest, pResponse, bConnectedSuccessfully);
		});
		request->ProcessRequest();
		this->pRequests.Add(request);
	}
	// else a request for the timestamp is already running, so just wait for it to finish
}
