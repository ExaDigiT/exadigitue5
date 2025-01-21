#include "GeneralDataComponent.h"
#include "DataInterfaceLibrary.h"
#include "../Frontier/EnvUtils.h"
#include "Serialization/JsonSerializer.h"
#include "Misc/FileHelper.h"
#include "Misc/DateTime.h"
#include "Misc/DefaultValueHelper.h"
#include "HttpModule.h"
#include "Interfaces/IHttpRequest.h"
#include "Interfaces/IHttpResponse.h"
#include "JsonObjectConverter.h"
#include "Misc/DateTime.h"
#include "Misc/Timespan.h"
#include "Logging/LogMacros.h"
#include "CoreMinimal.h"
#include "Containers/UnrealString.h"
#include "Containers/Array.h"

UGeneralDataComponent::UGeneralDataComponent()
{
	// Initialized on play, to be ticked every frame
	PrimaryComponentTick.bCanEverTick = true;

	// Load .env file
	FString EnvFilePath = FPaths::ProjectDir() / TEXT(".env");
	LoadEnvFile(EnvFilePath);
}

void UGeneralDataComponent::BeginPlay()
{
	Super::BeginPlay();
}

void UGeneralDataComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

// Helper Methods
namespace GeneralDataComponentHelpers
{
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
        //GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Yellow, FString::Printf(TEXT("Query: %s %s"), *Verb, *(ApiBase + Url)));
        return Request;
    }
}

FString UGeneralDataComponent::DateTimeToISO8601String(const FDateTime& DateTime)
{
	return FString();
}

int64 UGeneralDataComponent::DateTimeToUnixTimestamp(const FDateTime& DateTime)
{
	return int64();
}

FString UGeneralDataComponent::ReadFileData(AMultiContainer* Cluster, FString FilePath, bool& bOutSuccess, FString& OutInfoMessage)
{
    using namespace GeneralDataComponentHelpers;

    //FilePath = TEXT("C:/Users/ziftikha/UnrealProjects/ue5/ornl/exadigitue5/JSONConfig/lumi/cabinet - gpu - data.json");

    FString RelativePath = FPaths::ProjectDir().Append(FilePath);
    FString FullPath = IFileManager::Get().ConvertToAbsolutePathForExternalAppForRead(*RelativePath);
    UE_LOG(LogTemp, Log, TEXT("Path to  JSON data: %s"), *FullPath);
    // Check if the file exists
    if (!FPlatformFileManager::Get().GetPlatformFile().FileExists(*FullPath))
    {
        bOutSuccess = false;
        OutInfoMessage = FString::Printf(TEXT("Read String From File Failed - File doesn't exist - '%s'"), *FullPath);
        return "";
    }

    FString RetString = "";

    // Try to read the file. Output goes in RetString
    if (!FFileHelper::LoadFileToString(RetString, *FullPath))
    {
        bOutSuccess = false;
        OutInfoMessage = FString::Printf(TEXT("Read String From File Failed - Was not able to read file. Is this a text file? - '%s'"), *FullPath);
        return "";
    }
    else
    {
        UE_LOG(LogTemp, Log, TEXT("Successfully loaded JSON content from file."));
        TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(RetString);
        TSharedPtr<FJsonObject> JsonObject;

        if (FJsonSerializer::Deserialize(Reader, JsonObject) && JsonObject.IsValid())
        {
            GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Yellow, FString::Printf(TEXT("PRINTING contents: %s"), *RetString));
            UE_LOG(LogTemp, Log, TEXT("PRINTING contents: %s"), *RetString);
            PropagateFileData(Cluster, JsonObject);
            //GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Green, TEXT("Successfully Loaded JSON and Parsed Data"));
            UE_LOG(LogTemp, Log, TEXT("Successfully Loaded and Parsed JSON data."));
        }
        else
        {
            GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, TEXT("Failed to parse JSON content."));
            UE_LOG(LogTemp, Error, TEXT("Failed to parse JSON content."));
        }
    }


    bOutSuccess = true;
    OutInfoMessage = FString::Printf(TEXT("Read String From File Succeeded - '%s'"), *FullPath);
    return RetString;
}


// Simulation Handling
void UGeneralDataComponent::GetSimList(const TArray<FString>& Fields, const int32 Limit, const int32 Offset)
{
    using namespace GeneralDataComponentHelpers;
    bool bSuccess;
    FString InfoMessage;

    // Ensure the TokenPath includes the filename
    FString Token = UBlueprintInterfaceLibrary::ReadStringFromFile(UBlueprintInterfaceLibrary::ResolvePath(FPaths::Combine(this->TokenPath, TEXT(".api-token"))), bSuccess, InfoMessage);
    if (!bSuccess)
    {
        GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, InfoMessage);
        UE_LOG(LogTemp, Error, TEXT("Failed to read token: %s"), *InfoMessage);
        return;
    }

    // Start constructing the URL
    FString Url = TEXT("/simulation/list");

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
                        for (const auto& Value : *DataArray)
                        {
                            // Each element of DataArray is a Simulation object containing info like id, user, etc.
                            TSharedPtr<FJsonObject> SimData = Value->AsObject();

                            // New instance of SimResult to add to SimulationList
                            FSimulationStruct newSim = FSimulationStruct();

                            if (SimData != nullptr)
                            {
                                // Populate info for new simulation
                                newSim.id = SimData->GetStringField("id");
                                newSim.user = SimData->GetStringField("user");
                                newSim.system = SimData->GetStringField("system");
                                newSim.state = SimData->GetStringField("state");
                                newSim.start = SimData->GetStringField("start");
                                newSim.end = SimData->GetStringField("end");
                                newSim.execution_start = SimData->GetStringField("execution_start");
                                newSim.execution_end = SimData->GetStringField("execution_end");
                                newSim.progress_date = SimData->GetStringField("progress_date");
                                newSim.progress = SimData->GetIntegerField("progress");

                                // Add our new simulation to the list
                                SimList.Add(newSim);
                            }
                        }

                        for (const FSimulationStruct& sim : SimList)
                        {
                            UE_LOG(LogTemp, Log, TEXT("Simulation Info: [id: %s, user: %s, system: %s, state: %s, start: %s, end: %s, execution_start: %s, execution_end: %s, progress_date: %s, progress: %d]"),
                                *sim.id,
                                *sim.user,
                                *sim.system,
                                *sim.state,
                                *sim.start,
                                *sim.end,
                                *sim.execution_start,
                                *sim.execution_end,
                                *sim.progress_date,
                                sim.progress);
                        }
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

void UGeneralDataComponent::GetCduData(AMultiContainer* Cluster, const FString& SimulationId, const FString& Start, const FString& End, const TArray<FString>& Fields, const FString& Granularity, const FString& Resolution)
{
    using namespace GeneralDataComponentHelpers;
    bool bSuccess;
    FString InfoMessage;

    FString Token = UBlueprintInterfaceLibrary::ReadStringFromFile(UBlueprintInterfaceLibrary::ResolvePath(FPaths::Combine(this->TokenPath, TEXT(".api-token"))), bSuccess, InfoMessage);
    if (!bSuccess)
    {
        GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, InfoMessage);
        return;
    }

    // Start constructing the URL
    FString Url = FString::Printf(TEXT("/simulation/%s/cooling/cdu"), *SimulationId);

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

            if (!bWasSuccessful || !Response.IsValid())
            {
                GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, TEXT("Failed to get cooling data"));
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
                    UE_LOG(LogTemp, Log, TEXT("Cooling Data: %s"), *ResponseContent);
                    //GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Green, TEXT("Successfully retrieved cooling data"));

                    // Handle JSON
                    PropagateCDUData(Cluster, ResponseObject);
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

void UGeneralDataComponent::PropagateCDUData(AMultiContainer* Cluster, TSharedPtr<FJsonObject> Data)
{
    using namespace GeneralDataComponentHelpers;

    const TArray<TSharedPtr<FJsonValue>>* DataArray;
    if (Data->TryGetArrayField("data", DataArray))
    {
        for (const auto& Value : *DataArray)
        {
            TSharedPtr<FJsonObject> CDUData = Value->AsObject();
            if (CDUData != nullptr)
            {
                FString dataName = CDUData->GetStringField("name");
                UE_LOG(LogTemp, Log, TEXT("CDU: %s"), *dataName);

                TArray<AActor*> AttachedActors;
                Cluster->GetAttachedActors(AttachedActors);

                for (auto* Actor : AttachedActors)
                {
                    if (Actor)
                    {
                        AMultiContainer* CDUActor = Cast<AMultiContainer>(Actor);
                        if (CDUActor && CDUActor->ComponentName == dataName)
                        {
                            //UE_LOG(LogTemp, Log, TEXT("Matched CDU name: %s"), *dataName);

                            /*FText ParentText = FText::FromString(FString::SanitizeFloat(CDUData->GetNumberField("total_power")));
                            CDUActor->OnUpdateDataDisplay(ParentText);*/

                            TArray<AActor*> RackActors;
                            CDUActor->GetAttachedActors(RackActors);

                            for (auto* Rack : RackActors)
                            {
                                if (Rack)
                                {
                                    AMultiContainer* RackActor = Cast<AMultiContainer>(Rack);
                                    if (RackActor)
                                    {
                                        FString RackComponentName = RackActor->ComponentName;

                                        // Construct the power key based on the ComponentName (e.g., "rack_1_power")
                                        FString PowerKey = RackComponentName + TEXT("_power");

                                        if (CDUData->HasField(PowerKey))
                                        {
                                            double PowerValue = CDUData->GetNumberField(PowerKey);
                                            UE_LOG(LogTemp, Log, TEXT("%s: | Power: %f"),*RackComponentName, PowerValue);

                                            FText PowerText = FText::FromString(FString::SanitizeFloat(PowerValue));
                                            RackActor->OnUpdateDataDisplay(PowerText);
                                        }
                                        else
                                        {
                                            UE_LOG(LogTemp, Warning, TEXT("No data found for key: %s"), *PowerKey);
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}


void UGeneralDataComponent::SelectSim(FSimulationStruct selectedSim)
{
    // Sets CurrentSim to the simulation passed in, also sets min and max time bounds accordingly
    CurrentSim = selectedSim;
    FDateTime::ParseIso8601(*CurrentSim.start, MinTime);
    FDateTime::ParseIso8601(*CurrentSim.end, MaxTime);

    /*UE_LOG(LogTemp, Log, TEXT("CurrentSim ID: %s"), *CurrentSim.id);
    GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Green, FString::Printf(TEXT("CurrentSim ID: %s"), *CurrentSim.id));*/
}

void UGeneralDataComponent::PropagateFileData(AMultiContainer* Cluster, TSharedPtr<FJsonObject> Data)
{
    if (!Cluster)
    {
        UE_LOG(LogTemp, Error, TEXT("Cluster is null in PropagateFileData"));
        return;
    }

    const TArray<TSharedPtr<FJsonValue>>* DataArray;
    if (Data->TryGetArrayField("data", DataArray))
    {
        // Iterate over cabinets
        for (const auto& Value : *DataArray)
        {
            TSharedPtr<FJsonObject> CabinetData = Value->AsObject();
            if (CabinetData)
            {
                FString CabinetName = CabinetData->GetStringField("name");
                UE_LOG(LogTemp, Log, TEXT("Processing Cabinet: %s"), *CabinetName);

                const TArray<TSharedPtr<FJsonValue>>* ChildrenArray;
                if (CabinetData->TryGetArrayField("children", ChildrenArray))
                {
                    // Iterate over trays inside the cabinet
                    for (const auto& ChildValue : *ChildrenArray)
                    {
                        TSharedPtr<FJsonObject> TrayData = ChildValue->AsObject();
                        if (TrayData)
                        {
                            FString TrayName = TrayData->GetStringField("name");
                            int32 JobId = TrayData->GetIntegerField("jobs");

                            UE_LOG(LogTemp, Log, TEXT("Tray: %s | Job ID: %d"), *TrayName, JobId);

                            TArray<AActor*> AttachedActors;
                            Cluster->GetAttachedActors(AttachedActors);

                            for (auto* Actor : AttachedActors)
                            {
                                if (Actor)
                                {
                                    AMultiContainer* CabinetActor = Cast<AMultiContainer>(Actor);
                                    if (CabinetActor && CabinetActor->ComponentName == CabinetName)
                                    {
                                        TArray<AActor*> TrayActors;
                                        CabinetActor->GetAttachedActors(TrayActors);

                                        for (auto* TrayActor : TrayActors)
                                        {
                                            if (TrayActor)
                                            {
                                                AMultiContainer* TrayActorCast = Cast<AMultiContainer>(TrayActor);
                                                if (TrayActorCast && TrayActorCast->ComponentName == TrayName)
                                                {
                                                    FText JobIdText = FText::FromString(FString::FromInt(JobId));
                                                    TrayActorCast->OnUpdateDataDisplay(JobIdText);

                                                    UE_LOG(LogTemp, Log, TEXT("Updated Tray Actor: %s with Job ID: %d"), *TrayName, JobId);
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
                else
                {
                    UE_LOG(LogTemp, Warning, TEXT("No 'children' array found for cabinet: %s"), *CabinetName);
                }
            }
            else
            {
                UE_LOG(LogTemp, Warning, TEXT("Invalid CabinetData object in JSON array"));
            }
        }
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("No 'data' array found in the JSON data"));
    }
}

