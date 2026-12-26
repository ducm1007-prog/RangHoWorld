#include "RangHoWorldCharacter.h"
#include "RangHoWorldVehicle.h"
#include "GameFramework/Controller.h"
#include "Engine/World.h"
#include "CollisionQueryParams.h"
#include "InputCoreTypes.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Components/CapsuleComponent.h"

ARangHoWorldCharacter::ARangHoWorldCharacter()
{
    PrimaryActorTick.bCanEverTick = false;

    GetCapsuleComponent()->InitCapsuleSize(42.0f, 96.0f);
    bUseControllerRotationPitch = false;
    bUseControllerRotationYaw = false;
    bUseControllerRotationRoll = false;

    GetCharacterMovement()->bOrientRotationToMovement = true;
    GetCharacterMovement()->RotationRate = FRotator(0.0f, 540.0f, 0.0f);
    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
    GetCharacterMovement()->JumpZVelocity = 440.0f;
    GetCharacterMovement()->AirControl = 0.30f;

    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength = 340.0f;
    CameraBoom->bUsePawnControlRotation = true;
    CameraBoom->bEnableCameraLag = true;
    CameraBoom->CameraLagSpeed = 10.0f;

    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
    FollowCamera->bUsePawnControlRotation = false;
}

void ARangHoWorldCharacter::BeginPlay()
{
    Super::BeginPlay();
    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
}

void ARangHoWorldCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    PlayerInputComponent->BindAxis("MoveForward", this, &ARangHoWorldCharacter::MoveForward);
    PlayerInputComponent->BindAxis("MoveRight", this, &ARangHoWorldCharacter::MoveRight);
    PlayerInputComponent->BindAxis("Turn", this, &ARangHoWorldCharacter::Turn);
    PlayerInputComponent->BindAxis("LookUp", this, &ARangHoWorldCharacter::LookUp);
    PlayerInputComponent->BindAction("Jump", IE_Pressed, this, &ARangHoWorldCharacter::StartJump);
    PlayerInputComponent->BindAction("Jump", IE_Released, this, &ARangHoWorldCharacter::StopJump);
    PlayerInputComponent->BindAction("Sprint", IE_Pressed, this, &ARangHoWorldCharacter::StartSprint);
    PlayerInputComponent->BindAction("Sprint", IE_Released, this, &ARangHoWorldCharacter::StopSprint);
    PlayerInputComponent->BindKey(EKeys::E, IE_Pressed, this, &ARangHoWorldCharacter::TryEnterVehicle);
}

void ARangHoWorldCharacter::MoveForward(float Value)
{
    if (Controller && !FMath::IsNearlyZero(Value))
        AddMovementInput(FRotationMatrix(FRotator(0, Controller->GetControlRotation().Yaw, 0)).GetUnitAxis(EAxis::X), Value);
}

void ARangHoWorldCharacter::MoveRight(float Value)
{
    if (Controller && !FMath::IsNearlyZero(Value))
        AddMovementInput(FRotationMatrix(FRotator(0, Controller->GetControlRotation().Yaw, 0)).GetUnitAxis(EAxis::Y), Value);
}

void ARangHoWorldCharacter::Turn(float Value) { AddControllerYawInput(Value); }
void ARangHoWorldCharacter::LookUp(float Value) { AddControllerPitchInput(Value); }
void ARangHoWorldCharacter::StartSprint() { GetCharacterMovement()->MaxWalkSpeed = SprintSpeed; }
void ARangHoWorldCharacter::StopSprint() { GetCharacterMovement()->MaxWalkSpeed = WalkSpeed; }
void ARangHoWorldCharacter::StartJump() { Jump(); }
void ARangHoWorldCharacter::StopJump() { StopJumping(); }
void ARangHoWorldCharacter::TryEnterVehicle()
{
    if (!Controller || !FollowCamera || !GetWorld()) return;

    const FVector Start = FollowCamera->GetComponentLocation();
    const FVector End = Start + FollowCamera->GetForwardVector() * 650.0f;
    FHitResult Hit;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(EnterVehicleTrace), false, this);
    if (!GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params)) return;

    ARangHoWorldVehicle* Vehicle = Cast<ARangHoWorldVehicle>(Hit.GetActor());
    if (!Vehicle) return;

    AController* CurrentController = Controller;
    CurrentController->Possess(Vehicle);
    Destroy();
}
