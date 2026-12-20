#include "RLPlayerCharacter.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/Controller.h"
#include "InputCoreTypes.h"

ARLPlayerCharacter::ARLPlayerCharacter()
{
    PrimaryActorTick.bCanEverTick = true;

    GetCapsuleComponent()->InitCapsuleSize(42.0f, 96.0f);

    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength = 360.0f;
    CameraBoom->bUsePawnControlRotation = true;
    CameraBoom->bEnableCameraLag = true;
    CameraBoom->CameraLagSpeed = 8.0f;

    ThirdPersonCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("ThirdPersonCamera"));
    ThirdPersonCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
    ThirdPersonCamera->bUsePawnControlRotation = false;

    FirstPersonCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
    FirstPersonCamera->SetupAttachment(GetCapsuleComponent());
    FirstPersonCamera->SetRelativeLocation(FVector(0.0f, 0.0f, 68.0f));
    FirstPersonCamera->bUsePawnControlRotation = true;

    bUseControllerRotationYaw = false;
    GetCharacterMovement()->bOrientRotationToMovement = true;
    GetCharacterMovement()->RotationRate = FRotator(0.0f, 540.0f, 0.0f);
    GetCharacterMovement()->MaxWalkSpeed = 500.0f;
    GetCharacterMovement()->JumpZVelocity = 600.0f;
    GetCharacterMovement()->AirControl = 0.35f;
}

void ARLPlayerCharacter::BeginPlay()
{
    Super::BeginPlay();
    SetCameraMode(false);
}

void ARLPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    PlayerInputComponent->BindAxis("MoveForward", this, &ARLPlayerCharacter::MoveForward);
    PlayerInputComponent->BindAxis("MoveRight", this, &ARLPlayerCharacter::MoveRight);
    PlayerInputComponent->BindAxis("Turn", this, &ARLPlayerCharacter::Turn);
    PlayerInputComponent->BindAxis("LookUp", this, &ARLPlayerCharacter::LookUp);
    PlayerInputComponent->BindAction("Jump", IE_Pressed, this, &ACharacter::Jump);
    PlayerInputComponent->BindAction("Jump", IE_Released, this, &ACharacter::StopJumping);
    PlayerInputComponent->BindAction("ToggleCamera", IE_Pressed, this, &ARLPlayerCharacter::ToggleCamera);
}

void ARLPlayerCharacter::MoveForward(float Value)
{
    if (Controller && FMath::Abs(Value) > KINDA_SMALL_NUMBER)
    {
        const FRotator YawRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
        AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X), Value);
    }
}

void ARLPlayerCharacter::MoveRight(float Value)
{
    if (Controller && FMath::Abs(Value) > KINDA_SMALL_NUMBER)
    {
        const FRotator YawRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
        AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y), Value);
    }
}

void ARLPlayerCharacter::Turn(float Value) { AddControllerYawInput(Value); }
void ARLPlayerCharacter::LookUp(float Value) { AddControllerPitchInput(Value); }

void ARLPlayerCharacter::ToggleCamera()
{
    SetCameraMode(!bIsFirstPerson);
}

void ARLPlayerCharacter::SetCameraMode(bool bUseFirstPerson)
{
    bIsFirstPerson = bUseFirstPerson;
    FirstPersonCamera->SetActive(bIsFirstPerson);
    ThirdPersonCamera->SetActive(!bIsFirstPerson);
    bUseControllerRotationYaw = bIsFirstPerson;
    GetCharacterMovement()->bOrientRotationToMovement = !bIsFirstPerson;
}
