#include "ClusterComponent.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Json.h"
#include "JsonUtilities.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "UObject/ConstructorHelpers.h"
#include "Materials/Material.h"
#include "TimerManager.h"
#include "Engine/World.h"

// Sets default values
AClusterComponent::AClusterComponent()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

    // Initialize Mesh Component
    MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
    MeshComponent->SetupAttachment(RootComponent);

    // Load a generic cube mesh from Engine content
    static ConstructorHelpers::FObjectFinder<UStaticMesh> GenericCubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));

    if (GenericCubeMesh.Succeeded())
    {
        MeshComponent->SetStaticMesh(GenericCubeMesh.Object);  // Assign the generic cube mesh
        MeshComponent->SetRelativeScale3D(FVector(1.0f));      // Set default scale to 1
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("Failed to load the generic cube mesh! Please check the asset path."));
    }
}

// Custom initialization function to set the FilePath and initialize the component
void AClusterComponent::InitializeComponent(const FString& InFilePath, const FString& CompName)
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
            CreateMesh(); // Create mesh based on loaded data
        }), DelayDuration, false); // false for single execution, not looping
}

// Called when the game starts or when spawned
void AClusterComponent::BeginPlay()
{
	Super::BeginPlay();
}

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

void AClusterComponent::ParseJSON(TSharedPtr<FJsonObject> JsonObject)
{
    // Parse and spawn child components
    // Want to go through each child in json list, then add to a list of child component structs

    // Verify children are specified in Json 
    const TSharedPtr<FJsonObject> DimensionsObject = JsonObject->GetObjectField("self")->GetObjectField("dimensions");
    Dimensions.X = DimensionsObject->GetNumberField("width");
    Dimensions.Y = DimensionsObject->GetNumberField("height");
    Dimensions.Z = DimensionsObject->GetNumberField("depth");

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

void AClusterComponent::CreateMesh()
{
    if (!MeshComponent || !MeshComponent->GetStaticMesh())
    {
        UE_LOG(LogTemp, Error, TEXT("MeshComponent or StaticMesh is invalid! Cannot create mesh."));
        return;
    }

    // Use the parsed dimensions from the JSON to scale the mesh
    FVector MeshDimensions = FVector(Dimensions.X, Dimensions.Y, Dimensions.Z);

    // Check for valid scale to prevent potential issues
    if (MeshDimensions.X <= 0 || MeshDimensions.Y <= 0 || MeshDimensions.Z <= 0)
    {
        UE_LOG(LogTemp, Error, TEXT("Invalid dimensions provided in JSON! Dimensions must be greater than zero."));
        return;
    }

    // Adjust the scale of the cube mesh to match the desired dimensions
    MeshComponent->SetWorldScale3D(MeshDimensions);

    UE_LOG(LogTemp, Log, TEXT("Mesh scaled with dimensions: (%f, %f, %f)"), Dimensions.X, Dimensions.Y, Dimensions.Z);
}
