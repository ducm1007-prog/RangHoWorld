#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "RangHoWorldCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;

UCLASS()
class RANGHOWORLD_API ARangHoWorldCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    ARangHoWorldCharacter();

protected:
    virtual void BeginPlay() override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

    void MoveForward(float Value);
    void MoveRight(float Value);
    void Turn(float Value);
    void LookUp(float Value);
    void StartSprint();
    void StopSprint();
    void StartJump();
    void StopJump();
    void TryEnterVehicle();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera")
    TObjectPtr<USpringArmComponent> CameraBoom;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera")
    TObjectPtr<UCameraComponent> FollowCamera;

    UPROPERTY(EditDefaultsOnly, Category="Movement")
    float WalkSpeed = 360.0f;

    UPROPERTY(EditDefaultsOnly, Category="Movement")
    float SprintSpeed = 620.0f;
};