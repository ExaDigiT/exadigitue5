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
    TSharedPtr<IHttpRequest> MakeRAPSRequest(FString Token, FString Url)
    {
        // Docs for API available at: https://obsidian.ccs.ornl.gov/exadigit/api/docs
        FString ApiBase = TEXT("https://obsidian.ccs.ornl.gov/exadigit/api");
        FHttpModule& HttpModule = FHttpModule::Get();
        TSharedPtr<IHttpRequest> request = HttpModule.CreateRequest();
        request->SetVerb(TEXT("GET"));
        request->SetHeader(TEXT("Authorization"), TEXT("Bearer ") + Token);
        request->SetURL(ApiBase + Url);
        GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Yellow, FString::Printf(TEXT("Query: %s"), *(ApiBase + Url)));
        return request;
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

    TSharedPtr<IHttpRequest> Request = MakeRAPSRequest(Token, TEXT("/simulations"));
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

    HandleResponseCode(ResponseCode, ResponseContent);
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
