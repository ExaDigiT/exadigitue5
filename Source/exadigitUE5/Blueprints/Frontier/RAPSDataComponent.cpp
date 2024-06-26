#include "RAPSDataComponent.h"
#include "Serialization/JsonSerializer.h"
#include "Misc/FileHelper.h"
#include "Misc/DateTime.h"
#include "Misc/DefaultValueHelper.h"
#include "HttpModule.h"
#include "Interfaces/IHttpRequest.h"
#include "Interfaces/IHttpResponse.h"
#include "JsonObjectConverter.h"
#include "Frontier.h"
#include "Misc/DateTime.h"
#include "Misc/Timespan.h"
#include "Logging/LogMacros.h"
#include "CoreMinimal.h"
#include "Containers/UnrealString.h"
#include "Containers/Array.h"

// Sets default values for this component's properties
URAPSDataComponent::URAPSDataComponent()
{
    // Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
    // off to improve performance if you don't need them.
    PrimaryComponentTick.bCanEverTick = true;

    // Initialize attributes
    MinTimeBound = FDateTime::MinValue();
    MaxTimeBound = FDateTime::MinValue();
}

// Called when the game starts
void URAPSDataComponent::BeginPlay()
{
    Super::BeginPlay();
}

// Called every frame
void URAPSDataComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

    // ...
}

namespace RAPSDataComponentHelpers
{
    TSharedPtr<IHttpRequest> MakeRAPSRequest(FString Token, FString Url, FString Verb = TEXT("GET"), FString RequestBody = TEXT(""))
    {
        // Docs for API available at: https://obsidian.ccs.ornl.gov/exadigit/api/docs
        FString ApiBase = TEXT("https://obsidian.ccs.ornl.gov/exadigit/api");
        FHttpModule& HttpModule = FHttpModule::Get();
        TSharedPtr<IHttpRequest> Request = HttpModule.CreateRequest();
        Request->SetVerb(Verb);
        Request->SetHeader(TEXT("Authorization"), TEXT("Bearer ") + Token);
        Request->SetURL(ApiBase + Url);
        if (Verb == TEXT("POST") || Verb == TEXT("PUT"))
        {
            Request->SetHeader(TEXT("Content-Type"), TEXT("application/json"));
            Request->SetContentAsString(RequestBody);
        }
        GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Yellow, FString::Printf(TEXT("Query: %s %s"), *Verb, *(ApiBase + Url)));
        return Request;
    }
}

TArray<FString> URAPSDataComponent::AdjustTimeStampWindow(const FString TimeStampStart, const FString TimeStampEnd, bool forward)
{
    // Initialize DateTime objects to hold the parsed date and time
    FDateTime ParsedStartTimeStamp;
    FDateTime ParsedEndTimeStamp;
    FDateTime ParsedStartTime;
    FDateTime ParsedEndTime;

    // Parse the TimeStampStart, TimeStampEnd, StartTime, and EndTime strings into DateTime objects using ISO8601 format
    if (FDateTime::ParseIso8601(*TimeStampStart, ParsedStartTimeStamp) &&
        FDateTime::ParseIso8601(*TimeStampEnd, ParsedEndTimeStamp))
    {
        // Create a Timespan object representing 15 seconds
        FTimespan FifteenSeconds = FTimespan(0, 0, 15);

        // Declare new DateTime objects for the adjusted timestamps
        FDateTime NewStartDateTime;
        FDateTime NewEndDateTime;

        if (forward)
        {
            // Move both timestamps forward by 15 seconds
            NewStartDateTime = ParsedStartTimeStamp + FifteenSeconds;
            NewEndDateTime = ParsedEndTimeStamp + FifteenSeconds;

            // Ensure NewEndDateTime does not exceed EndTime
            if (NewEndDateTime > MaxTimeBound)
            {
                NewEndDateTime = MaxTimeBound;
                NewStartDateTime = NewEndDateTime - FifteenSeconds;
                // Log a warning message
                UE_LOG(LogTemp, Warning, TEXT("End of simulation reached, cannot step forward"));
            }
        }
        else
        {
            // Move both timestamps backward by 15 seconds
            NewStartDateTime = ParsedStartTimeStamp - FifteenSeconds;
            NewEndDateTime = ParsedEndTimeStamp - FifteenSeconds;

            // Ensure NewStartDateTime does not go below StartTime
            if (NewStartDateTime < MinTimeBound)
            {
                NewStartDateTime = MinTimeBound;
                NewEndDateTime = NewStartDateTime + FifteenSeconds;
                // Log a warning message
                UE_LOG(LogTemp, Warning, TEXT("Beginning of simulation reached, cannot step backward"));
            }
        }

        // Convert the new DateTime back to ISO8601 formatted strings
        FString ResultStart = NewStartDateTime.ToIso8601();
        FString ResultEnd = NewEndDateTime.ToIso8601();

        // Return the new timestamps as a TArray of FString
        TArray<FString> Result;
        Result.Add(ResultStart);
        Result.Add(ResultEnd);

        return Result;
    }
    else
    {
        // If parsing fails, log an error and return an empty array
        UE_LOG(LogTemp, Error, TEXT("Invalid DateTime Format for one or more inputs"));
        return TArray<FString>(); // Return an empty array to indicate failure
    }
}


TArray<FString> URAPSDataComponent::GetStartAndEnd(const int32 TimeStamp)
{
    TArray<FString> StartAndEnd;

    // Calculate the range
    FTimespan TimeRange = MaxTimeBound - MinTimeBound;
    int32 TotalSeconds = TimeRange.GetTotalSeconds();

    // Check if TimeStamp is within the range
    if (TimeStamp < 0 || TimeStamp > TotalSeconds)
    {
        // Display error message if out of range
        GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, TEXT("Timestamp is out of range"));
        return StartAndEnd; // Return an empty array
    }

    // Calculate Start time
    FDateTime StartTime = MinTimeBound + FTimespan(0, 0, TimeStamp);
    FString StartTimeIso = StartTime.ToIso8601();

    // Calculate End time (Start time + 15 seconds)
    FDateTime EndTime = StartTime + FTimespan(0, 0, 15);
    FString EndTimeIso = EndTime.ToIso8601();

    // Add to array
    StartAndEnd.Add(StartTimeIso);
    StartAndEnd.Add(EndTimeIso);

    // Log StartTimeIso and EndTimeIso to engine and console
    //GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Yellow, TEXT("Timestamp is out of range"));
    UE_LOG(LogTemp, Log, TEXT("StartTimeIso: %s"), *StartTimeIso);
    UE_LOG(LogTemp, Log, TEXT("EndTimeIso: %s"), *EndTimeIso);

    return StartAndEnd;
}

void URAPSDataComponent::RunSimulation(const FSimulationConfig& SimulationConfig)
{
    using namespace RAPSDataComponentHelpers;
    bool bSuccess;
    FString InfoMessage;

    FString Token = UBlueprintInterfaceLibrary::ReadStringFromFile(UBlueprintInterfaceLibrary::ResolvePath(this->TokenPath), bSuccess, InfoMessage);
    if (!bSuccess)
    {
        GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, InfoMessage);
        return;
    }

    // Serialize SimulationConfig to JSON
    FString RequestBody;
    if (!FJsonObjectConverter::UStructToJsonObjectString(SimulationConfig, RequestBody))
    {
        UE_LOG(LogTemp, Error, TEXT("Failed to serialize SimulationConfig to JSON"));
        return;
    }

    // Create and process the HTTP request
    TSharedPtr<IHttpRequest> Request = MakeRAPSRequest(Token, TEXT("/frontier/simulation/run"), TEXT("POST"), RequestBody);
    Request->OnProcessRequestComplete().BindUObject(this, &URAPSDataComponent::OnRunSimulationResponse);
    Request->ProcessRequest();
}

void URAPSDataComponent::OnRunSimulationResponse(FHttpRequestPtr Request, FHttpResponsePtr Response, bool bWasSuccessful)
{
    if (!bWasSuccessful || !Response.IsValid())
    {
        UE_LOG(LogTemp, Error, TEXT("Failed to run simulation"));
        return;
    }

    int32 ResponseCode = Response->GetResponseCode();
    FString ResponseContent = Response->GetContentAsString();

    switch (ResponseCode)
    {
    case 200:
        UE_LOG(LogTemp, Log, TEXT("Simulation Ran Successfully: %s"), *ResponseContent);
        // Handle the successful response here
        break;

    case 422:
        UE_LOG(LogTemp, Error, TEXT("Status Code 422: %s"), *ResponseContent);
        break;

    default:
        UE_LOG(LogTemp, Error, TEXT("Unexpected error: %d"), ResponseCode);
        break;
    }
}

void URAPSDataComponent::GetSimulationList(const TArray<FString>& Fields = TArray<FString>(), const int32 Limit = -1, const int32 Offset = -1)
{
    using namespace RAPSDataComponentHelpers;
    bool bSuccess;
    FString InfoMessage;

    FString Token = UBlueprintInterfaceLibrary::ReadStringFromFile(UBlueprintInterfaceLibrary::ResolvePath(this->TokenPath), bSuccess, InfoMessage);
    if (!bSuccess)
    {
        GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, InfoMessage);
        return;
    }

    // Start constructing the URL
    FString Url = TEXT("/frontier/simulation/list");

    // Add query parameters conditionally
    TArray<FString> QueryParams;
    if (Fields.Num() > 0)
    {
        FString FieldsStr = FString::Join(Fields, TEXT(","));
        QueryParams.Add(FString::Printf(TEXT("fields=%s"), *FieldsStr));
    }
    if (Limit >= 0)
    {
        QueryParams.Add(FString::Printf(TEXT("limit=%d"), Limit));
    }
    if (Offset >= 0)
    {
        QueryParams.Add(FString::Printf(TEXT("offset=%d"), Offset));
    }

    if (QueryParams.Num() > 0)
    {
        Url.Append(TEXT("?"));
        Url.Append(FString::Join(QueryParams, TEXT("&")));
    }

    TSharedPtr<IHttpRequest> Request = MakeRAPSRequest(Token, Url);
    Request->OnProcessRequestComplete().BindUObject(this, &URAPSDataComponent::OnGetSimulationListResponse);
    Request->ProcessRequest();
}

void URAPSDataComponent::OnGetSimulationListResponse(FHttpRequestPtr Request, FHttpResponsePtr Response, bool bWasSuccessful)
{
    if (!bWasSuccessful || !Response.IsValid())
    {
        GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, TEXT("Failed to get simulation list"));
        return;
    }

    int32 ResponseCode = Response->GetResponseCode();
    FString ResponseContent = Response->GetContentAsString();

    switch (ResponseCode)
    {
    case 200:
        UE_LOG(LogTemp, Log, TEXT("Simulation List: %s"), *ResponseContent);
        //PopulateSimulationQueueFromJson(ResponseContent);
        GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Green, TEXT("Successfully retrieved simulation list"));
        break;

    case 422:
        GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, TEXT("Validation error: Check the parameters"));
        break;

    default:
        GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, FString::Printf(TEXT("Unexpected error: %d"), ResponseCode));
        break;
    }
}

void URAPSDataComponent::GetSimulationById(const FString& SimulationId)
{
    using namespace RAPSDataComponentHelpers;
    bool bSuccess;
    FString InfoMessage;

    FString Token = UBlueprintInterfaceLibrary::ReadStringFromFile(UBlueprintInterfaceLibrary::ResolvePath(this->TokenPath), bSuccess, InfoMessage);
    if (!bSuccess)
    {
        GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, InfoMessage);
        return;
    }

    FString Url = FString::Printf(TEXT("/frontier/simulation/%s"), *SimulationId);
    TSharedPtr<IHttpRequest> Request = MakeRAPSRequest(Token, Url);
    Request->OnProcessRequestComplete().BindUObject(this, &URAPSDataComponent::OnGetSimulationByIdResponse);
    Request->ProcessRequest();
}

void URAPSDataComponent::OnGetSimulationByIdResponse(FHttpRequestPtr Request, FHttpResponsePtr Response, bool bWasSuccessful)
{
    if (!bWasSuccessful || !Response.IsValid())
    {
        GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, TEXT("Failed to get simulation by id"));
        return;
    }

    int32 ResponseCode = Response->GetResponseCode();
    FString ResponseContent = Response->GetContentAsString();

    // Declare and initialize JsonObject and Reader before the switch statement
    TSharedPtr<FJsonObject> JsonObject;
    TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(ResponseContent);

    switch (ResponseCode)
    {
    case 200:
        //UE_LOG(LogTemp, Log, TEXT("Simulation by Id: %s"), *ResponseContent);
        GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Green, TEXT("Successfully retrieved simulation"));

        // Parse the JSON response
        if (FJsonSerializer::Deserialize(Reader, JsonObject) && JsonObject.IsValid())
        {
            FString StartTimeString = JsonObject->GetStringField("start");
            FString EndTimeString = JsonObject->GetStringField("end");

            // Convert FString to FDateTime, set time bounds
            FDateTime::ParseIso8601(*StartTimeString, MinTimeBound);
            FDateTime::ParseIso8601(*EndTimeString, MaxTimeBound);

            GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Yellow, FString::Printf(TEXT("Minimum Time Bound: %s"), *StartTimeString));
            GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Yellow, FString::Printf(TEXT("Maximum Time Bound: %s"), *EndTimeString));
        }
        else
        {
            GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, TEXT("Failed to parse JSON response"));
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

void URAPSDataComponent::GetCoolingCdu(AFrontier* Cluster, const FString& SimulationId, const FString& Start, const FString& End, const TArray<FString>& Fields, const FString& Granularity, const FString& Resolution)
{
    using namespace RAPSDataComponentHelpers;
    bool bSuccess;
    FString InfoMessage;

    FString Token = UBlueprintInterfaceLibrary::ReadStringFromFile(UBlueprintInterfaceLibrary::ResolvePath(this->TokenPath), bSuccess, InfoMessage);
    if (!bSuccess)
    {
        GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, InfoMessage);
        return;
    }

    // Start constructing the URL
    FString Url = FString::Printf(TEXT("/frontier/simulation/%s/cooling/cdu"), *SimulationId);

    // Add query parameters conditionally
    TArray<FString> QueryParams;
    if (!Start.IsEmpty())
    {
        QueryParams.Add(FString::Printf(TEXT("start=%s"), *Start));
    }
    if (!End.IsEmpty())
    {
        QueryParams.Add(FString::Printf(TEXT("end=%s"), *End));
    }
    if (Fields.Num() > 0)
    {
        FString FieldsStr = FString::Join(Fields, TEXT(","));
        QueryParams.Add(FString::Printf(TEXT("fields=%s"), *FieldsStr));
    }
    if (!Granularity.IsEmpty())
    {
        QueryParams.Add(FString::Printf(TEXT("granularity=%s"), *Granularity));
    }
    if (!Resolution.IsEmpty())
    {
        QueryParams.Add(FString::Printf(TEXT("resolution=%s"), *Resolution));
    }

    if (QueryParams.Num() > 0)
    {
        Url.Append(TEXT("?"));
        Url.Append(FString::Join(QueryParams, TEXT("&")));
    }

    TSharedPtr<IHttpRequest> Request = MakeRAPSRequest(Token, Url);
    Request->OnProcessRequestComplete().BindLambda([this, Cluster](FHttpRequestPtr Request, FHttpResponsePtr Response, bool bWasSuccessful)
        {
            // Define these variables before the switch statement
            TSharedPtr<FJsonObject> JsonObject;
            TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(TEXT(""));

            if (!bWasSuccessful || !Response.IsValid())
            {
                GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, TEXT("Failed to get cooling CDU data"));
                return;
            }

            int32 ResponseCode = Response->GetResponseCode();
            FString ResponseContent = Response->GetContentAsString();

            switch (ResponseCode)
            {
            case 200:
                UE_LOG(LogTemp, Log, TEXT("Cooling Cdu: %s"), *ResponseContent);
                GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Green, TEXT("Successfully retrieved cooling CDU data"));

                // Re-assign Reader to read actual response content
                Reader = TJsonReaderFactory<>::Create(ResponseContent);

                if (FJsonSerializer::Deserialize(Reader, JsonObject) && JsonObject.IsValid())
                {
                    // Convert JSON data to FAClusterStruct
                    FAClusterStruct ClusterData;
                    if (ConvertJsonToClusterStruct(JsonObject, ClusterData))
                    {
                        // Directly use the FAClusterStruct with Propagate_Json
                        Cluster->Propagate_Json(ClusterData);
                    }
                }
                break;

            case 422:
                UE_LOG(LogTemp, Log, TEXT("422 Error: %s"), *ResponseContent);
                GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, TEXT("Validation error: Check the parameters"));
                break;

            default:
                GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, FString::Printf(TEXT("Unexpected error: %d"), ResponseCode));
                break;
            }
        });

    Request->ProcessRequest();
}

bool URAPSDataComponent::ConvertJsonToClusterStruct(TSharedPtr<FJsonObject> JsonObject, FAClusterStruct& OutClusterData)
{
    // Implement the mapping logic here based on your data structure

    const TArray<TSharedPtr<FJsonValue>>* DataArray;
    if (JsonObject->TryGetArrayField(TEXT("data"), DataArray))
    {
        for (const TSharedPtr<FJsonValue>& Value : *DataArray)
        {
            TSharedPtr<FJsonObject> DataObject = Value->AsObject();
            if (DataObject.IsValid())
            {
                int32 Row = DataObject->GetIntegerField(TEXT("row"));
                int32 Col = DataObject->GetIntegerField(TEXT("col"));

                // Map to your structs
                FARowStruct* RowStruct = OutClusterData.GetRow(Row);
                if (RowStruct)
                {
                    FACabinetStruct* CabinetStruct = RowStruct->GetCDUCabinet(Col);
                    if (CabinetStruct)
                    {
                        CabinetStruct->power = DataObject->GetNumberField(TEXT("total_power"));
                        // Map other fields as necessary
                    }
                }
            }
        }
        return true;
    }

    return false;
}

void URAPSDataComponent::GetSchedulerJobs(const FString& SimulationId, const FString& Start = TEXT(""), const FString& End = TEXT(""), const FString& TimeTravel = TEXT(""), const int32 Limit = -1, const int32 Offset = -1, const TArray<FString>& Fields = TArray<FString>())
{
    using namespace RAPSDataComponentHelpers;
    bool bSuccess;
    FString InfoMessage;

    FString Token = UBlueprintInterfaceLibrary::ReadStringFromFile(UBlueprintInterfaceLibrary::ResolvePath(this->TokenPath), bSuccess, InfoMessage);
    if (!bSuccess)
    {
        GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, InfoMessage);
        return;
    }

    // Start constructing the URL
    FString Url = FString::Printf(TEXT("/frontier/simulation/%s/scheduler/jobs"), *SimulationId);

    // Add query parameters conditionally
    TArray<FString> QueryParams;
    if (!Start.IsEmpty())
    {
        QueryParams.Add(FString::Printf(TEXT("start=%s"), *Start));
    }
    if (!End.IsEmpty())
    {
        QueryParams.Add(FString::Printf(TEXT("end=%s"), *End));
    }
    if (!TimeTravel.IsEmpty())
    {
        QueryParams.Add(FString::Printf(TEXT("time_travel=%s"), *TimeTravel));
    }
    if (Limit >= 0)
    {
        QueryParams.Add(FString::Printf(TEXT("limit=%d"), Limit));
    }
    if (Offset >= 0)
    {
        QueryParams.Add(FString::Printf(TEXT("offset=%d"), Offset));
    }
    if (Fields.Num() > 0)
    {
        FString FieldsStr = FString::Join(Fields, TEXT(","));
        QueryParams.Add(FString::Printf(TEXT("fields=%s"), *FieldsStr));
    }

    if (QueryParams.Num() > 0)
    {
        Url.Append(TEXT("?"));
        Url.Append(FString::Join(QueryParams, TEXT("&")));
    }

    TSharedPtr<IHttpRequest> Request = MakeRAPSRequest(Token, Url);
    Request->OnProcessRequestComplete().BindUObject(this, &URAPSDataComponent::OnGetSchedulerJobsResponse);
    Request->ProcessRequest();
}

void URAPSDataComponent::OnGetSchedulerJobsResponse(FHttpRequestPtr Request, FHttpResponsePtr Response, bool bWasSuccessful)
{
    if (!bWasSuccessful || !Response.IsValid())
    {
        GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, TEXT("Failed to get scheduler jobs data"));
        return;
    }

    int32 ResponseCode = Response->GetResponseCode();
    FString ResponseContent = Response->GetContentAsString();

    switch (ResponseCode)
    {
    case 200:
        UE_LOG(LogTemp, Log, TEXT("Scheduler Jobs: %s"), *ResponseContent);
        GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Green, TEXT("Successfully retrieved scheduler jobs data"));
        // Handle the successful response here
        break;

    case 422:
        GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, TEXT("Validation error: Check the parameters"));
        break;

    default:
        GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, FString::Printf(TEXT("Unexpected error: %d"), ResponseCode));
        break;
    }
}

void URAPSDataComponent::GetSchedulerSystemStats(const FString& SimulationId, const FString& Start = TEXT(""), const FString& End = TEXT(""), const FString& Granularity = TEXT(""), const FString& Resolution = TEXT(""))
{
    using namespace RAPSDataComponentHelpers;
    bool bSuccess;
    FString InfoMessage;

    FString Token = UBlueprintInterfaceLibrary::ReadStringFromFile(UBlueprintInterfaceLibrary::ResolvePath(this->TokenPath), bSuccess, InfoMessage);
    if (!bSuccess)
    {
        GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, InfoMessage);
        return;
    }

    // Start constructing the URL
    FString Url = FString::Printf(TEXT("/frontier/simulation/%s/scheduler/system"), *SimulationId);

    // Add query parameters conditionally
    TArray<FString> QueryParams;
    if (!Start.IsEmpty())
    {
        QueryParams.Add(FString::Printf(TEXT("start=%s"), *Start));
    }
    if (!End.IsEmpty())
    {
        QueryParams.Add(FString::Printf(TEXT("end=%s"), *End));
    }
    if (!Granularity.IsEmpty())
    {
        QueryParams.Add(FString::Printf(TEXT("granularity=%s"), *Granularity));
    }
    if (!Resolution.IsEmpty())
    {
        QueryParams.Add(FString::Printf(TEXT("resolution=%s"), *Resolution));
    }

    if (QueryParams.Num() > 0)
    {
        Url.Append(TEXT("?"));
        Url.Append(FString::Join(QueryParams, TEXT("&")));
    }

    TSharedPtr<IHttpRequest> Request = MakeRAPSRequest(Token, Url);
    Request->OnProcessRequestComplete().BindUObject(this, &URAPSDataComponent::OnGetSchedulerSystemStatsResponse);
    Request->ProcessRequest();
}

void URAPSDataComponent::OnGetSchedulerSystemStatsResponse(FHttpRequestPtr Request, FHttpResponsePtr Response, bool bWasSuccessful)
{
    if (!bWasSuccessful || !Response.IsValid())
    {
        GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, TEXT("Failed to get scheduler system stats data"));
        return;
    }

    int32 ResponseCode = Response->GetResponseCode();
    FString ResponseContent = Response->GetContentAsString();

    switch (ResponseCode)
    {
    case 200:
        UE_LOG(LogTemp, Log, TEXT("Scheduler System Stats: %s"), *ResponseContent);
        GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Green, TEXT("Successfully retrieved scheduler system stats data"));
        // Handle the successful response here
        break;

    case 422:
        GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, TEXT("Validation error: Check the parameters"));
        break;

    default:
        GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, FString::Printf(TEXT("Unexpected error: %d"), ResponseCode));
        break;
    }
}

//void URAPSDataComponent::PopulateSimulationQueueFromJson(const FString& JsonString)
//{
//    TSharedPtr<FJsonObject> JsonObject;
//    TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(JsonString);
//
//    if (FJsonSerializer::Deserialize(Reader, JsonObject) && JsonObject.IsValid())
//    {
//        const TArray<TSharedPtr<FJsonValue>>* JsonResults;
//        if (JsonObject->TryGetArrayField(TEXT("results"), JsonResults))
//        {
//            for (auto& JsonValue : *JsonResults)
//            {
//                TSharedPtr<FJsonObject> JsonResultObject = JsonValue->AsObject();
//                if (JsonResultObject.IsValid())
//                {
//                    FSimulationResult Result;
//                    FJsonObjectConverter::JsonObjectToUStruct(JsonResultObject.ToSharedRef(), &Result, 0, 0);
//                    SimulationQueue.Add(Result);
//                }
//            }
//        }
//    }
//}
