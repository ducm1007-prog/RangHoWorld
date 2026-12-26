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

    UPROPERTY(VisibleAnywhere, Category="Vehicle")
    TObjectPtr<UStaticMeshComponent> VehicleBody;

    // Optional imported patrol/sedan mesh; leave empty to use the physics blockout body.
    UPROPERTY(EditAnywhere, Category="Vehicle|Art")
    TObjectPtr<UStaticMesh> VehicleVisualMesh;

    UPROPERTY(VisibleAnywhere, Category="Camera")
    TObjectPtr<USpringArmComponent> CameraBoom;

    UPROPERTY(VisibleAnywhere, Category="Camera")
    TObjectPtr<UCameraComponent> FollowCamera;

    UPROPERTY(EditAnywhere, Category="Vehicle|Tuning")
    float DriveForce = 1850000.0f;

    UPROPERTY(EditAnywhere, Category="Vehicle|Tuning")
    float ReverseForce = 1050000.0f;

    UPROPERTY(EditAnywhere, Category="Vehicle|Tuning")
    float MaximumSpeedKmh = 155.0f;

    UPROPERTY(EditAnywhere, Category="Vehicle|Tuning")
    float SteeringTorque = 420000000.0f;

    float ThrottleInput = 0.0f;
    float SteeringInput = 0.0f;
    bool bBrakeHeld = false;
};
