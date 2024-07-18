#include "RAPSDataComponent.h"
#include "EnvUtils.h"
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
#include "../CentralEnergyPlant/CentralEnergyPlant.h"

// Sets default values for this component's properties
URAPSDataComponent::URAPSDataComponent()
{
    // Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
    // off to improve performance if you don't need them.
    PrimaryComponentTick.bCanEverTick = true;

    // Initialize attributes
    MinTimeBound = FDateTime::MinValue();
    MaxTimeBound = FDateTime::MinValue();

    // Load .env file in the constructor
    FString EnvFilePath = FPaths::ProjectDir() / TEXT(".env");
    LoadEnvFile(EnvFilePath);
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
            CDUCabinetIndexes.Contains(Col)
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

    TSharedPtr<IHttpRequest> MakeRAPSRequest(FString Token, FString Url, FString Verb = TEXT("GET"), FString RequestBody = TEXT(""))
    {
        // Docs for API available at: APIURL
        FString ApiBase = GetEnvVariable(TEXT("RAPS_URL"));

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

    UE_LOG(LogTemp, Log, TEXT("Input Start Time: %s"), *TimeStampStart);
    UE_LOG(LogTemp, Log, TEXT("Input End Time: %s"), *TimeStampEnd);

    // Parse the TimeStampStart, TimeStampEnd, StartTime, and EndTime strings into DateTime objects using ISO8601 format
    if (FDateTime::ParseIso8601(*TimeStampStart, ParsedStartTimeStamp) &&
        FDateTime::ParseIso8601(*TimeStampEnd, ParsedEndTimeStamp))
    {
        UE_LOG(LogTemp, Log, TEXT("Parsed Start Time: %s"), *ParsedStartTimeStamp.ToString());
        UE_LOG(LogTemp, Log, TEXT("Parsed End Time: %s"), *ParsedEndTimeStamp.ToString());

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

                // Display the message on the screen
                GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("End of simulation reached, cannot step forward"));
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

                // Display the message on the screen
                GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("Beginning of simulation reached, cannot step backward"));
            }
        }

        UE_LOG(LogTemp, Log, TEXT("New Start DateTime: %s"), *NewStartDateTime.ToString());
        UE_LOG(LogTemp, Log, TEXT("New End DateTime: %s"), *NewEndDateTime.ToString());

        // Convert the new DateTime back to ISO8601 formatted strings
        FString ResultStart = NewStartDateTime.ToIso8601();
        FString ResultEnd = NewEndDateTime.ToIso8601();

        UE_LOG(LogTemp, Log, TEXT("Result Start Time: %s"), *ResultStart);
        UE_LOG(LogTemp, Log, TEXT("Result End Time: %s"), *ResultEnd);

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

void URAPSDataComponent::GetSimulationList(const TArray<FString>& Fields, const int32 Limit, const int32 Offset)
{
    using namespace RAPSDataComponentHelpers;
    bool bSuccess;
    FString InfoMessage;

    // Ensure the TokenPath includes the filename
    FString Token = UBlueprintInterfaceLibrary::ReadStringFromFile(UBlueprintInterfaceLibrary::ResolvePath(FPaths::Combine(this->TokenPath, TEXT(".api-token"))), bSuccess, InfoMessage);
    //FString Token = UBlueprintInterfaceLibrary::ReadStringFromFile(UBlueprintInterfaceLibrary::ResolvePath(this->TokenPath), bSuccess, InfoMessage);
    if (!bSuccess)
    {
        GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, InfoMessage);
        UE_LOG(LogTemp, Error, TEXT("Failed to read token: %s"), *InfoMessage);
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
    if (!Request.IsValid())
    {
        GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, TEXT("Failed to create HTTP request"));
        UE_LOG(LogTemp, Error, TEXT("Failed to create HTTP request"));
        return;
    }

    Request->OnProcessRequestComplete().BindLambda([this](FHttpRequestPtr Request, FHttpResponsePtr Response, bool bWasSuccessful)
        {
            if (!bWasSuccessful || !Response.IsValid())
            {
                GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, TEXT("Failed to get simulation list"));
                UE_LOG(LogTemp, Error, TEXT("Request was unsuccessful or response is invalid"));
                return;
            }

            int32 ResponseCode = Response->GetResponseCode();
            FString ResponseContent = Response->GetContentAsString();

            // Create a JSON reader
            TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(ResponseContent);

            // Define a JSON object
            TSharedPtr<FJsonObject> ResponseObject;
            if (FJsonSerializer::Deserialize(Reader, ResponseObject) && ResponseObject.IsValid())
            {
                switch (ResponseCode)
                {
                case 200:
                    //UE_LOG(LogTemp, Log, TEXT("Simulation List: %s"), *ResponseContent);
                    GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Green, TEXT("Successfully retrieved simulation list"));

                    const TArray<TSharedPtr<FJsonValue>>* DataArray;
                    // Handle JSON
                    if (ResponseObject->TryGetArrayField("results", DataArray))
                    {
                        // Create array to store all simulation ids
                        TArray<FString> SimIdList;

                        for (const auto& Value : *DataArray)
                        {
                            // Each element of DataArray is a Simulation object containing info like id, user, etc.
                            TSharedPtr<FJsonObject> SimData = Value->AsObject();

                            if (SimData != nullptr)
                            {
                                // Populate CEP arrays
                                SimIdList.Add(SimData->GetStringField("id"));
                                //UE_LOG(LogTemp, Warning, TEXT("Sim Element: %s"), *SimData->GetStringField("id"));
                            }
                        }

                        // Set current simulation id to the first id in the list
                        CurrentSimId = SimIdList[0];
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
}


void URAPSDataComponent::GetSimulationById(const FString& SimulationId)
{
    using namespace RAPSDataComponentHelpers;
    bool bSuccess;
    FString InfoMessage;

    //FString Token = UBlueprintInterfaceLibrary::ReadStringFromFile(UBlueprintInterfaceLibrary::ResolvePath(this->TokenPath), bSuccess, InfoMessage);
    FString Token = UBlueprintInterfaceLibrary::ReadStringFromFile(UBlueprintInterfaceLibrary::ResolvePath(FPaths::Combine(this->TokenPath, TEXT(".api-token"))), bSuccess, InfoMessage);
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
    UE_LOG(LogTemp, Warning, TEXT("OnGetSimByIdResponse"));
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
        UE_LOG(LogTemp, Log, TEXT("Simulation by Id: %s"), *ResponseContent);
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
        GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, TEXT("GetSimById Validation error: Check the parameters"));
        break;

    default:
        GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, FString::Printf(TEXT("Unexpected error: %d"), ResponseCode));
        break;
    }
}

void URAPSDataComponent::GetCoolingCdu(AFrontier* Cluster, ACentralEnergyPlant* CoolingPlant, const FString& SimulationId, const FString& Start, const FString& End, const TArray<FString>& Fields, const FString& Granularity, const FString& Resolution)
{
    using namespace RAPSDataComponentHelpers;
    bool bSuccess;
    FString InfoMessage;

    //FString Token = UBlueprintInterfaceLibrary::ReadStringFromFile(UBlueprintInterfaceLibrary::ResolvePath(this->TokenPath), bSuccess, InfoMessage);
    FString Token = UBlueprintInterfaceLibrary::ReadStringFromFile(UBlueprintInterfaceLibrary::ResolvePath(FPaths::Combine(this->TokenPath, TEXT(".api-token"))), bSuccess, InfoMessage);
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
    Request->OnProcessRequestComplete().BindLambda([this, Cluster, CoolingPlant](FHttpRequestPtr Request, FHttpResponsePtr Response, bool bWasSuccessful)
        {

            if (!bWasSuccessful || !Response.IsValid())
            {
                GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, TEXT("Failed to get cooling CDU data"));
                return;
            }

            // Get the response code
            int32 ResponseCode = Response->GetResponseCode();

            // Get the response content as a string
            FString ResponseContent = Response->GetContentAsString();

            // Create a JSON reader
            TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(ResponseContent);

            // Define a JSON object
            TSharedPtr<FJsonObject> ResponseObject = MakeShareable(new FJsonObject());

            // Deserialize the JSON content
            if (FJsonSerializer::Deserialize(Reader, ResponseObject) && ResponseObject.IsValid())
            {
                UE_LOG(LogTemp, Log, TEXT("Successfully parsed JSON response"));

                switch (ResponseCode)
                {
                case 200:
                    //UE_LOG(LogTemp, Log, TEXT("Cooling Cdu: %s"), *ResponseContent);
                    GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Green, TEXT("Successfully retrieved cooling CDU data"));

                    // Handle JSON
                    PropagateData(Cluster, CoolingPlant, ResponseObject);
                    break;

                case 422:
                    UE_LOG(LogTemp, Log, TEXT("422 Error: %s"), *ResponseContent);
                    GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, TEXT("Validation error: Check the parameters"));
                    break;

                default:
                    GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, FString::Printf(TEXT("Unexpected error: %d"), ResponseCode));
                    break;
                }
            }
            else
            {
                // Handle JSON parsing failure
                UE_LOG(LogTemp, Error, TEXT("Failed to parse JSON response"));
                GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, TEXT("Failed to parse JSON response"));
            }
        });

        Request->ProcessRequest();
}

void URAPSDataComponent::PropagateData(AFrontier* Cluster, ACentralEnergyPlant* CoolingPlant, TSharedPtr<FJsonObject> Data)
{
    using namespace RAPSDataComponentHelpers;

    // Make new cluster and cooling struct
    FAClusterStruct RetData = FAClusterStruct();
    FACoolingStruct CEPData = FACoolingStruct();

    // Retrieve the "data" array directly from Data JsonObject
    const TArray<TSharedPtr<FJsonValue>>* DataArray;
    if (Data->TryGetArrayField("data", DataArray))
    {
        // Create arrays for outputs that go on the central energy plant
        TArray<double> Q_fac_Out;
        TArray<double> p_fac_Out;
        TArray<double> T_fac_Out;
        TArray<double> W_HTWP_Out;
        TArray<double> W_CTWP_Out;
        TArray<double> W_CT_Out;
        TArray<double> N_HTWP_Out;
        TArray<double> N_CTWP_Out;
        TArray<double> n_CTWPs_Out;
        TArray<double> n_HTWPs_Out;
        TArray<double> PUE_Out;
        TArray<double> n_EHXs_Out;
        TArray<double> n_CTs_Out;
        TArray<double> Q_bypass_Out;


        for (const auto& Value : *DataArray)
        {
            // Each element of DataArray is a CDUData object containing power/cooling data for each individual CDU
            TSharedPtr<FJsonObject> CDUData = Value->AsObject();

            if (CDUData != nullptr)
            {
                // Populate CEP arrays
                Q_fac_Out.Add(CDUData->GetIntegerField("htw_ctw_flowrate"));
                p_fac_Out.Add(CDUData->GetIntegerField("htwr_htws_ctwr_ctws_pressure"));
                T_fac_Out.Add(CDUData->GetIntegerField("htwr_htws_ctwr_ctws_temp"));
                W_HTWP_Out.Add(CDUData->GetIntegerField("power_cunsumption_htwps"));
                W_CTWP_Out.Add(CDUData->GetIntegerField("power_consumption_ctwps"));
                W_CT_Out.Add(CDUData->GetIntegerField("power_consumption_fan"));
                N_HTWP_Out.Add(CDUData->GetIntegerField("htwp_speed"));
                n_CTWPs_Out.Add(CDUData->GetIntegerField("nctwps_staged"));
                n_HTWPs_Out.Add(CDUData->GetIntegerField("nhtwps_staged"));
                PUE_Out.Add(CDUData->GetIntegerField("pue_output"));
                n_EHXs_Out.Add(CDUData->GetIntegerField("nehxs_staged"));
                //n_CTs_Out.Add(CDUData->GetIntegerField("n_CTs_Out"));
                Q_bypass_Out.Add(CDUData->GetIntegerField("cdu_loop_bypass_flowrate"));

                // The retrieved row and col numbers correspond to locations of first compute racks (Rack 1)
                int32 CDURow = CDUData->GetIntegerField("row");
                int32 CDUCol = CDUData->GetIntegerField("col");

                // Adjust CDUCol based on its initial value, populate rack and cdu cabinets accordingly
                // based on Frontier mapping diagram
                switch (CDUCol)
                {
                case 2:
                {
                    // No adjustment needed
                    // Create and populate Rack 1 cabinet
                    FACabinetStruct* Rack1Cabinet = RetData.GetRow(CDURow)->GetComputeRackCabinet(CDUCol);
                    Rack1Cabinet->rack_power = CDUData->GetNumberField("rack_1_power");
                    Rack1Cabinet->rack_loss = CDUData->GetNumberField("rack_1_loss");

                    // Create and populate Rack 2 cabinet
                    FACabinetStruct* Rack2Cabinet = RetData.GetRow(CDURow)->GetComputeRackCabinet(CDUCol - 1);
                    Rack2Cabinet->rack_power = CDUData->GetNumberField("rack_2_power");
                    Rack2Cabinet->rack_loss = CDUData->GetNumberField("rack_2_loss");

                    // Create and populate Rack 3 cabinet
                    FACabinetStruct* Rack3Cabinet = RetData.GetRow(CDURow)->GetComputeRackCabinet(CDUCol - 2);
                    Rack3Cabinet->rack_power = CDUData->GetNumberField("rack_3_power");
                    Rack3Cabinet->rack_loss = CDUData->GetNumberField("rack_3_loss");

                    // Create and populate CDU cabinet
                    FACabinetStruct* CDU_Cabinet = RetData.GetRow(CDURow)->GetCDUCabinet(CDUCol + 1);
                    CDU_Cabinet->total_power = CDUData->GetNumberField("total_power");
                    CDU_Cabinet->total_loss = CDUData->GetNumberField("total_loss");
                    CDU_Cabinet->work_done_by_cdup = CDUData->GetNumberField("work_done_by_cdup");
                    CDU_Cabinet->rack_return_temp = CDUData->GetNumberField("rack_return_temp");
                    CDU_Cabinet->rack_supply_temp = CDUData->GetNumberField("rack_supply_temp");
                    CDU_Cabinet->rack_supply_pressure = CDUData->GetNumberField("rack_supply_pressure");
                    CDU_Cabinet->rack_return_pressure = CDUData->GetNumberField("rack_return_pressure");
                    CDU_Cabinet->rack_flowrate = CDUData->GetNumberField("rack_flowrate");
                    break;
                }
                case 3:
                {
                    CDUCol += 2;
                    // Create and populate Rack 1 cabinet
                    FACabinetStruct* Rack1Cabinet = RetData.GetRow(CDURow)->GetComputeRackCabinet(CDUCol);
                    Rack1Cabinet->rack_power = CDUData->GetNumberField("rack_1_power");
                    Rack1Cabinet->rack_loss = CDUData->GetNumberField("rack_1_loss");

                    // Create and populate Rack 2 cabinet
                    FACabinetStruct* Rack2Cabinet = RetData.GetRow(CDURow)->GetComputeRackCabinet(CDUCol + 1);
                    Rack2Cabinet->rack_power = CDUData->GetNumberField("rack_2_power");
                    Rack2Cabinet->rack_loss = CDUData->GetNumberField("rack_2_loss");

                    // Create and populate Rack 3 cabinet
                    FACabinetStruct* Rack3Cabinet = RetData.GetRow(CDURow)->GetComputeRackCabinet(CDUCol + 2);
                    Rack3Cabinet->rack_power = CDUData->GetNumberField("rack_3_power");
                    Rack3Cabinet->rack_loss = CDUData->GetNumberField("rack_3_loss");

                    // Create and populate CDU cabinet
                    FACabinetStruct* CDU_Cabinet = RetData.GetRow(CDURow)->GetCDUCabinet(CDUCol - 1);
                    CDU_Cabinet->total_power = CDUData->GetNumberField("total_power");
                    CDU_Cabinet->total_loss = CDUData->GetNumberField("total_loss");
                    CDU_Cabinet->work_done_by_cdup = CDUData->GetNumberField("work_done_by_cdup");
                    CDU_Cabinet->rack_return_temp = CDUData->GetNumberField("rack_return_temp");
                    CDU_Cabinet->rack_supply_temp = CDUData->GetNumberField("rack_supply_temp");
                    CDU_Cabinet->rack_supply_pressure = CDUData->GetNumberField("rack_supply_pressure");
                    CDU_Cabinet->rack_return_pressure = CDUData->GetNumberField("rack_return_pressure");
                    CDU_Cabinet->rack_flowrate = CDUData->GetNumberField("rack_flowrate");
                    break;
                }
                case 6:
                {
                    CDUCol += 3;
                    // Create and populate Rack 1 cabinet
                    FACabinetStruct* Rack1Cabinet = RetData.GetRow(CDURow)->GetComputeRackCabinet(CDUCol);
                    Rack1Cabinet->rack_power = CDUData->GetNumberField("rack_1_power");
                    Rack1Cabinet->rack_loss = CDUData->GetNumberField("rack_1_loss");

                    // Create and populate Rack 2 cabinet
                    FACabinetStruct* Rack2Cabinet = RetData.GetRow(CDURow)->GetComputeRackCabinet(CDUCol + 1);
                    Rack2Cabinet->rack_power = CDUData->GetNumberField("rack_2_power");
                    Rack2Cabinet->rack_loss = CDUData->GetNumberField("rack_2_loss");

                    // Create and populate Rack 3 cabinet
                    FACabinetStruct* Rack3Cabinet = RetData.GetRow(CDURow)->GetComputeRackCabinet(CDUCol + 2);
                    Rack3Cabinet->rack_power = CDUData->GetNumberField("rack_3_power");
                    Rack3Cabinet->rack_loss = CDUData->GetNumberField("rack_3_loss");

                    // Create and populate CDU cabinet
                    FACabinetStruct* CDU_Cabinet = RetData.GetRow(CDURow)->GetCDUCabinet(CDUCol - 1);
                    CDU_Cabinet->total_power = CDUData->GetNumberField("total_power");
                    CDU_Cabinet->total_loss = CDUData->GetNumberField("total_loss");
                    CDU_Cabinet->work_done_by_cdup = CDUData->GetNumberField("work_done_by_cdup");
                    CDU_Cabinet->rack_return_temp = CDUData->GetNumberField("rack_return_temp");
                    CDU_Cabinet->rack_supply_temp = CDUData->GetNumberField("rack_supply_temp");
                    CDU_Cabinet->rack_supply_pressure = CDUData->GetNumberField("rack_supply_pressure");
                    CDU_Cabinet->rack_return_pressure = CDUData->GetNumberField("rack_return_pressure");
                    CDU_Cabinet->rack_flowrate = CDUData->GetNumberField("rack_flowrate");
                    break;
                }
                case 9:
                {
                    CDUCol += 4;
                    // Create and populate Rack 1 cabinet
                    FACabinetStruct* Rack1Cabinet = RetData.GetRow(CDURow)->GetComputeRackCabinet(CDUCol);
                    Rack1Cabinet->rack_power = CDUData->GetNumberField("rack_1_power");
                    Rack1Cabinet->rack_loss = CDUData->GetNumberField("rack_1_loss");

                    // Create and populate Rack 2 cabinet
                    FACabinetStruct* Rack2Cabinet = RetData.GetRow(CDURow)->GetComputeRackCabinet(CDUCol + 1);
                    Rack2Cabinet->rack_power = CDUData->GetNumberField("rack_2_power");
                    Rack2Cabinet->rack_loss = CDUData->GetNumberField("rack_2_loss");

                    // Create and populate Rack 3 cabinet
                    FACabinetStruct* Rack3Cabinet = RetData.GetRow(CDURow)->GetComputeRackCabinet(CDUCol + 2);
                    Rack3Cabinet->rack_power = CDUData->GetNumberField("rack_3_power");
                    Rack3Cabinet->rack_loss = CDUData->GetNumberField("rack_3_loss");

                    // Create and populate CDU cabinet
                    FACabinetStruct* CDU_Cabinet = RetData.GetRow(CDURow)->GetCDUCabinet(CDUCol - 1);
                    CDU_Cabinet->total_power = CDUData->GetNumberField("total_power");
                    CDU_Cabinet->total_loss = CDUData->GetNumberField("total_loss");
                    CDU_Cabinet->work_done_by_cdup = CDUData->GetNumberField("work_done_by_cdup");
                    CDU_Cabinet->rack_return_temp = CDUData->GetNumberField("rack_return_temp");
                    CDU_Cabinet->rack_supply_temp = CDUData->GetNumberField("rack_supply_temp");
                    CDU_Cabinet->rack_supply_pressure = CDUData->GetNumberField("rack_supply_pressure");
                    CDU_Cabinet->rack_return_pressure = CDUData->GetNumberField("rack_return_pressure");
                    CDU_Cabinet->rack_flowrate = CDUData->GetNumberField("rack_flowrate");
                    break;
                }
                default:
                    // Handle unexpected CDUCol values
                    UE_LOG(LogTemp, Error, TEXT("Unexpected CDUCol value: %d"), CDUCol);
                    continue; // Skip this iteration if the value is unexpected
                }
            }
        }

        // Populate properties of CoolingStruct
        // Q_Fac_Out
        //LogArray(Q_fac_Out, TEXT("Q_fac_Out"));
        CEPData.htw_flowrate = Q_fac_Out[0];
        UE_LOG(LogTemp, Log, TEXT("HTW Flowrate: %f"), CEPData.htw_flowrate);
        CEPData.ctw_flowrate = Q_fac_Out[1];
        UE_LOG(LogTemp, Log, TEXT("CTW Flowrate: %f"), CEPData.ctw_flowrate);

        // p_fac_Out
        //LogArray(p_fac_Out, TEXT("p_fac_Out"));
        CEPData.htwr_pressure = p_fac_Out[0];
        UE_LOG(LogTemp, Log, TEXT("HTWR Pressure: %f"), CEPData.htwr_pressure);
        CEPData.htws_pressure = p_fac_Out[1];
        UE_LOG(LogTemp, Log, TEXT("HTWS Pressure: %f"), CEPData.htws_pressure);
        CEPData.ctwr_pressure = p_fac_Out[2];
        UE_LOG(LogTemp, Log, TEXT("CTWR Pressure: %f"), CEPData.ctwr_pressure);
        CEPData.ctws_pressure = p_fac_Out[3];
        UE_LOG(LogTemp, Log, TEXT("CTWS Pressure: %f"), CEPData.ctws_pressure);

        // T_fac_Out
        //LogArray(T_fac_Out, TEXT("T_fac_Out"));
        CEPData.htwr_temp = T_fac_Out[0];
        UE_LOG(LogTemp, Log, TEXT("HTWR Temperature: %f"), CEPData.htwr_temp);
        CEPData.htws_temp = T_fac_Out[1];
        UE_LOG(LogTemp, Log, TEXT("HTWS Temperature: %f"), CEPData.htws_temp);
        CEPData.ctwr_temp = T_fac_Out[2];
        UE_LOG(LogTemp, Log, TEXT("CTWR Temperature: %f"), CEPData.ctwr_temp);
        CEPData.ctws_temp = T_fac_Out[3];
        UE_LOG(LogTemp, Log, TEXT("CTWS Temperature: %f"), CEPData.ctws_temp);

        // n_EHXs_Out
        //LogArray(n_EHXs_Out, TEXT("n_EHXs_Out"));
        CEPData.n_ehxs_out = n_EHXs_Out[0];
        UE_LOG(LogTemp, Log, TEXT("Heat Exhangers Staged: %f"), CEPData.n_ehxs_out);
    }

    // Propagate json, sending in Cluster Struct we just populated
    Cluster->Propagate_Json(RetData);

    // Propagate json, sending in CoolingStruct we just populated
    CoolingPlant->Propagate_Json(CEPData);

    // debug
    
    /*LogArray(CEPData.p_fac_Out, TEXT("p_fac_Out"));
    LogArray(CEPData.T_fac_Out, TEXT("T_fac_Out"));
    LogArray(CEPData.W_HTWP_Out, TEXT("W_HTWP_Out"));
    LogArray(CEPData.W_CTWP_Out, TEXT("W_CTWP_Out"));
    LogArray(CEPData.W_CT_Out, TEXT("W_CT_Out"));
    LogArray(CEPData.N_HTWP_Out, TEXT("N_HTWP_Out"));
    LogArray(CEPData.N_CTWP_Out, TEXT("N_CTWP_Out"));
    LogArray(CEPData.n_CTWPs_Out, TEXT("n_CTWPs_Out"));
    LogArray(CEPData.n_HTWPs_Out, TEXT("n_HTWPs_Out"));
    LogArray(CEPData.PUE_Out, TEXT("PUE_Out"));
    LogArray(CEPData.n_EHXs_Out, TEXT("n_EHXs_Out"));
    LogArray(CEPData.n_CTs_Out, TEXT("n_CTs_Out"));
    LogArray(CEPData.Q_bypass_Out, TEXT("Q_bypass_Out"));*/
}

void URAPSDataComponent::LogArray(const TArray<double>& Array, const FString& ArrayName)
{
    for (int32 i = 0; i < Array.Num(); ++i)
    {
        UE_LOG(LogTemp, Warning, TEXT("%s[%d]: %f"), *ArrayName, i, Array[i]);
    }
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
