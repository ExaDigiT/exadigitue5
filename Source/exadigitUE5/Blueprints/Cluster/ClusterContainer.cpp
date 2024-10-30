#include "ClusterContainer.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Json.h"
#include "JsonUtilities.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "UObject/ConstructorHelpers.h"
#include "Materials/Material.h"

// Sets default values
AClusterContainer::AClusterContainer()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

    LoadFromJSON("cluster.json");
}

// Custom initialization function to set the FilePath and initialize the component
void AClusterContainer::InitializeComponent(const FString& InFilePath, const FString& CompName) 
{
    RefFilePath = InFilePath; // Set the FilePath property
    ComponentName = CompName;

    // Set delay duration in seconds
    float DelayDuration = 0.01f;

    // Set up a timer to call the delayed function
    FTimerHandle TimerHandle;
    GetWorld()->GetTimerManager().SetTimer(TimerHandle, FTimerDelegate::CreateLambda([this]()
        {
            // Had a glitch where infinite meshes could be created
            // added small time delay to prevent this
            LoadFromJSON(RefFilePath); // Load JSON data using the FilePath
            //CreateMesh(); // Create mesh based on loaded data
        }), DelayDuration, false); // false for single execution, not looping
}

// Called when the game starts or when spawned
void AClusterContainer::BeginPlay()
{
	Super::BeginPlay();
}

// Called every frame
void AClusterContainer::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AClusterContainer::LoadFromJSON(FString FilePath)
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
                //GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Green, TEXT("Successfully Loaded JSON and Parsed Data"));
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

void AClusterContainer::ParseJSON(TSharedPtr<FJsonObject> JsonObject)
{
    // Parse and spawn child components
    // Want to go through each child in json list, then add to a list of child component structs

    // Verify children are specified in Json 
    if (JsonObject->HasField("self"))
    {
        const TSharedPtr<FJsonObject> SelfObject = JsonObject->GetObjectField("self");

        // Validate if the "dimensions" field exists within the "self" object
        if (SelfObject->HasField("dimensions"))
        {
            const TSharedPtr<FJsonObject> DimensionsObject = SelfObject->GetObjectField("dimensions");
            Dimensions.X = DimensionsObject->GetNumberField("width");
            Dimensions.Y = DimensionsObject->GetNumberField("height");
            Dimensions.Z = DimensionsObject->GetNumberField("depth");
        }
    }
    const TArray<TSharedPtr<FJsonValue>>* ChildArray;
    if (JsonObject->TryGetArrayField("children", ChildArray))
    {
        // Ensure ChildComponents array is cleared before adding new components
        ChildComponents.Empty();
        for (const auto& Child : *ChildArray)
        {
            FAClusterChildComponent ChildComponent;
            TSharedPtr<FJsonObject> ChildData = Child->AsObject();

            if (ChildData != nullptr)
            {
                ChildComponent.Name = ChildData->GetStringField("name");
                ChildComponent.Reference = ChildData->GetStringField("reference");

                const TSharedPtr<FJsonObject> PositionObject = ChildData->GetObjectField("position");
                ChildComponent.Position.X = PositionObject->GetNumberField("x");
                ChildComponent.Position.Y = PositionObject->GetNumberField("y");
                ChildComponent.Position.Z = PositionObject->GetNumberField("z");

                const TSharedPtr<FJsonObject> RotationObject = ChildData->GetObjectField("rotation");
                ChildComponent.Rotation.Pitch = RotationObject->GetNumberField("pitch");
                ChildComponent.Rotation.Yaw = RotationObject->GetNumberField("yaw");
                ChildComponent.Rotation.Roll = RotationObject->GetNumberField("roll");

                ChildComponents.Add(ChildComponent);
            }
        }
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("Could not find 'children' field in JSON."));
    }

    // Log the contents of the ChildComponents array to verify it was populated correctly
    for (const FAClusterChildComponent& ChildComponent : ChildComponents)
    {
        UE_LOG(LogTemp, Log, TEXT("Child Component: name = %s, reference = %s, position = (%f, %f, %f), rotation = (%f, %f, %f)"),
            *ChildComponent.Name,
            *ChildComponent.Reference,
            ChildComponent.Position.X, ChildComponent.Position.Y, ChildComponent.Position.Z,
            ChildComponent.Rotation.Pitch, ChildComponent.Rotation.Yaw, ChildComponent.Rotation.Roll
        );
    }
}
