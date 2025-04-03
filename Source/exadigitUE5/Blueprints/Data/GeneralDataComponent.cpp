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


FString UGeneralDataComponent::ReadCSVFileData(AMultiContainer* Cluster, FString FilePath, bool& bOutSuccess, FString& OutInfoMessage)
{
    using namespace GeneralDataComponentHelpers;

    FString RelativePath = FPaths::ProjectDir().Append("JSONConfig/lumi/slurm-tiny.csv");
    FString FullPath = IFileManager::Get().ConvertToAbsolutePathForExternalAppForRead(*RelativePath);
    UE_LOG(LogTemp, Log, TEXT("Path to  CSV data: %s"), *FullPath);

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
        UE_LOG(LogTemp, Log, TEXT("Successfully loaded CSV content from file."));
        TArray<TArray<FString>> parsedCSV;
        FString FileContent;
        //Read the csv file
        FFileHelper::LoadFileToString(FileContent, *FullPath);

        const TCHAR* Terminators[] = { L"\r", L"\n" }; //LINE_TERMINATOR
        const TCHAR* CSVDelimeters[] = { TEXT("|"), TEXT(","), TEXT("["), TEXT("]"), TEXT("-") };

        TArray<FString> CSVLines;
        FileContent.ParseIntoArray(CSVLines, Terminators, 2);

        TArray<FString> temp_array, temp_array2;// arrays to hold parsed field contents
        for (int i = 0; i < CSVLines.Num(); i++) {
            temp_array.Empty();
            //NNodes|Submit|Eligible|Start|End|ElapsedRaw|ReqTRES|AllocTRES|NodeList|
            CSVLines[i].ParseIntoArray(temp_array, CSVDelimeters, 1);
            parsedCSV.Add(temp_array);
        }
        // Each row consists of a job details. Here we are just interested in extracting the NodeList assigned to the job.
        // e.g. nid[001060,001069,001235-001240,002164-002178,002536-002565,002714-002728,002789-002818] or just nid007832
        FString TmpString = "";
        int startNode = 0;
        int endNode = 0;
        TArray<INT> node_array;
        for (int i = 0; i < parsedCSV.Num(); i++) {// for all the rows
            for (int j = 0; j < parsedCSV[i].Num(); j++) {// for all the colums
                TmpString = parsedCSV[i][j];
                //Check if this is the node_id field?
                if (TmpString.Contains(TEXT("nid"), ESearchCase::CaseSensitive)) {
                    UE_LOG(LogTemp, Log, TEXT("%s"), *TmpString.Mid(3));
                    node_array.Empty();
                    startNode = 0;
                    endNode = 0;
                    temp_array.Empty();// empty the list of elements in NodeList field
                    TmpString.ParseIntoArray(temp_array, CSVDelimeters, 4);// parse the NodeList field
                    for (int k = 0; k < temp_array.Num(); k++) {// for all elements in NodeList field
                       // UE_LOG(LogTemp, Log, TEXT("%s"), *temp_array[k]);
                        //if element contains '-' then do further parsing of the range
                        if (temp_array[k].Contains(TEXT("-"))) {
                            temp_array2.Empty();
                            temp_array[k].ParseIntoArray(temp_array2, CSVDelimeters, 5);
                            //start-end node_ids
                            if (temp_array2.Num() == 2) {
                                startNode=FCString::Atoi(*temp_array2[0]);
                                endNode=FCString::Atoi(*temp_array2[1]);
                                //UE_LOG(LogTemp, Log, TEXT("Start node:%s to End node:%s"), *temp_array2[0], *temp_array2[1]);
                                // add the range of node_ids to the list
                                for (int l = startNode; l <= endNode; l++) {node_array.Add(l);}
                            }//if: start-end node_ids
                        }//if: node_ids given in a range
                        else {// it is an individual node
                            startNode = FCString::Atoi(*temp_array[k]);
                            if (startNode > 0)
                                node_array.Add(startNode);
                        }//else
                    }//for : k
                    //Check by printing
                    /*UE_LOG(LogTemp, Log, TEXT("Total nodes:%i"), node_array.Num());
                    for (int m = 0; m < node_array.Num(); m++) {
                        UE_LOG(LogTemp, Log, TEXT("%i"), node_array[m]);
                    }*/

                    // The list of assigned nodes to a single job is now contained in node_array
                    break;// No need to process anything else from this job (row)
                }//if: NodeList field
            }// for : j
            UE_LOG(LogTemp, Log, TEXT("%s"), "\n");
        }// for : i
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

/*
Used for propagating cabinet-gpu-data.json
//FilePath = TEXT("C:/Users/ziftikha/UnrealProjects/ue5/ornl/exadigitue5/JSONConfig/lumi/cabinet-gpu-data.json");
*/
void UGeneralDataComponent::PropagateFileDataTestCase1(AMultiContainer* Cluster, TSharedPtr<FJsonObject> Data)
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



/*
Used for propagating slurm-test.json. Progation till Tray level.
*/
void UGeneralDataComponent::PropagateFileDataTestCase2(AMultiContainer* Cluster, TSharedPtr<FJsonObject> Data)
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
                        TSharedPtr<FJsonObject> ChassisData = ChildValue->AsObject();
                        if (ChassisData)
                        {
                            FString NodeXName = "";
                            FString ChassisName = "";
                            FString SlotName = "";
                            TArray<TSharedPtr<FJsonValue>> NodeArray = ChassisData->GetArrayField("name");
                            UE_LOG(LogTemp, Log, TEXT("Subarray: %i elements"), NodeArray.Num());
                            for (int32 index = 0; index < NodeArray.Num(); index++) {
                                NodeXName = NodeArray[index]->AsString();
                                ChassisName = NodeXName.Mid(5, 2);
                                SlotName = NodeXName.Mid(8, 1);
                                FString NCardName = NodeXName.Mid(10, 1);
                                FString NControlNName = NodeXName.Mid(12, 1);

                                UE_LOG(LogTemp, Log, TEXT("node=%s is Cabinet=%s, Chassis=%s, Slot=%s, Node Card=%s, Node Controller=%s"), *NodeXName, *CabinetName, *ChassisName, *SlotName, *NCardName, *NControlNName);
                            }

                            int32 JobId = ChassisData->GetIntegerField("jobid");
                            UE_LOG(LogTemp, Log, TEXT("Tray: %s | Job ID: %d"), *NodeXName, JobId);

                            TArray<AActor*> AttachedActors;
                            Cluster->GetAttachedActors(AttachedActors);

                            for (auto* Actor : AttachedActors)
                            {
                                if (Actor)
                                {
                                    AMultiContainer* CabinetActor = Cast<AMultiContainer>(Actor);
                                    if (CabinetActor && CabinetActor->ComponentName == CabinetName)
                                    {
                                        TArray<AActor*> ChassisActors;
                                        CabinetActor->GetAttachedActors(ChassisActors);

                                        for (auto* ChassisActor : ChassisActors)
                                        {
                                            if (ChassisActor)
                                            {
                                                AMultiContainer* ChassisActorCast = Cast<AMultiContainer>(ChassisActor);
                                                if (ChassisActorCast && ChassisActorCast->ComponentName == ChassisName)
                                                {
                                                    FText JobIdText = FText::FromString(FString::FromInt(JobId));
                                                    ChassisActorCast->OnUpdateDataDisplay(JobIdText);

                                                    UE_LOG(LogTemp, Log, TEXT("Updated Chassis Actor: %s with Job ID: %d"), *ChassisName, JobId);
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

/*
Used for propagating slurm-test.json
*/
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
                            FString NodeXName = "";
                            FString ChassisName = "";
                            FString ChassisName2 = "";
                            FString ChassisDirection = "";
                            FString SlotName = "";
                            FString SlotName2 = "";
                            FString NodeName2 = "";
                            FString TrayName = "";
                            int32 ChassisNum = 9999;
                            int32 SlotNum = 9999;
                            int32 NodeNum = 9999;
                            int32 JobId = 0;
                            TArray<TSharedPtr<FJsonValue>> NodeArray = TrayData->GetArrayField("name");
                            UE_LOG(LogTemp, Log, TEXT("Subarray: %i elements"), NodeArray.Num());
                            for (int32 index = 0; index < NodeArray.Num(); index++) {
                                NodeXName = NodeArray[index]->AsString();
                                ChassisName = NodeXName.Mid(5, 2);
                                ChassisNum = FCString::Atoi(*NodeXName.Mid(6, 1));
                                ChassisName2 = "chassis";
                                ChassisName2.Append(FString::FromInt(ChassisNum+1));
                                SlotName = NodeXName.Mid(7, 2);
                                SlotNum = FCString::Atoi(*NodeXName.Mid(8, 1));
                                SlotName2 = "blade";
                                SlotName2.Append(FString::FromInt(SlotNum));
                                FString NCardName = NodeXName.Mid(10, 1);
                                NodeNum = FCString::Atoi(*NCardName);
                                NodeName2 = "node";
                                NodeName2.Append(FString::FromInt(NodeNum+1));
                                FString NControlNName = NodeXName.Mid(12, 1);

                                UE_LOG(LogTemp, Log, TEXT("XNode=%s is Cabinet=%s, Chassis=%s:#=%d:%s, Slot=%s:#=%d:%s, Node Card=%s:%s, Node Controller=%s"), *NodeXName, *CabinetName, *ChassisName, ChassisNum, *ChassisName2, *SlotName, SlotNum, *SlotName2, *NCardName, *NodeName2, *NControlNName);
                                //On which Tray does the chassis is located?
                                switch (ChassisNum)
                                {
                                case 0:
                                case 1:
                                    TrayName = "tray1";
                                    break;
                                case 2:
                                case 3:
                                    TrayName = "tray2";
                                    break;
                                case 4:
                                case 5:
                                    TrayName = "tray3";
                                    break;
                                case 6:
                                case 7:
                                    TrayName = "tray4";
                                    break;
                                default:
                                    break;
                                }
                                 //On which side is the chassis located?
                                switch (ChassisNum)
                                {
                                case 0:
                                case 2:
                                case 4:
                                case 6:
                                    ChassisDirection = "chassis-left";
                                    break;
                                case 1:
                                case 3:
                                case 5:
                                case 7:
                                    ChassisDirection = "chassis-right";;
                                    break;
                                default:
                                    break;
                                }

                                JobId = TrayData->GetIntegerField("jobid");
                                UE_LOG(LogTemp, Log, TEXT("Tray: %s | Job ID: %d"), *TrayName, JobId);
                                FText JobIdText = FText::FromString(FString::FromInt(JobId));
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
                                            UE_LOG(LogTemp, Log, TEXT("Actors found for Cabinet: %s"), *CabinetName);
                                            //Get the Trays in the cabinet
                                            for (auto* TrayActor : TrayActors)
                                            {
                                                if (TrayActor)
                                                {   //Find the right tray
                                                    AMultiContainer* TrayActorCast = Cast<AMultiContainer>(TrayActor);
                                                    if (TrayActorCast && TrayActorCast->ComponentName == TrayName)
                                                    {
                                                        TArray<AActor*> ChassisDirActors;
                                                        TrayActor->GetAttachedActors(ChassisDirActors);
                                                        UE_LOG(LogTemp, Log, TEXT("Actors found for Tray: %s"), *TrayName);
                                                        //Get the Chassis types in the cabinet
                                                        for (auto* ChassisDirActor : ChassisDirActors)
                                                        {
                                                            if (ChassisDirActor)
                                                            {
                                                                AMultiContainer* ChassisDirActorCast = Cast<AMultiContainer>(ChassisDirActor);
                                                                if (ChassisDirActorCast && ChassisDirActorCast->ComponentName == ChassisDirection)
                                                                {
                                                                    // GO down to the correct chassis type now
                                                                    TArray<AActor*> ChassisActors;
                                                                    ChassisDirActor->GetAttachedActors(ChassisActors);
                                                                    UE_LOG(LogTemp, Log, TEXT("Actors found for Chassis type: %s"), *ChassisDirection);
                                                                    //Get the Chassis in the cabinet
                                                                    for (auto* ChassisActor : ChassisActors)
                                                                    {
                                                                        if (ChassisActor)
                                                                        {
                                                                            AMultiContainer* ChassisActorCast = Cast<AMultiContainer>(ChassisActor);
                                                                            if (ChassisActorCast && ChassisActorCast->ComponentName == SlotName2)
                                                                            {
                                                                                // GO down to the right chassis number now
                                                                                TArray<AActor*> BladeActors;
                                                                                ChassisActor->GetAttachedActors(BladeActors);
                                                                                UE_LOG(LogTemp, Log, TEXT("Actors found for Chassis: %s:%s"), *SlotName, *SlotName2);
                                                                                for (auto* BladeActor : BladeActors)
                                                                                {
                                                                                    if (BladeActor)
                                                                                    {
                                                                                        AMultiContainer* BladeActorCast = Cast<AMultiContainer>(BladeActor);
                                                                                        if (BladeActorCast && BladeActorCast->ComponentName == NodeName2)
                                                                                        {
                                                                                            TArray<AActor*> NodeActors;
                                                                                            BladeActor->GetAttachedActors(NodeActors);
                                                                                            UE_LOG(LogTemp, Log, TEXT("Actors found for Blade: %s"), *NodeName2);       
                                                                                            
                                                                                            BladeActorCast->OnUpdateDataDisplay(JobIdText);
                                                                                            UE_LOG(LogTemp, Log, TEXT("Updated Blade Actor: %s with Job ID: %d"), *NodeName2, JobId);    
                                                                                            BladeActorCast->ColorDataDisplay(JobId);
                                                                                        }//if valid Blade        
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        UE_LOG(LogTemp, Warning, TEXT("No Actors found for Blade: %s"), *SlotName2);
                                                                                    }
            
                                                                                }//for BladeActor
                                                                                ChassisActorCast->OnUpdateDataDisplay(JobIdText);
                                                                                UE_LOG(LogTemp, Log, TEXT("Updated Chassis Actor: %s:%s with Job ID: %d"), *SlotName, *SlotName2, JobId);

                                                                            }//if valid Chassis
                                                                        }
                                                                        else
                                                                        {
                                                                            UE_LOG(LogTemp, Warning, TEXT("No Actors found for Chassis: %s"), *ChassisName);
                                                                        }
                                                                    }//for ChassisActor
                                                                    ChassisDirActorCast->OnUpdateDataDisplay(JobIdText);
                                                                    UE_LOG(LogTemp, Log, TEXT("Updated ChassisType: %s with Job ID: %d"), *ChassisDirection, JobId);
                                                                }//if valid ChassisDirection
                                                            }
                                                            else
                                                            {
                                                                UE_LOG(LogTemp, Warning, TEXT("No Actors found for Chassis type: %s"), *ChassisDirection);
                                                            }

                                                        }//for ChassisDirActor
                                                        TrayActorCast->OnUpdateDataDisplay(JobIdText);
                                                        UE_LOG(LogTemp, Log, TEXT("Updated Tray Actor: %s with Job ID: %d"), *TrayName, JobId);
                                                    }//if valid Tray
                                                }
                                                else
                                                {
                                                    UE_LOG(LogTemp, Warning, TEXT("No Actors found for tray: %s"), *TrayName);
                                                }

                                            }//for TrayActor
                                        }
                                        else
                                        {
                                            UE_LOG(LogTemp, Warning, TEXT("No Actors found for cabinet: %s. Current cabinet is:%s"), *CabinetName, *(CabinetActor->ComponentName));
                                        }
                                    }
                                }
                            }//for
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