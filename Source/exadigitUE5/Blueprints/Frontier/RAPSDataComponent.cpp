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
#include "Engine/Engine.h"
#include "Misc/OutputDeviceDebug.h"
#include "Logging/LogMacros.h"


// Sets default values for this component's properties
URAPSDataComponent::URAPSDataComponent()
{
    // Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
    // off to improve performance if you don't need them.
    PrimaryComponentTick.bCanEverTick = true;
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
        if (Verb == TEXT("POST"))
        {
            Request->SetHeader(TEXT("Content-Type"), TEXT("application/json"));
            Request->SetContentAsString(RequestBody);
        }
        GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Yellow, FString::Printf(TEXT("Query: %s %s"), *Verb, *(ApiBase + Url)));
        return Request;
    }
}

void URAPSDataComponent::RunSimulation()
{
    using namespace RAPSDataComponentHelpers;
    bool bSuccess;
    FString InfoMessage;

    UE_LOG(LogTemp, Log, TEXT("RunSimulation CALLED"));

    FString Token = UBlueprintInterfaceLibrary::ReadStringFromFile(UBlueprintInterfaceLibrary::ResolvePath(this->TokenPath), bSuccess, InfoMessage);
    if (!bSuccess)
    {
        GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, InfoMessage);
        return;
    }

    // Debugging, check that token is being generated
    UE_LOG(LogTemp, Log, TEXT("Token: %s"), *Token);

    // Create JSON body for the POST request
    TSharedPtr<FJsonObject> JsonObject = MakeShareable(new FJsonObject);
    JsonObject->SetStringField(TEXT("start"), "2024-05-21T13:40:18.267Z");
    JsonObject->SetStringField(TEXT("end"), "2024-05-21T13:40:18.267Z");

    TSharedPtr<FJsonObject> SchedulerObject = MakeShareable(new FJsonObject);
    SchedulerObject->SetBoolField(TEXT("enabled"), false);
    SchedulerObject->SetStringField(TEXT("jobs_mode"), "random");

    TArray<TSharedPtr<FJsonValue>> JobsArray;
    TSharedPtr<FJsonObject> JobObject = MakeShareable(new FJsonObject);
    JobObject->SetStringField(TEXT("name"), "Job1");
    JobObject->SetNumberField(TEXT("allocation_nodes"), 0);
    JobObject->SetStringField(TEXT("time_submission"), "2024-05-21T13:40:18.267Z");
    JobObject->SetStringField(TEXT("time_limit"), "P3D");
    JobObject->SetNumberField(TEXT("cpu_util"), 0);
    JobObject->SetNumberField(TEXT("gpu_util"), 0);

    TArray<TSharedPtr<FJsonValue>> CpuTraceArray;
    CpuTraceArray.Add(MakeShareable(new FJsonValueNumber(0)));
    JobObject->SetArrayField(TEXT("cpu_trace"), CpuTraceArray);

    TArray<TSharedPtr<FJsonValue>> GpuTraceArray;
    GpuTraceArray.Add(MakeShareable(new FJsonValueNumber(0)));
    JobObject->SetArrayField(TEXT("gpu_trace"), GpuTraceArray);

    JobObject->SetStringField(TEXT("end_state"), "COMPLETED");
    JobsArray.Add(MakeShareable(new FJsonValueObject(JobObject)));
    SchedulerObject->SetArrayField(TEXT("jobs"), JobsArray);

    SchedulerObject->SetNumberField(TEXT("seed"), 0);
    SchedulerObject->SetNumberField(TEXT("num_jobs"), 0);
    JsonObject->SetObjectField(TEXT("scheduler"), SchedulerObject);

    TSharedPtr<FJsonObject> CoolingObject = MakeShareable(new FJsonObject);
    CoolingObject->SetBoolField(TEXT("enabled"), false);
    JsonObject->SetObjectField(TEXT("cooling"), CoolingObject);

    FString RequestBody;
    TSharedRef<TJsonWriter<>> Writer = TJsonWriterFactory<>::Create(&RequestBody);
    FJsonSerializer::Serialize(JsonObject.ToSharedRef(), Writer);

    // Create the HTTP request
    TSharedPtr<IHttpRequest> Request = MakeRAPSRequest(Token, TEXT("/frontier/simulation/run"), TEXT("POST"), RequestBody);
    Request->OnProcessRequestComplete().BindUObject(this, &URAPSDataComponent::OnRunSimulationResponse);
    Request->ProcessRequest();
}

void URAPSDataComponent::OnRunSimulationResponse(FHttpRequestPtr Request, FHttpResponsePtr Response, bool bWasSuccessful)
{
    if (!bWasSuccessful || !Response.IsValid())
    {
        GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, TEXT("Failed to run simulation"));
        return;
    }

    int32 ResponseCode = Response->GetResponseCode();
    FString ResponseContent = Response->GetContentAsString();

    switch (ResponseCode)
    {
    case 200:
        GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Green, TEXT("Simulation started successfully"));
        // Handle the successful response here ...
        
        break;

    case 422:
        GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, TEXT("Validation error: Check the parameters"));
        break;

    default:
        GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, FString::Printf(TEXT("Unexpected error: %d"), ResponseCode));
        break;
    }
}

void URAPSDataComponent::GetSimulationList()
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

    TSharedPtr<IHttpRequest> Request = MakeRAPSRequest(Token, TEXT("/frontier/simulation/list"));
    Request->OnProcessRequestComplete().BindUObject(this, &URAPSDataComponent::OnGetSimulationListResponse);
    Request->ProcessRequest();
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

void URAPSDataComponent::GetCoolingCdu(const FString& SimulationId, const FString& Start, const FString& End)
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

    FString Url = FString::Printf(TEXT("/frontier/simulation/%s/cooling/cdu?start=%s&end=%s"), *SimulationId, *Start, *End);
    TSharedPtr<IHttpRequest> Request = MakeRAPSRequest(Token, Url);
    Request->OnProcessRequestComplete().BindUObject(this, &URAPSDataComponent::OnGetCoolingCduResponse);
    Request->ProcessRequest();
}

void URAPSDataComponent::GetSchedulerJobs(const FString& SimulationId, const FString& Start, const FString& End)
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

    FString Url = FString::Printf(TEXT("/frontier/simulation/%s/scheduler/jobs?start=%s&end=%s"), *SimulationId, *Start, *End);
    TSharedPtr<IHttpRequest> Request = MakeRAPSRequest(Token, Url);
    Request->OnProcessRequestComplete().BindUObject(this, &URAPSDataComponent::OnGetSchedulerJobsResponse);
    Request->ProcessRequest();
}

void URAPSDataComponent::GetSchedulerSystemStats(const FString& SimulationId, const FString& Start, const FString& End)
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

    FString Url = FString::Printf(TEXT("/frontier/simulation/%s/scheduler/system?start=%s&end=%s"), *SimulationId, *Start, *End);
    TSharedPtr<IHttpRequest> Request = MakeRAPSRequest(Token, Url);
    Request->OnProcessRequestComplete().BindUObject(this, &URAPSDataComponent::OnGetSchedulerSystemStatsResponse);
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

    HandleResponseCode(ResponseCode, ResponseContent);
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

    switch (ResponseCode)
    {
    case 200:
        GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Green, TEXT("Successfully retrieved simulation"));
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

void URAPSDataComponent::OnGetCoolingCduResponse(FHttpRequestPtr Request, FHttpResponsePtr Response, bool bWasSuccessful)
{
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
        GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Green, TEXT("Successfully retrieved cooling CDU data"));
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

void URAPSDataComponent::HandleResponseCode(int32 ResponseCode, const FString& ResponseContent)
{
    switch (ResponseCode)
    {
    case 200:
        PopulateSimulationQueueFromJson(ResponseContent);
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

void URAPSDataComponent::PopulateSimulationQueueFromJson(const FString& JsonString)
{
    TSharedPtr<FJsonObject> JsonObject;
    TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(JsonString);

    if (FJsonSerializer::Deserialize(Reader, JsonObject) && JsonObject.IsValid())
    {
        const TArray<TSharedPtr<FJsonValue>>* JsonResults;
        if (JsonObject->TryGetArrayField(TEXT("results"), JsonResults))
        {
            for (auto& JsonValue : *JsonResults)
            {
                TSharedPtr<FJsonObject> JsonResultObject = JsonValue->AsObject();
                if (JsonResultObject.IsValid())
                {
                    FSimulationResult Result;
                    FJsonObjectConverter::JsonObjectToUStruct(JsonResultObject.ToSharedRef(), &Result, 0, 0);
                    SimulationQueue.Add(Result);
                }
            }
        }
    }
}
