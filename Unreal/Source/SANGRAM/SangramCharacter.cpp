#include "SangramCharacter.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Components/CapsuleComponent.h"

ASangramCharacter::ASangramCharacter()
{
    PrimaryActorTick.bCanEverTick = false;

    GetCapsuleComponent()->InitCapsuleSize(42.0f, 96.0f);

    // Standard Unreal skeletal-character alignment. Assign the rigged soldier mesh
    // and Animation Blueprint to CharacterMesh0 in the character Blueprint.
    GetMesh()->SetRelativeLocation(FVector(0.0f, 0.0f, -96.0f));
    GetMesh()->SetRelativeRotation(FRotator(0.0f, -90.0f, 0.0f));

    HealthComponent = CreateDefaultSubobject<USangramHealthComponent>(TEXT("HealthComponent"));
    WeaponComponent = CreateDefaultSubobject<USangramWeaponComponent>(TEXT("WeaponComponent"));
    bUseControllerRotationPitch = false;
    bUseControllerRotationRoll = false;
    bUseControllerRotationYaw = false;

    GetCharacterMovement()->bOrientRotationToMovement = true;
    GetCharacterMovement()->RotationRate = FRotator(0.0f, 540.0f, 0.0f);
    GetCharacterMovement()->JumpZVelocity = 440.0f;
    GetCharacterMovement()->AirControl = 0.25f;
    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
    GetCharacterMovement()->BrakingDecelerationWalking = 1800.0f;

    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength = 340.0f;
    CameraBoom->SocketOffset = FVector(0.0f, 55.0f, 65.0f);
    CameraBoom->bUsePawnControlRotation = true;
    CameraBoom->bEnableCameraLag = true;
    CameraBoom->CameraLagSpeed = 10.0f;

    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
    FollowCamera->bUsePawnControlRotation = false;
}

void ASangramCharacter::BeginPlay()
{
    Super::BeginPlay();
    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
}

void ASangramCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    check(PlayerInputComponent);

    PlayerInputComponent->BindAxis(TEXT("MoveForward"), this, &ASangramCharacter::MoveForward);
    PlayerInputComponent->BindAxis(TEXT("MoveRight"), this, &ASangramCharacter::MoveRight);
    PlayerInputComponent->BindAxis(TEXT("Turn"), this, &ASangramCharacter::TurnCamera);
    PlayerInputComponent->BindAxis(TEXT("LookUp"), this, &ASangramCharacter::LookCamera);
    PlayerInputComponent->BindAction(TEXT("Jump"), IE_Pressed, this, &ACharacter::Jump);
    PlayerInputComponent->BindAction(TEXT("Jump"), IE_Released, this, &ACharacter::StopJumping);
    PlayerInputComponent->BindAction(TEXT("Sprint"), IE_Pressed, this, &ASangramCharacter::StartSprint);
    PlayerInputComponent->BindAction(TEXT("Sprint"), IE_Released, this, &ASangramCharacter::StopSprint);
    PlayerInputComponent->BindAction(TEXT("Fire"), IE_Pressed, this, &ASangramCharacter::FireWeapon);
    PlayerInputComponent->BindAction(TEXT("Reload"), IE_Pressed, this, &ASangramCharacter::ReloadWeapon);
}

void ASangramCharacter::MoveForward(float Value)
{
    if (Controller && FMath::Abs(Value) > KINDA_SMALL_NUMBER)
    {
        AddMovementInput(FRotationMatrix(FRotator(0.0f, Controller->GetControlRotation().Yaw, 0.0f)).GetUnitAxis(EAxis::X), Value);
    }
}

void ASangramCharacter::MoveRight(float Value)
{
    if (Controller && FMath::Abs(Value) > KINDA_SMALL_NUMBER)
    {
        AddMovementInput(FRotationMatrix(FRotator(0.0f, Controller->GetControlRotation().Yaw, 0.0f)).GetUnitAxis(EAxis::Y), Value);
    }
}

void ASangramCharacter::TurnCamera(float Value) { AddControllerYawInput(Value); }
void ASangramCharacter::LookCamera(float Value) { AddControllerPitchInput(Value); }

void ASangramCharacter::StartSprint()
{
    GetCharacterMovement()->MaxWalkSpeed = SprintSpeed;
}

void ASangramCharacter::StopSprint()
{
    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
}

void ASangramCharacter::FireWeapon()
{
    if (WeaponComponent) WeaponComponent->Fire();
}

void ASangramCharacter::ReloadWeapon()
{
    if (WeaponComponent) WeaponComponent->Reload();
}

void ASangramCharacter::MobileMoveForward(float Value) { MoveForward(Value); }
void ASangramCharacter::MobileMoveRight(float Value) { MoveRight(Value); }
void ASangramCharacter::MobileLook(FVector2D Delta)
{
    AddControllerYawInput(Delta.X);
    AddControllerPitchInput(Delta.Y);
}
void ASangramCharacter::MobileFire() { FireWeapon(); }
void ASangramCharacter::MobileReload() { ReloadWeapon(); }
void ASangramCharacter::MobileJump() { Jump(); }
void ASangramCharacter::MobileSprint(bool bPressed)
{
    if (bPressed) StartSprint();
    else StopSprint();
}
