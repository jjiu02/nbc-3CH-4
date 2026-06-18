// 폰 cpp

#include "MyPawn.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"

AMyPawn::AMyPawn()
{
    PrimaryActorTick.bCanEverTick = true;

    CapsuleComp = CreateDefaultSubobject<UCapsuleComponent>(TEXT("CapsuleComp"));
    RootComponent = CapsuleComp;
    CapsuleComp->SetSimulatePhysics(false);

    MeshComp = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("MeshComp"));
    MeshComp->SetupAttachment(RootComponent);
    MeshComp->SetSimulatePhysics(false);

    SpringArmComp = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArmComp"));
    SpringArmComp->SetupAttachment(RootComponent);
    SpringArmComp->TargetArmLength = 300.0f;

    CameraComp = CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComp"));
    CameraComp->SetupAttachment(SpringArmComp, USpringArmComponent::SocketName);

    MoveSpeed = 500.0f;
    LookSpeed = 1.0f;
    CurrentPitch = 0.0f;
}

void AMyPawn::BeginPlay()
{
    Super::BeginPlay();

    // IMC 등록
    if (APlayerController* PC = Cast<APlayerController>(GetController()))
    {
        if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
            ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
        {
            Subsystem->AddMappingContext(IMC_Default, 0);
        }
    }
}

void AMyPawn::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
}

void AMyPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(PlayerInputComponent))
    {
        EIC->BindAction(IA_Move, ETriggerEvent::Triggered, this, &AMyPawn::Move);
        EIC->BindAction(IA_Look, ETriggerEvent::Triggered, this, &AMyPawn::Look);
    }
}

void AMyPawn::Move(const FInputActionValue& Value)
{
    FVector2D Input = Value.Get<FVector2D>();

    FVector Forward = GetActorForwardVector();
    FVector Right = GetActorRightVector();

    AddActorWorldOffset(Forward * Input.Y * MoveSpeed * GetWorld()->GetDeltaSeconds(), true);
    AddActorWorldOffset(Right * Input.X * MoveSpeed * GetWorld()->GetDeltaSeconds(), true);
}

void AMyPawn::Look(const FInputActionValue& Value)
{
    FVector2D Input = Value.Get<FVector2D>();

    // Yaw 회전 (좌우)
    AddActorLocalRotation(FRotator(0.0f, Input.X * LookSpeed, 0.0f));

    // 피치 제한 (-80 ~ 80)
    CurrentPitch = FMath::Clamp(CurrentPitch + Input.Y * LookSpeed, -80.0f, 80.0f);
    SpringArmComp->SetRelativeRotation(FRotator(CurrentPitch, 0.0f, 0.0f));
}