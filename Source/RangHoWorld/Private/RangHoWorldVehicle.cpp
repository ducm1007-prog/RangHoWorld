#include "RangHoWorldVehicle.h"
#include "RangHoWorldCharacter.h"
#include "Camera/CameraComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/PlayerController.h"
#include "Engine/World.h"
#include "UObject/ConstructorHelpers.h"
#include "InputCoreTypes.h"

ARangHoWorldVehicle::ARangHoWorldVehicle()
{
    PrimaryActorTick.bCanEverTick = true;
    VehicleBody = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("VehicleBody"));
    RootComponent = VehicleBody;
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (Cube.Succeeded()) VehicleBody->SetStaticMesh(Cube.Object);
    VehicleBody->SetRelativeScale3D(FVector(2.45f, 1.0f, 0.58f));
    VehicleBody->SetCollisionProfileName(TEXT("PhysicsActor"));
    VehicleBody->SetSimulatePhysics(true);
    VehicleBody->SetEnableGravity(true);
    VehicleBody->SetLinearDamping(0.18f);
    VehicleBody->SetAngularDamping(2.4f);
    VehicleBody->SetMassOverrideInKg(NAME_None, 1450.0f, true);
    VehicleBody->SetNotifyRigidBodyCollision(true);

    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("VehicleCameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength = 650.0f;
    CameraBoom->SetRelativeLocation(FVector(-80.0f, 0.0f, 175.0f));
    CameraBoom->bUsePawnControlRotation = true;
    CameraBoom->bEnableCameraLag = true;
    CameraBoom->CameraLagSpeed = 5.0f;
    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("VehicleFollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
    FollowCamera->bUsePawnControlRotation = false;
}

void ARangHoWorldVehicle::BeginPlay()
{
    Super::BeginPlay();
    if (VehicleVisualMesh && VehicleBody)
    {
        VehicleBody->SetStaticMesh(VehicleVisualMesh);
        VehicleBody->SetRelativeScale3D(FVector(1.0f));
    }
    if (VehicleBody && VehicleBody->IsSimulatingPhysics())
        VehicleBody->WakeAllRigidBodies();
}

void ARangHoWorldVehicle::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    PlayerInputComponent->BindKey(EKeys::W, IE_Pressed, this, &ARangHoWorldVehicle::SetThrottleForward);
    PlayerInputComponent->BindKey(EKeys::S, IE_Pressed, this, &ARangHoWorldVehicle::SetThrottleReverse);
    PlayerInputComponent->BindKey(EKeys::W, IE_Released, this, &ARangHoWorldVehicle::ClearThrottle);
    PlayerInputComponent->BindKey(EKeys::S, IE_Released, this, &ARangHoWorldVehicle::ClearThrottle);
    PlayerInputComponent->BindKey(EKeys::A, IE_Pressed, this, &ARangHoWorldVehicle::SteerLeft);
    PlayerInputComponent->BindKey(EKeys::D, IE_Pressed, this, &ARangHoWorldVehicle::SteerRight);
    PlayerInputComponent->BindKey(EKeys::A, IE_Released, this, &ARangHoWorldVehicle::ClearSteering);
    PlayerInputComponent->BindKey(EKeys::D, IE_Released, this, &ARangHoWorldVehicle::ClearSteering);
    PlayerInputComponent->BindKey(EKeys::SpaceBar, IE_Pressed, this, &ARangHoWorldVehicle::ApplyBrake);
    PlayerInputComponent->BindKey(EKeys::SpaceBar, IE_Released, this, &ARangHoWorldVehicle::ReleaseBrake);
    PlayerInputComponent->BindKey(EKeys::E, IE_Pressed, this, &ARangHoWorldVehicle::ExitVehicle);
    PlayerInputComponent->BindAxis("Turn", this, &APawn::AddControllerYawInput);
    PlayerInputComponent->BindAxis("LookUp", this, &APawn::AddControllerPitchInput);
}

void ARangHoWorldVehicle::SetThrottleForward() { ThrottleInput = 1.0f; }
void ARangHoWorldVehicle::SetThrottleReverse() { ThrottleInput = -1.0f; }
void ARangHoWorldVehicle::ClearThrottle() { ThrottleInput = 0.0f; }
void ARangHoWorldVehicle::SteerLeft() { SteeringInput = -1.0f; }
void ARangHoWorldVehicle::SteerRight() { SteeringInput = 1.0f; }
void ARangHoWorldVehicle::ClearSteering() { SteeringInput = 0.0f; }
void ARangHoWorldVehicle::ApplyBrake() { bBrakeHeld = true; }
void ARangHoWorldVehicle::ReleaseBrake() { bBrakeHeld = false; }

void ARangHoWorldVehicle::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    UpdateDrive(DeltaSeconds);
}

void ARangHoWorldVehicle::UpdateDrive(float DeltaSeconds)
{
    if (!VehicleBody || !VehicleBody->IsSimulatingPhysics()) return;

    const FVector Velocity = VehicleBody->GetPhysicsLinearVelocity();
    const float SpeedCmPerSecond = Velocity.Size();
    const float MaxSpeedCmPerSecond = MaximumSpeedKmh * (100000.0f / 3600.0f);
    const float ForwardSpeed = FVector::DotProduct(Velocity, VehicleBody->GetForwardVector());

    if (!bBrakeHeld && ThrottleInput > 0.0f && ForwardSpeed < MaxSpeedCmPerSecond)
        VehicleBody->AddForce(VehicleBody->GetForwardVector() * DriveForce * ThrottleInput);
    else if (!bBrakeHeld && ThrottleInput < 0.0f && ForwardSpeed > -MaxSpeedCmPerSecond * 0.35f)
        VehicleBody->AddForce(VehicleBody->GetForwardVector() * ReverseForce * ThrottleInput);

    const float SpeedFactor = FMath::Clamp(SpeedCmPerSecond / 650.0f, 0.0f, 1.0f);
    if (!FMath::IsNearlyZero(SteeringInput) && SpeedFactor > 0.015f)
    {
        const float Direction = ForwardSpeed >= 0.0f ? 1.0f : -1.0f;
        VehicleBody->AddTorqueInRadians(FVector(0.0f, 0.0f, SteeringInput * Direction * SteeringTorque * SpeedFactor));
    }

    if (bBrakeHeld)
    {
        VehicleBody->SetPhysicsLinearVelocity(Velocity * FMath::Pow(0.12f, DeltaSeconds));
        VehicleBody->SetPhysicsAngularVelocityInRadians(
            VehicleBody->GetPhysicsAngularVelocityInRadians() * FMath::Pow(0.08f, DeltaSeconds));
    }
}

void ARangHoWorldVehicle::ExitVehicle()
{
    APlayerController* PC = Cast<APlayerController>(GetController());
    if (!PC || !GetWorld()) return;

    const FVector ExitLocation = GetActorLocation() - GetActorForwardVector() * 360.0f + FVector(0.0f, 0.0f, 110.0f);
    FActorSpawnParameters Params;
    Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
    ARangHoWorldCharacter* Driver = GetWorld()->SpawnActor<ARangHoWorldCharacter>(
        ARangHoWorldCharacter::StaticClass(), ExitLocation, FRotator(0.0f, GetActorRotation().Yaw, 0.0f), Params);
    if (Driver)
    {
        PC->Possess(Driver);
        PC->SetControlRotation(FRotator(-10.0f, GetActorRotation().Yaw, 0.0f));
    }
}
