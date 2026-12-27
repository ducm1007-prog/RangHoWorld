#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "RangHoWorldVehicle.generated.h"

class UStaticMesh;
class UStaticMeshComponent;
class USpringArmComponent;
class UCameraComponent;

UCLASS()
class RANGHOWORLD_API ARangHoWorldVehicle : public APawn
{
    GENERATED_BODY()

public:
    ARangHoWorldVehicle();
    virtual void Tick(float DeltaSeconds) override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
    void ExitVehicle();

protected:
    virtual void BeginPlay() override;

private:
    void SetThrottleForward();
    void SetThrottleReverse();
    void ClearThrottle();
    void SteerLeft();
    void SteerRight();
    void ClearSteering();
    void ApplyBrake();
    void ReleaseBrake();
    void UpdateDrive(float DeltaSeconds);
    void UpdateWheelVisuals(float DeltaSeconds);

    UPROPERTY(VisibleAnywhere, Category="Vehicle")
    TObjectPtr<UStaticMeshComponent> VehicleBody;

    UPROPERTY(EditAnywhere, Category="Vehicle|Art")
    TObjectPtr<UStaticMesh> VehicleVisualMesh;

    UPROPERTY(VisibleAnywhere, Category="Vehicle|Wheels")
    TObjectPtr<UStaticMeshComponent> WheelFL;

    UPROPERTY(VisibleAnywhere, Category="Vehicle|Wheels")
    TObjectPtr<UStaticMeshComponent> WheelFR;

    UPROPERTY(VisibleAnywhere, Category="Vehicle|Wheels")
    TObjectPtr<UStaticMeshComponent> WheelRL;

    UPROPERTY(VisibleAnywhere, Category="Vehicle|Wheels")
    TObjectPtr<UStaticMeshComponent> WheelRR;

    UPROPERTY(VisibleAnywhere, Category="Camera")
    TObjectPtr<USpringArmComponent> CameraBoom;

    UPROPERTY(VisibleAnywhere, Category="Camera")
    TObjectPtr<UCameraComponent> FollowCamera;

    UPROPERTY(EditAnywhere, Category="Vehicle|Tuning")
    float DriveForce = 920000.0f;

    UPROPERTY(EditAnywhere, Category="Vehicle|Tuning")
    float ReverseForce = 460000.0f;

    UPROPERTY(EditAnywhere, Category="Vehicle|Tuning")
    float MaximumSpeedKmh = 155.0f;

    UPROPERTY(EditAnywhere, Category="Vehicle|Suspension")
    float WheelRadius = 34.0f;

    UPROPERTY(EditAnywhere, Category="Vehicle|Suspension")
    float SuspensionRestLength = 42.0f;

    UPROPERTY(EditAnywhere, Category="Vehicle|Suspension")
    float SuspensionTravel = 24.0f;

    UPROPERTY(EditAnywhere, Category="Vehicle|Suspension")
    float SpringStrength = 14500.0f;

    UPROPERTY(EditAnywhere, Category="Vehicle|Suspension")
    float DamperStrength = 2200.0f;

    UPROPERTY(EditAnywhere, Category="Vehicle|Tires")
    float TireGrip = 1.15f;

    UPROPERTY(EditAnywhere, Category="Vehicle|Tires")
    float BrakeGrip = 1.8f;

    UPROPERTY(EditAnywhere, Category="Vehicle|Steering")
    float MaximumSteerAngle = 32.0f;

    UPROPERTY(EditAnywhere, Category="Vehicle|Tuning")
    float AirAngularDamping = 1.8f;

    float ThrottleInput = 0.0f;
    float SteeringInput = 0.0f;
    bool bBrakeHeld = false;
    float WheelSpinRadians[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    float WheelCompression[4] = {0.0f, 0.0f, 0.0f, 0.0f};
};
