#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "SangramHealthComponent.h"
#include "SangramWeaponComponent.h"
#include "SangramCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;

UCLASS()
class SANGRAM_API ASangramCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    ASangramCharacter();

    UFUNCTION(BlueprintCallable, Category = "Mobile Input")
    void MobileMoveForward(float Value);

    UFUNCTION(BlueprintCallable, Category = "Mobile Input")
    void MobileMoveRight(float Value);

    UFUNCTION(BlueprintCallable, Category = "Mobile Input")
    void MobileLook(FVector2D Delta);

    UFUNCTION(BlueprintCallable, Category = "Mobile Input")
    void MobileFire();

    UFUNCTION(BlueprintCallable, Category = "Mobile Input")
    void MobileReload();

    UFUNCTION(BlueprintCallable, Category = "Mobile Input")
    void MobileJump();

    UFUNCTION(BlueprintCallable, Category = "Mobile Input")
    void MobileSprint(bool bPressed);

    UFUNCTION(BlueprintCallable, Category = "Mobile Input")
    void MobileCrouch(bool bPressed);

    UFUNCTION(BlueprintCallable, Category = "Mobile Input")
    void MobileAim(bool bPressed);

protected:
    virtual void BeginPlay() override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

    void MoveForward(float Value);
    void MoveRight(float Value);
    void TurnCamera(float Value);
    void LookCamera(float Value);
    void StartSprint();
    void StopSprint();
    void StartCrouch();
    void StopCrouch();
    void StartAim();
    void StopAim();
    void FireWeapon();
    void ReloadWeapon();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Gameplay")
    TObjectPtr<USangramHealthComponent> HealthComponent;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Gameplay")
    TObjectPtr<USangramWeaponComponent> WeaponComponent;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
    TObjectPtr<USpringArmComponent> CameraBoom;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
    TObjectPtr<UCameraComponent> FollowCamera;

    UPROPERTY(EditDefaultsOnly, Category = "Movement")
    float WalkSpeed = 360.0f;

    UPROPERTY(EditDefaultsOnly, Category = "Movement")
    float SprintSpeed = 600.0f;

    UPROPERTY(EditDefaultsOnly, Category = "Camera|Aim")
    float DefaultCameraDistance = 340.0f;

    UPROPERTY(EditDefaultsOnly, Category = "Camera|Aim")
    float AimCameraDistance = 190.0f;

    UPROPERTY(EditDefaultsOnly, Category = "Camera|Aim")
    float DefaultFieldOfView = 90.0f;

    UPROPERTY(EditDefaultsOnly, Category = "Camera|Aim")
    float AimFieldOfView = 68.0f;

private:
    bool bIsAiming = false;
};
