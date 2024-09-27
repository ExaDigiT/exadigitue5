// Fill out your copyright notice in the Description page of Project Settings.


#include "FrontierTelemetryDataComponent.h"
#include "EnvUtils.h"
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

	// Load environment variables
	FString EnvFilePath = FPaths::ProjectDir() / TEXT(".env");
	LoadEnvFile(EnvFilePath);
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
			0 <= Row && Row <= 6 &&
			0 <= Col && Col <= 11 &&
			FrontierTelemetryDataComponentHelpers::CDUCabinetIndexes.Contains(Col)
			);
	}

	bool IsValidComputeIndex(int32 Row, int32 Col, int32 Chassis, int32 Blade, int32 Node) {
		return (
			0 <= Row && Row <= 6 &&
			0 <= Col && Col <= 11 &&
			0 <= Chassis && Chassis <= 7 &&
			0 <= Blade && Blade <= 7 &&
			0 <= Node && Node <= 1
		);
	}

	TSharedPtr<IHttpRequest> MakeLVARequest(FString Token, FString Url) {
		// Docs for API available at: APIURL
		FString ApiBase = GetEnvVariable(TEXT("TELEMETRY_URL"));
		FHttpModule& HttpModule = FHttpModule::Get();
		TSharedPtr<IHttpRequest> request = HttpModule.CreateRequest();
		request->SetVerb(TEXT("GET"));
		request->SetHeader(TEXT("Authorization"), TEXT("Bearer ") + Token);
		request->SetURL(ApiBase + Url);
		GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Yellow, FString::Printf(TEXT("Query: %s"), *(ApiBase + Url)));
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
	using namespace FrontierTelemetryDataComponentHelpers;
	bOutSuccess = true;
	OutInfoMessage = "Success";

	// Clear the cache. Just keep one query in cache for now, later we may keep more or have it optimistically start querying ahead.
	this->QueryCache.Empty();

	int32 CDUIndex = 0;
	int32 ChassisIndex = 0;
	int32 NodeIndex = 0;
	for (int64 Timestamp = QueryTimestamp; Timestamp < QueryTimestamp + this->QuerySize; Timestamp += this->QueryGranularity) {
		FString PrettyTimestamp = FDateTime::FromUnixTimestamp(Timestamp).ToFormattedString(TEXT("%Y-%m-%dT%H:%M:%S"));
		FAClusterStruct ParsedData = FAClusterStruct();

		auto CDUData = Data->GetObjectField("cdu");
		if (CDUData != nullptr) {
			auto CDUTimestamps = CDUData->GetArrayField("timestamp");
			auto CDURows = CDUData->GetArrayField("row");
			auto CDUCols = CDUData->GetArrayField("col");

			if (CDUIndex < CDUTimestamps.Num()) {
				FDateTime ParsedDate;
				bOutSuccess = FDateTime::ParseIso8601(*CDUTimestamps[CDUIndex]->AsString(), ParsedDate);
				if (!bOutSuccess) {
					OutInfoMessage = FString::Printf(TEXT("Invalid date %s"), *CDUTimestamps[CDUIndex]->AsString());
					return;
				}

				if (ParsedDate.ToUnixTimestamp() == Timestamp) {
					auto CDUPowers = CDUData->GetObjectField("data")->GetArrayField("ac_input_power")[CDUIndex]->AsArray();
					for (int32 i = 0; i < CDURows.Num(); i++) {
						int32 RowI = CDURows[i]->AsNumber(), ColI = CDUCols[i]->AsNumber();
						if (!IsValidCDUIndex(RowI, ColI)) {
							bOutSuccess = false;
							OutInfoMessage = FString::Printf(TEXT("Invalid CDU index %d %d"), RowI, ColI);
							return;
						}
						FACabinetStruct* Cabinet = ParsedData.GetRow(RowI)->GetCDUCabinet(FrontierTelemetryDataComponentHelpers::CDUCabinetIndexes[ColI]);
						Cabinet->power = CDUPowers[i]->AsNumber();
					}
					CDUIndex += 1;
				}
				// Its possible to have "missing" timestamps, and if so we'll just return empty data for them
			}
		}

		auto ChassisData = Data->GetObjectField("chassis");
		if (ChassisData != nullptr) {
			auto ChassisTimestamps = ChassisData->GetArrayField("timestamp");
			auto ChassisRows = ChassisData->GetArrayField("row");
			auto ChassisCols = ChassisData->GetArrayField("col");
			auto ChassisChassis = ChassisData->GetArrayField("chassis");

			if (ChassisIndex < ChassisTimestamps.Num()) {
				FDateTime ParsedDate;
				bOutSuccess = FDateTime::ParseIso8601(*ChassisTimestamps[ChassisIndex]->AsString(), ParsedDate);
				if (!bOutSuccess) {
					OutInfoMessage = FString::Printf(TEXT("Invalid date %s"), *ChassisTimestamps[ChassisIndex]->AsString());
					return;
				}

				if (ParsedDate.ToUnixTimestamp() == Timestamp) {
					auto ChassisRect0Powers = ChassisData->GetObjectField("data")->GetArrayField("rectifier0_input_power")[ChassisIndex]->AsArray();
					auto ChassisRect1Powers = ChassisData->GetObjectField("data")->GetArrayField("rectifier1_input_power")[ChassisIndex]->AsArray();
					auto ChassisRect2Powers = ChassisData->GetObjectField("data")->GetArrayField("rectifier2_input_power")[ChassisIndex]->AsArray();
					auto ChassisRect3Powers = ChassisData->GetObjectField("data")->GetArrayField("rectifier3_input_power")[ChassisIndex]->AsArray();
					for (int32 i = 0; i < ChassisRows.Num(); i++) {
						int32 RowI = ChassisRows[i]->AsNumber(), ColI = ChassisCols[i]->AsNumber(), ChassiI = ChassisChassis[i]->AsNumber();
						if (!IsValidComputeIndex(RowI, ColI, ChassiI, 0, 0)) {
							bOutSuccess = false;
							OutInfoMessage = FString::Printf(TEXT("Invalid chassis index %d %d %d"), RowI, ColI, ChassiI);
							return;
						}
						auto Chassis = ParsedData.GetRow(RowI)->GetComputeRackCabinet(FrontierTelemetryDataComponentHelpers::ComputeRackCabinetIndexes[ColI])->GetChassi(ChassiI);
						Chassis->GetRectifier(0)->power = ChassisRect0Powers[i]->AsNumber();
						Chassis->GetRectifier(1)->power = ChassisRect1Powers[i]->AsNumber();
						Chassis->GetRectifier(2)->power = ChassisRect2Powers[i]->AsNumber();
						Chassis->GetRectifier(3)->power = ChassisRect3Powers[i]->AsNumber();
					}
					ChassisIndex += 1;
				}
			}
		}

		auto NodeData = Data->GetObjectField("node");
		if (NodeData != nullptr) {
			auto NodeTimestamps = NodeData->GetArrayField("timestamp");
			auto NodeRows = NodeData->GetArrayField("row");
			auto NodeCols = NodeData->GetArrayField("col");
			auto NodeChassis = NodeData->GetArrayField("chassis");
			auto NodeBlades = NodeData->GetArrayField("blade");
			auto NodeNodes = NodeData->GetArrayField("node");

			if (NodeIndex < NodeTimestamps.Num()) {
				FDateTime ParsedDate;
				bOutSuccess = FDateTime::ParseIso8601(*NodeTimestamps[NodeIndex]->AsString(), ParsedDate);
				if (!bOutSuccess) {
					OutInfoMessage = FString::Printf(TEXT("Invalid date %s"), *NodeTimestamps[NodeIndex]->AsString());
					return;
				}

				if (ParsedDate.ToUnixTimestamp() == Timestamp) {
					// We can get a lot more columns, such as tempature, cpu metrics, ram metrics, or the allocation_id.
					auto NodeGPU0Powers = NodeData->GetObjectField("data")->GetArrayField("gpu0_power")[NodeIndex]->AsArray();
					auto NodeGPU1Powers = NodeData->GetObjectField("data")->GetArrayField("gpu1_power")[NodeIndex]->AsArray();
					auto NodeGPU2Powers = NodeData->GetObjectField("data")->GetArrayField("gpu2_power")[NodeIndex]->AsArray();
					auto NodeGPU3Powers = NodeData->GetObjectField("data")->GetArrayField("gpu3_power")[NodeIndex]->AsArray();
					for (int32 i = 0; i < NodeRows.Num(); i++) {
						int32 RowI = NodeRows[i]->AsNumber(), ColI = NodeCols[i]->AsNumber(), ChassiI = NodeChassis[i]->AsNumber(), BladeI = NodeBlades[i]->AsNumber(), NodeI = NodeNodes[i]->AsNumber();
						if (!IsValidComputeIndex(RowI, ColI, ChassiI, BladeI, NodeI)) {
							bOutSuccess = false;
							OutInfoMessage = FString::Printf(TEXT("Invalid node index %d %d %d %d %d"), RowI, ColI, ChassiI, BladeI, NodeI);
							return;
						}
						auto Node = ParsedData.GetRow(RowI)->GetComputeRackCabinet(FrontierTelemetryDataComponentHelpers::ComputeRackCabinetIndexes[ColI])->GetChassi(ChassiI)->GetBlade(BladeI)->GetNode(NodeI);
						Node->GetGPU(0)->power = NodeGPU0Powers[i]->AsNumber();
						Node->GetGPU(1)->power = NodeGPU1Powers[i]->AsNumber();
						Node->GetGPU(2)->power = NodeGPU2Powers[i]->AsNumber();
						Node->GetGPU(3)->power = NodeGPU3Powers[i]->AsNumber();
					}
					NodeIndex += 1;
				}
			}
		}

		this->QueryCache.Add(Timestamp, ParsedData);
	}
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
	FString PrettyQueryTimestamp = FDateTime::FromUnixTimestamp(QueryTimestamp).ToFormattedString(TEXT("%Y-%m-%dT%H:%M:%S"));
	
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

		auto HandleResponse = [this, Cluster, QueryTimestamp, PrettyQueryTimestamp, Responses](FString Key, FHttpRequestPtr pRequest, FHttpResponsePtr pResponse, bool bConnectedSuccessfully) mutable {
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

				GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Yellow, FString::Printf(TEXT("Got data for %s"), *PrettyQueryTimestamp));
				this->CacheRequests(QueryTimestamp, Responses, bSuccess, InfoMessage);
				GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Yellow, FString::Printf(TEXT("Finished parsing %s"), *PrettyQueryTimestamp));

				if (bSuccess) {
					this->PropagateAvailable(Cluster);
				} else {
					GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, InfoMessage);
				}
			}
			};

		GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Yellow, FString::Printf(TEXT("Querying data for %s"), *PrettyQueryTimestamp));


		FString Fields = TEXT("pos,ac_input_power");
		auto request = MakeLVARequest(Token, FString::Printf(
			TEXT("/frontier/hpc-system/cdu/compact?fields=%s&start=%d&end=%d&granularity=PT%dS"),
			*Fields, QueryTimestamp, QueryTimestamp + this->QuerySize, this->QueryGranularity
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
			*Fields, QueryTimestamp, QueryTimestamp + this->QuerySize, this->QueryGranularity
		));
		request->OnProcessRequestComplete().BindLambda([HandleResponse](FHttpRequestPtr pRequest, FHttpResponsePtr pResponse, bool bConnectedSuccessfully) mutable {
			HandleResponse("chassis", pRequest, pResponse, bConnectedSuccessfully);
			});
		request->ProcessRequest();
		this->pRequests.Add(request);

		Fields = TEXT("pos,gpu0_power,gpu1_power,gpu2_power,gpu3_power");
		request = MakeLVARequest(Token, FString::Printf(
			TEXT("/frontier/hpc-system/nodes/compact?fields=%s&start=%d&end=%d&granularity=PT%dS"),
			*Fields, QueryTimestamp, QueryTimestamp + this->QuerySize, this->QueryGranularity
		));
		request->OnProcessRequestComplete().BindLambda([HandleResponse](FHttpRequestPtr pRequest, FHttpResponsePtr pResponse, bool bConnectedSuccessfully) mutable {
			HandleResponse("node", pRequest, pResponse, bConnectedSuccessfully);
			});
		request->ProcessRequest();
		this->pRequests.Add(request);
	}
	// else a request for the timestamp is already running, so just wait for it to finish
}

void UFrontierTelemetryDataComponent::RowCabChasBladNodeFromXname(TTuple<int, int, int, int, int>* indexset, const FString xname) {
	//TCHAR chararray = xname.GetCharArray();
	int row, rack, chassi, blade, node;
	FString Left, Right;

	//xSRAAcCsBbN
	// xS is system
	//  R is Row,
	//xS___c_s_b_ system
	//xname.Split(TEXT("x2"), &Left, &Right);
	Left = xname.LeftChop(xname.Len() - 2);
	Right = xname.RightChop(2);
	//Do nothing

	//xSRAAcCsBbN
	//  R__c_s_b_ row
	Left = Right.LeftChop(Right.Len() - 1);
	Right = Right.RightChop(1);
	row = UKismetStringLibrary::Conv_StringToInt(Left);
	
	//xSRAAcCsBbN
	//   AAc_s_b_ rack
	Left = Right.LeftChop(Right.Len() - 2);
	Right = Right.RightChop(2+1);  // two digits + c

	rack = UKismetStringLibrary::Conv_StringToInt(Left);
	rack = FrontierTelemetryDataComponentHelpers::ComputeRackCabinetIndexes[rack]; // convert to actual rack
	
	//xSRAAcCsBbN
	//      Cs_b_ chassi
	Left = Right.LeftChop(Right.Len() - 1);
	Right = Right.RightChop(1 + 1);  // one digit + s
	chassi = UKismetStringLibrary::Conv_StringToInt(Left);  // HPE nomenclature is Shelf?

	//xSRAAcCsBbN
	//        Bb_ blade	
	Left = Right.LeftChop(Right.Len() - 1);
	Right = Right.RightChop(1 + 1);  // one digit + b
	blade = UKismetStringLibrary::Conv_StringToInt(Left);

	//xSRAAcCsBbN
	//          N node
	Left = Right.LeftChop(Right.Len() - 1);
	// Right should be empty now.
	node = UKismetStringLibrary::Conv_StringToInt(Left);
	
    // populate indexset:
	indexset->Get<0>() = row;
	indexset->Get<1>() = rack;
	indexset->Get<2>() = chassi;
	indexset->Get<3>() = blade;
	indexset->Get<4>() = node;
}

void UFrontierTelemetryDataComponent::PopulateClusterStructfromXnameArray(FAClusterStruct* ClusterStruct,const TArray<TSharedPtr<FJsonValue>>* XnameArray, const int allocId) {
	using namespace FrontierTelemetryDataComponentHelpers;
	for (const auto& xname : *XnameArray) {
		//UE_LOG(LogTemp, Log, TEXT("xname: %s"), *xname->AsString());
		auto indexset = TTuple<int, int, int, int, int>(0,0,0,0,0);
		RowCabChasBladNodeFromXname(&indexset,*xname->AsString());
		ClusterStruct
			->GetRow(indexset.Get<0>())
			->GetComputeRackCabinet(indexset.Get<1>())
			->GetChassi(indexset.Get<2>())
			->GetBlade(indexset.Get<3>())
			->GetNode(indexset.Get<4>())->jobID = allocId;
	}
}
void UFrontierTelemetryDataComponent::PropagateClusterStruct(AFrontier* Cluster, FAClusterStruct* ClusterStruct) {
	Cluster->Propagate_Json(*ClusterStruct);
}

void UFrontierTelemetryDataComponent::GetJobData(AFrontier* Cluster, int64 Timestamp) {
	using namespace FrontierTelemetryDataComponentHelpers;
	bool bSuccess;
	FString InfoMessage;
	static TMap<FString, int> AllocIdMap; // There most likely is a better way to do this!
	static int unique_id = 0;

	FString Token = UBlueprintInterfaceLibrary::ReadStringFromFile(UBlueprintInterfaceLibrary::ResolvePath(this->TokenPath), bSuccess, InfoMessage);
	if (!bSuccess) {
		GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, InfoMessage);
		return;
	}

	this->TimestampQueue.Add(Timestamp); // See GetData Function for Caching // not yet implemented here!
	int64 QueryTimestamp = Timestamp - (Timestamp % this->QuerySize); // floor timestamp
	FString PrettyQueryTimestamp = FDateTime::FromUnixTimestamp(QueryTimestamp).ToFormattedString(TEXT("%Y-%m-%dT%H:%M:%S"));

	//Not Caching Job Data, as this is no requested with the normal power data.
	/*if (this->QueryCache.Contains(Timestamp)) {
		// Will find and propogate the newly added Timestamp in TimestampQueue immediately
		this->PropagateAvailableJobData(Cluster);
	}
	else*/ if (true){ // Caching for this is not yet implemented, TODO!
		// Cancel any existing requests
		for (auto& Request : this->pRequests) {
			Request->CancelRequest();
		}
		// This will already be empty as CancelRequests seems to trigger OnProcessRequestComplete immediately which removes request from the list.
		this->pRequests.Empty();
		this->CurrentRequestTimestamp = QueryTimestamp;

		// We will collect the results of the 3 queries in here, and then trigger propagate when they are all ready
		TSharedPtr<FJsonObject> Responses = MakeShareable(new FJsonObject());
		//GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Yellow, FString::Printf(TEXT("Querying data for %s"), *PrettyQueryTimestamp));

		FString Fields = TEXT("allocation_id,xnames");
		auto Request = MakeLVARequest(Token, FString::Printf(
			TEXT("/frontier/jobs/list?fields=%s&start=%d&end=%d"),
			*Fields, QueryTimestamp, QueryTimestamp + this->QuerySize//, this->QueryGranularity
		));

		Request->OnProcessRequestComplete().BindLambda([this, Cluster](FHttpRequestPtr Request, FHttpResponsePtr Response, bool bWasSuccessful)
			{
				if (!bWasSuccessful || !Response.IsValid())
				{
					GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, TEXT("Failed to get simulation list"));
					UE_LOG(LogTemp, Error, TEXT("Request was unsuccessful or response is invalid"));
					return;
				}
				int32 ResponseCode = Response->GetResponseCode();
				FString ResponseContent = Response->GetContentAsString();

				TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(ResponseContent);

				// Define a JSON object
				TSharedPtr<FJsonObject> ResponseObject;
				if (FJsonSerializer::Deserialize(Reader, ResponseObject) && ResponseObject.IsValid())
				{
					switch (ResponseCode)
					{
					case 200:
						//UE_LOG(LogTemp, Log, TEXT("Job List: %s"), *ResponseContent);
						GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Green, TEXT("Successfully retrieved Job list"));

						const TArray<TSharedPtr<FJsonValue>>* DataArray;
						// Handle JSON
						if (ResponseObject->TryGetArrayField("results", DataArray))
						{
							// Create array to store all simulation ids
							//TMap<FString,int> AllocIdMap;
							
							//TArray<FString> XnameArray;
							FAClusterStruct NewClusterStruct = FAClusterStruct();
							for (const auto& Value : *DataArray)
							{
								// Each element of DataArray is a Simulation object containing info like id, user, etc.
								TSharedPtr<FJsonObject> JobData = Value->AsObject();

								if (JobData != nullptr)
								{
									FString AllocIdStr = JobData->GetStringField("allocation_id");
									int* allocId = AllocIdMap.Find(AllocIdStr);
									if (allocId == nullptr) {
										// not yet in map, add and get.
										AllocIdMap.Add(AllocIdStr,++unique_id);
										allocId = AllocIdMap.Find(AllocIdStr);
										int refallocId = AllocIdMap.FindRef(AllocIdStr);
									} 
									UE_LOG(LogTemp, Log, TEXT("Job ID: %s, %d"), *AllocIdStr, allocId);
									const TArray<TSharedPtr<FJsonValue>>* XnameArray;
									if (JobData->TryGetArrayField("xnames", XnameArray)) {
										/*for (const auto& xname : *XnameArray) {
											UE_LOG(LogTemp, Log, TEXT("xname: %s"), *xname->AsString());
											
										}*/
										this->PopulateClusterStructfromXnameArray(&NewClusterStruct, XnameArray, *allocId);
										//this->Propagate(*Cluster, XnameArray);
									} else {
										continue;
									}
								}
							}
							this->PropagateClusterStruct(Cluster, &NewClusterStruct);
						}
						break;

					case 422:
						GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, TEXT("Validation error: Check the parameters"));
						break;

					default:
						GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, FString::Printf(TEXT("Unexpected error: %d"), ResponseCode));
						break;
					}
				}
				else
				{
					GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, TEXT("Failed to parse JSON response"));
				}
			});

		Request->ProcessRequest();
		this->pRequests.Add(Request);
    
	}
}