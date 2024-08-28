#include "ClusterComponent.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Json.h"
#include "JsonUtilities.h"

// Sets default values
AClusterComponent::AClusterComponent()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AClusterComponent::BeginPlay()
{
	Super::BeginPlay();

}

//void AClusterComponent::SpawnChildren(const FAClusterChildComponent& ChildComponent)
//{
//    ChildComponent.
//}

// Called every frame
void AClusterComponent::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AClusterComponent::LoadFromJSON(FString FilePath)
{
    // Convert the relative path to a full absolute path
    FString FullPath = FPaths::ConvertRelativePathToFull(FPaths::ProjectDir() + "JSONConfig/" + FilePath);

    // Log the name of the actor and the file being loaded
    UE_LOG(LogTemp, Log, TEXT("Actor %s is loading JSON from: %s"), *GetName(), *FullPath);

    FString JSONContent;

    // Log the full path being used
    UE_LOG(LogTemp, Log, TEXT("Attempting to load JSON file from: %s"), *FullPath);

    if (FPaths::FileExists(FullPath))
    {
        UE_LOG(LogTemp, Log, TEXT("Found JSON file at: %s"), *FullPath);

        if (FFileHelper::LoadFileToString(JSONContent, *FullPath))
        {
            UE_LOG(LogTemp, Log, TEXT("Successfully loaded JSON content from file."));
            TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(JSONContent);
            TSharedPtr<FJsonObject> JsonObject;

            if (FJsonSerializer::Deserialize(Reader, JsonObject) && JsonObject.IsValid())
            {
                ParseJSON(JsonObject);
                GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Green, TEXT("Successfully Loaded JSON and Parsed Data"));
                UE_LOG(LogTemp, Log, TEXT("Successfully Loaded and Parsed JSON data."));
            }
            else
            {
                GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, TEXT("Failed to parse JSON content."));
                UE_LOG(LogTemp, Error, TEXT("Failed to parse JSON content."));
            }
        }
        else
        {
            GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, TEXT("Failed to load JSON content from file."));
            UE_LOG(LogTemp, Error, TEXT("Failed to load JSON content from file: %s"), *FullPath);
        }
    }
    else
    {
        GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, TEXT("JSON file not found."));
        UE_LOG(LogTemp, Error, TEXT("JSON file not found at: %s"), *FullPath);
    }
}

void AClusterComponent::ParseJSON(TSharedPtr<FJsonObject> JsonObject)
{
    // Parse and spawn child components
    // Want to go through each child in json list, then add to a list of child component structs

    // Verify children are specified in Json 
    const TSharedPtr<FJsonObject> DimensionsObject = JsonObject->GetObjectField("Self")->GetObjectField("Dimensions");
    Dimensions.X = DimensionsObject->GetNumberField("Width");
    Dimensions.Y = DimensionsObject->GetNumberField("Height");
    Dimensions.Z = DimensionsObject->GetNumberField("Depth");

    const TArray<TSharedPtr<FJsonValue>>* ChildArray;
    if (JsonObject->TryGetArrayField("Children", ChildArray))
    {
        for (const auto& Child : *ChildArray)
        {
            FAClusterChildComponent ChildComponent;
            TSharedPtr<FJsonObject> ChildData = Child->AsObject();

            if (ChildData != nullptr)
            {
                ChildComponent.Name = ChildData->GetStringField("Name");
                ChildComponent.Reference = ChildData->GetStringField("Reference");

                const TSharedPtr<FJsonObject> PositionObject = ChildData->GetObjectField("Position");
                ChildComponent.Position.X = PositionObject->GetNumberField("X");
                ChildComponent.Position.Y = PositionObject->GetNumberField("Y");
                ChildComponent.Position.Z = PositionObject->GetNumberField("Z");

                const TSharedPtr<FJsonObject> RotationObject = ChildData->GetObjectField("Rotation");
                ChildComponent.Rotation.Pitch = RotationObject->GetNumberField("Pitch");
                ChildComponent.Rotation.Yaw = RotationObject->GetNumberField("Yaw");
                ChildComponent.Rotation.Roll = RotationObject->GetNumberField("Roll");

                ChildComponents.Add(ChildComponent);
            }
        }
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("Could not find 'Children' field in JSON."));
    }


    // Log the contents of the ChildComponents array to verify it was populated correctly
    for (const FAClusterChildComponent& ChildComponent : ChildComponents)
    {
        UE_LOG(LogTemp, Log, TEXT("Child Component: Name = %s, Reference = %s, Position = (%f, %f, %f), Rotation = (%f, %f, %f)"),
            *ChildComponent.Name,
            *ChildComponent.Reference,
            ChildComponent.Position.X, ChildComponent.Position.Y, ChildComponent.Position.Z,
            ChildComponent.Rotation.Pitch, ChildComponent.Rotation.Yaw, ChildComponent.Rotation.Roll
        );
    }

}
