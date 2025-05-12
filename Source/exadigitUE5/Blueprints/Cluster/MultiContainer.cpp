#include "MultiContainer.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Json.h"
#include "JsonUtilities.h"
#include "Components/StaticMeshComponent.h"
#include "Components/InputComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Engine/LocalPlayer.h"
#include "Engine/EngineTypes.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "UObject/ConstructorHelpers.h"
#include "Materials/Material.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "../../Utils/ColorUtils.h"
#include "GameFramework/PlayerController.h"

// Sets default values
AMultiContainer::AMultiContainer()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

    // Initialize variables
    RefFilePath = TEXT("cluster.json");
    ComponentName = TEXT("cluster");
    Dimensions = FVector::ZeroVector;
    Position = FVector::ZeroVector;
    Rotation = FVector::ZeroVector;
    isPhysical = false;
    areChildrenSpawned = false;

    // Initialize static mesh component
    ClusterMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ClusterMesh"));
    ClusterMesh->SetupAttachment(RootComponent);
    
    // Set initial visibility to false (won't be rendered)
    ClusterMesh->SetVisibility(false);

    // Disable collision so it's not interactable
    ClusterMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    // Optional: Disable ticking if the actor doesn't need to update every frame
    PrimaryActorTick.bCanEverTick = false;

    // Find the cube static mesh in the engine's content
    static ConstructorHelpers::FObjectFinder<UStaticMesh> GenericCubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));

    if (GenericCubeMesh.Succeeded())
    {
        ClusterMesh->SetStaticMesh(GenericCubeMesh.Object);  // Assign the generic cube mesh
        ClusterMesh->SetWorldScale3D(FVector(1.0f));      // Set default scale to 1
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("Failed to load the generic cube mesh! Please check the asset path."));
    }
}

// Custom initialization function to set the FilePath and initialize the component
void AMultiContainer::InitializeComponent(const FString& InFilePath, const FString& CompName)
{
    RefFilePath = InFilePath; // Set the FilePath property
    ComponentName = CompName;

    //GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Green, FString::Printf(TEXT("IsPhysical Original Value: %s"), isPhysical ? TEXT("true") : TEXT("false")));
    // Set delay duration in seconds
    float DelayDuration = 0.01f;

    LoadFromJSON(RefFilePath); // Load JSON data using the FilePath

    if (isPhysical)
    {
        // Set up a timer to call the delayed function
        FTimerHandle TimerHandle;
        GetWorld()->GetTimerManager().SetTimer(TimerHandle, FTimerDelegate::CreateLambda([this]()
            {
                // Had a glitch where infinite meshes could be created
                // added small time delay to prevent this
                ModifyMesh(); // Create mesh based on loaded data
                
                // Set visibility to true so it's rendered
                ClusterMesh->SetVisibility(true);

                // Enable collision so it can be interacted with
                ClusterMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);

                // Optional: Enable ticking if the actor needs to update every frame
                PrimaryActorTick.bCanEverTick = true;

            }), DelayDuration, false); // false for single execution, not looping
    }
    else
    {
        //GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Red, TEXT("NOT PHYSICAL"));
        UE_LOG(LogTemp, Log, TEXT("NOT PHYSICAL"));

        for (const auto& Child : ChildComponents)
        {
            //GEngine->AddOnScreenDebugMessage(-1, 150.0f, FColor::Yellow, FString::Printf(TEXT("%s"), *Child.Name));
            UE_LOG(LogTemp, Log, TEXT("%s"), *Child.Name);
        }
    }
    
}

// Called when the game starts or when spawned
void AMultiContainer::BeginPlay()
{
	Super::BeginPlay();
    //InitializeComponent(RefFilePath, ComponentName);
    
    // //Add Input Mapping Context. Needs a Character/Pawn class
    if (APlayerController* PlayerController = Cast<APlayerController>(GetWorld()->GetFirstPlayerController()))  //(GetController()))
    {
        /*
        FURL url = FURL(NoInit);
        url.Map = "DialogueUILevel";
        url.Protocol = "unreal";
        if (GetWorld()->SetGameMode(url))
            GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red,
                TEXT("DialogueUILevel game mode loaded"));
        else
            GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, TEXT("game mode not loaded"));
        */

        EnableInput(PlayerController);
        if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
            ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer())) 
        {
            Subsystem->AddMappingContext(ClusterMappingContext, 0);
        }
        SetupPlayerInputComponent(InputComponent);
    }//
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("No controller found"));
    }
}



// Called to bind functionality to input. Needs a Character class
//
void AMultiContainer::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    //Super::SetupPlayerInputComponent(PlayerInputComponent);
    if (UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(PlayerInputComponent))
    {
        EnhancedInputComponent->BindAction(CreateAction, ETriggerEvent::Triggered, this, &AMultiContainer::CreateClstr);
        EnhancedInputComponent->BindAction(DestroyAction, ETriggerEvent::Triggered, this, &AMultiContainer::DestroyClstr);
    }

}
//

// Called every frame
void AMultiContainer::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
}


//
void AMultiContainer::CreateClstr(const FInputActionValue& Value)
{
    const bool currentValue = Value.Get<bool>();
    if (currentValue) {
        UE_LOG(LogTemp, Warning, TEXT("IA_Create triggered"));
        //CallBlueprintConstructChildren();
        /* FOutputDeviceNull ar;
        const FString command = FString::Printf(TEXT("Construct Children"));
        if (this) {
            this->CallFunctionByNameWithArguments(*command , ar, NULL, true);
        }
        else
            UE_LOG(LogTemp, Warning, TEXT("No actor found"));*/
        CreateClstr1();
    }
}

//
void AMultiContainer::DestroyClstr(const FInputActionValue& Value)
{
    const bool currentValue = Value.Get<bool>();
    if (currentValue) {
        UE_LOG(LogTemp, Warning, TEXT("IA_Destroy triggered"));
        //CallBlueprintDestroyChildren();
        DestroyClstr1();
    }
}

void AMultiContainer::CreateClstr1_Implementation()
{
}

void AMultiContainer::DestroyClstr1_Implementation()
{
}

//Work in progress
void AMultiContainer::CreateClstr2(AMultiContainer* Cluster)
{
    // Create cluster
    if (Cluster) { //blueprintActor
        TArray<AActor*> AttachedActors;
        Cluster->GetAttachedActors(AttachedActors);
        // Optionally, you can now iterate through the array and do something with each actor
        for (AActor* AttachedActor : AttachedActors)
        {
            Cluster->areChildrenSpawned = true;
            if (AttachedActor)
            {
                UE_LOG(LogTemp, Warning, TEXT("Attached Actor Name: %s"), *AttachedActor->GetName());
                // Do something with the attached actor, like accessing its components or properties
            }
        }//for all attached actors
        if (!this->areChildrenSpawned) 
        {
            FTransform SpawnLoc;
            FActorSpawnParameters SpawnInfo;
            SpawnLoc.SetRotation((FVector(1, 1, 1)).Rotation().Quaternion());
            SpawnLoc.SetScale3D(FVector(1, 1, 1));
            AActor* CurrentChild = GetWorld()->SpawnActor<AActor>(Cluster->StaticClass(), SpawnLoc, SpawnInfo);
            UE_LOG(LogTemp, Warning, TEXT("Spawned Child!"));
            //How to call InitializeComponent?
            CurrentChild->AttachToActor(Cluster, FAttachmentTransformRules::KeepWorldTransform);
            //Set color?
        }

    }//valid BP object


    /*
    TArray<AActor*> AttachedActors;
    Cluster->GetAttachedActors(AttachedActors);

    for (auto* Actor : AttachedActors)
    {
        if (Actor)
        {
            AMultiContainer* ActorCast = Cast<AMultiContainer>(Actor);
            if (ActorCast)
            {
                CreateClstr2(ActorCast);
                //CompActor->Spawn();
            }
        }

    }*/
}

//Work in progress
void AMultiContainer::DestroyClstr2(AMultiContainer* Cluster)
{
    TArray<AActor*> AttachedActors;
    Cluster->GetAttachedActors(AttachedActors);

    for (auto* Actor : AttachedActors)
    {
        if (Actor)
        {
            AMultiContainer* ActorCast = Cast<AMultiContainer>(Actor);
            if (ActorCast)
            {
                DestroyClstr2(ActorCast);
                ActorCast->Destroy();
            }
        }

    }
}

void AMultiContainer::LoadFromJSON(FString FilePath)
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



void AMultiContainer::ParseJSON(TSharedPtr<FJsonObject> JsonObject)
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

        isPhysical = true;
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
                ChildComponent.Type = ChildData->GetStringField("type");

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

void AMultiContainer::ModifyMesh()
{
    // Check if the Mesh pointer is valid before proceeding
    if (ClusterMesh == nullptr)
    {
        UE_LOG(LogTemp, Error, TEXT("Mesh component is null. Cannot modify mesh."));
        return;
    }

    // Check if the static mesh exists before attempting to scale
    if (ClusterMesh->GetStaticMesh())
    {
        FVector OriginalSize(100.0f, 100.0f, 100.0f); // The assumed default size of the mesh
        FVector TargetSize = FVector(Dimensions.X, Dimensions.Y, Dimensions.Z); // Target size from JSON dimensions

        // Ensure that dimensions are valid and non-zero
        if (TargetSize.IsNearlyZero())
        {
            UE_LOG(LogTemp, Warning, TEXT("Target dimensions are zero or nearly zero. Scaling aborted."));
            return;
        }

        // Get the parent's current scale (if any scaling is applied to the parent)
        FVector ParentScale = GetActorScale3D();

        // Inverse the parent's scale to neutralize its effect on the child
        FVector InverseParentScale = FVector(1.0f, 1.0f, 1.0f) / ParentScale;
        ClusterMesh->SetWorldScale3D(InverseParentScale);  // Neutralize parent's scale on the child

        // Calculate the scale factor to match the desired dimensions from the JSON
        FVector ScaleFactor = FVector(TargetSize.X / OriginalSize.X, TargetSize.Y / OriginalSize.Y, TargetSize.Z / OriginalSize.Z);

        // Now apply the correct scale based on the JSON dimensions
        ClusterMesh->SetWorldScale3D(ScaleFactor);

        // Update the bounds of the mesh to reflect the new scale
        ClusterMesh->UpdateBounds();

        // Log the applied scaling for debugging
        UE_LOG(LogTemp, Log, TEXT("Mesh scaled to match dimensions: (%f, %f, %f)"), TargetSize.X, TargetSize.Y, TargetSize.Z);
        FVector FinalScale = ClusterMesh->GetComponentScale();
        UE_LOG(LogTemp, Log, TEXT("Final Mesh Scale Factor: (%f, %f, %f)"), FinalScale.X, FinalScale.Y, FinalScale.Z);
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("No static mesh found to scale."));
    }
}


// Helper function to color the graphical object
void AMultiContainer::ColorDataDisplay(int jobId)
{
    // Check if the Mesh pointer is valid before proceeding
    if (ClusterMesh == nullptr)
    {
        UE_LOG(LogTemp, Error, TEXT("Mesh component is null. Cannot modify mesh."));
        return;
    }

    // Check if the static mesh exists before attempting to scale
    if (ClusterMesh->GetStaticMesh())
    {
        UE_LOG(LogTemp, Log, TEXT("Mesh found."));

        UMaterialInterface* Material = LoadObject<UMaterialInterface>(nullptr, TEXT("/Script/Engine.Material'/Game/Meshes/Frontier/Textures/Material_JobID.Material_JobID'"));
        UMaterialInstanceDynamic* dm = UMaterialInstanceDynamic::Create(Material, this);
        
        if (dm) {
            UE_LOG(LogTemp, Log, TEXT("Material associated with mesh is found for actor %s."),*GetName());
            dm->SetVectorParameterValue(FName("Color"), UColorUtils::GetDistinguishableColor(jobId));
            ClusterMesh->SetMaterial(0, dm);
        }


    }
}
