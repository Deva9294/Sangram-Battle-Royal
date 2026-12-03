#include "SangramCharacter.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "SangramBotController.h"
#include "GameFramework/SpringArmComponent.h"
#include "Components/CapsuleComponent.h"

ASangramCharacter::ASangramCharacter()
{
    PrimaryActorTick.bCanEverTick = false;

    GetCapsuleComponent()->InitCapsuleSize(42.0f, 96.0f);
    AIControllerClass = ASangramBotController::StaticClass();
    AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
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
    GetCharacterMovement()->GetNavAgentPropertiesRef().bCanCrouch = true;

    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength = DefaultCameraDistance;
    CameraBoom->SocketOffset = FVector(0.0f, 55.0f, 65.0f);
    CameraBoom->bUsePawnControlRotation = true;
    CameraBoom->bEnableCameraLag = true;
    CameraBoom->CameraLagSpeed = 10.0f;

    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
    FollowCamera->bUsePawnControlRotation = false;
    FollowCamera->FieldOfView = DefaultFieldOfView;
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
    PlayerInputComponent->BindAction(TEXT("Crouch"), IE_Pressed, this, &ASangramCharacter::StartCrouch);
    PlayerInputComponent->BindAction(TEXT("Crouch"), IE_Released, this, &ASangramCharacter::StopCrouch);
    PlayerInputComponent->BindAction(TEXT("Aim"), IE_Pressed, this, &ASangramCharacter::StartAim);
    PlayerInputComponent->BindAction(TEXT("Aim"), IE_Released, this, &ASangramCharacter::StopAim);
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
    if (bIsAiming) StopAim();
    GetCharacterMovement()->MaxWalkSpeed = SprintSpeed;
}

void ASangramCharacter::StopSprint()
{
    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
}

void ASangramCharacter::StartCrouch()
{
    Crouch();
}

void ASangramCharacter::StopCrouch()
{
    UnCrouch();
}

void ASangramCharacter::StartAim()
{
    if (!FollowCamera || !CameraBoom) return;
    bIsAiming = true;
    CameraBoom->TargetArmLength = AimCameraDistance;
    FollowCamera->SetFieldOfView(AimFieldOfView);
}

void ASangramCharacter::StopAim()
{
    if (!FollowCamera || !CameraBoom) return;
    bIsAiming = false;
    CameraBoom->TargetArmLength = DefaultCameraDistance;
    FollowCamera->SetFieldOfView(DefaultFieldOfView);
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
void ASangramCharacter::MobileCrouch(bool bPressed)
{
    if (bPressed) StartCrouch();
    else StopCrouch();
}
void ASangramCharacter::MobileAim(bool bPressed)
{
    if (bPressed) StartAim();
    else StopAim();
}
