#include "RangHoWorldVehicle.h"
#include "RangHoWorldCharacter.h"
#include "Camera/CameraComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/PlayerController.h"
#include "Engine/World.h"
#include "UObject/ConstructorHelpers.h"
#include "InputCoreTypes.h"
#include "CollisionQueryParams.h"

namespace RangHoVehicle
{
    static const FVector WheelMounts[4] =
    {
        FVector(145.0f, -88.0f, -24.0f),
        FVector(145.0f,  88.0f, -24.0f),
        FVector(-145.0f, -88.0f, -24.0f),
        FVector(-145.0f,  88.0f, -24.0f)
    };
}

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
    VehicleBody->SetLinearDamping(0.08f);
    VehicleBody->SetAngularDamping(AirAngularDamping);
    VehicleBody->SetMassOverrideInKg(NAME_None, 1450.0f, true);
    VehicleBody->SetNotifyRigidBodyCollision(true);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cylinder(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    auto MakeWheel = [this, &Cylinder](const TCHAR* Name) -> UStaticMeshComponent*
    {
        UStaticMeshComponent* Wheel = CreateDefaultSubobject<UStaticMeshComponent>(Name);
        Wheel->SetupAttachment(RootComponent);
        if (Cylinder.Succeeded()) Wheel->SetStaticMesh(Cylinder.Object);
        Wheel->SetRelativeScale3D(FVector(0.68f, 0.18f, 0.68f));
        Wheel->SetRelativeRotation(FRotator(90.0f, 0.0f, 0.0f));
        Wheel->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Wheel->SetGenerateOverlapEvents(false);
        Wheel->SetCastShadow(true);
        return Wheel;
    };
    WheelFL = MakeWheel(TEXT("WheelFrontLeft"));
    WheelFR = MakeWheel(TEXT("WheelFrontRight"));
    WheelRL = MakeWheel(TEXT("WheelRearLeft"));
    WheelRR = MakeWheel(TEXT("WheelRearRight"));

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
    UpdateWheelVisuals(DeltaSeconds);
}

void ARangHoWorldVehicle::UpdateDrive(float DeltaSeconds)
{
    if (!VehicleBody || !VehicleBody->IsSimulatingPhysics() || !GetWorld()) return;

    const FVector BodyForward = VehicleBody->GetForwardVector();
    const FVector BodyRight = VehicleBody->GetRightVector();
    const FVector Down = FVector::DownVector;
    const float MaxSpeedCmPerSecond = MaximumSpeedKmh * (100000.0f / 3600.0f);
    const FVector BodyVelocity = VehicleBody->GetPhysicsLinearVelocity();
    const float ForwardSpeed = FVector::DotProduct(BodyVelocity, BodyForward);

    FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(VehicleSuspension), false, this);
    QueryParams.AddIgnoredActor(this);

    UStaticMeshComponent* Wheels[4] = {WheelFL, WheelFR, WheelRL, WheelRR};
    const float SteerAngle = FMath::DegreesToRadians(MaximumSteerAngle * SteeringInput);
    for (int32 Index = 0; Index < 4; ++Index)
    {
        const FVector MountWorld = VehicleBody->GetComponentTransform().TransformPosition(RangHoVehicle::WheelMounts[Index]);
        const float TraceLength = SuspensionRestLength + SuspensionTravel + WheelRadius;
        const FVector TraceEnd = MountWorld + Down * TraceLength;
        FHitResult Hit;
        const bool bGrounded = GetWorld()->LineTraceSingleByChannel(Hit, MountWorld, TraceEnd, ECC_Visibility, QueryParams);

        float SuspensionLength = SuspensionRestLength + SuspensionTravel;
        FVector WheelCenter = MountWorld + Down * (SuspensionLength + WheelRadius);
        FVector ContactNormal = FVector::UpVector;
        FVector ContactPoint = TraceEnd;

        if (bGrounded)
        {
            SuspensionLength = FMath::Clamp(Hit.Distance - WheelRadius, 0.0f, SuspensionRestLength + SuspensionTravel);
            WheelCenter = Hit.ImpactPoint + Hit.ImpactNormal * WheelRadius;
            ContactNormal = Hit.ImpactNormal.GetSafeNormal();
            ContactPoint = Hit.ImpactPoint;

            const float Compression = FMath::Clamp(SuspensionRestLength - SuspensionLength, 0.0f, SuspensionTravel + SuspensionRestLength);
            const FVector PointVelocity = VehicleBody->GetPhysicsLinearVelocityAtPoint(MountWorld);
            const float CompressionVelocity = -FVector::DotProduct(PointVelocity, Down);
            const float SpringForce = FMath::Max(0.0f, Compression * SpringStrength + CompressionVelocity * DamperStrength);
            VehicleBody->AddForceAtLocation(ContactNormal * SpringForce, MountWorld);

            FVector WheelForward = BodyForward;
            if (Index < 2)
                WheelForward = FQuat(ContactNormal, SteerAngle).RotateVector(BodyForward);
            WheelForward = FVector::VectorPlaneProject(WheelForward, ContactNormal).GetSafeNormal();
            const FVector WheelRight = FVector::CrossProduct(ContactNormal, WheelForward).GetSafeNormal();
            const FVector ContactVelocity = VehicleBody->GetPhysicsLinearVelocityAtPoint(ContactPoint);
            const float LongitudinalSpeed = FVector::DotProduct(ContactVelocity, WheelForward);
            const float LateralSpeed = FVector::DotProduct(ContactVelocity, WheelRight);
            const float NormalLoad = SpringForce;

            float LongitudinalForce = 0.0f;
            if (!bBrakeHeld && Index >= 2 && FMath::Abs(ForwardSpeed) < MaxSpeedCmPerSecond)
                LongitudinalForce = DriveForce * 0.5f * ThrottleInput;
            else if (bBrakeHeld)
                LongitudinalForce = -LongitudinalSpeed * 950.0f;

            const float LongitudinalLimit = NormalLoad * TireGrip;
            LongitudinalForce = FMath::Clamp(LongitudinalForce, -LongitudinalLimit, LongitudinalLimit);
            float LateralForce = -LateralSpeed * 1150.0f;
            const float LateralLimit = NormalLoad * (bBrakeHeld ? BrakeGrip : TireGrip);
            LateralForce = FMath::Clamp(LateralForce, -LateralLimit, LateralLimit);

            VehicleBody->AddForceAtLocation(
                WheelForward * LongitudinalForce + WheelRight * LateralForce, ContactPoint);

            if (Wheels[Index])
            {
                const float RadiusCm = FMath::Max(WheelRadius, 1.0f);
                WheelSpinRadians[Index] += (LongitudinalSpeed / RadiusCm) * DeltaSeconds;
            }
        }
        else if (Wheels[Index])
        {
            WheelSpinRadians[Index] += (ForwardSpeed / FMath::Max(WheelRadius, 1.0f)) * DeltaSeconds;
        }

        WheelCompression[Index] = SuspensionRestLength - SuspensionLength;
        if (Wheels[Index])
        {
            FRotator WheelRotation(0.0f, 0.0f, FMath::RadiansToDegrees(WheelSpinRadians[Index]));
            if (Index < 2)
                WheelRotation.Yaw += FMath::RadiansToDegrees(SteerAngle);
            Wheels[Index]->SetWorldLocation(WheelCenter);
            Wheels[Index]->SetWorldRotation(VehicleBody->GetComponentRotation() + WheelRotation);
        }
    }

    if (bBrakeHeld)
    {
        const FVector Velocity = VehicleBody->GetPhysicsLinearVelocity();
        VehicleBody->SetPhysicsLinearVelocity(Velocity * FMath::Pow(0.22f, DeltaSeconds));
        VehicleBody->SetPhysicsAngularVelocityInRadians(
            VehicleBody->GetPhysicsAngularVelocityInRadians() * FMath::Pow(0.25f, DeltaSeconds));
    }
}

void ARangHoWorldVehicle::UpdateWheelVisuals(float DeltaSeconds)
{
    // Suspension and wheel spin are updated from the four independent ground traces in UpdateDrive.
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
