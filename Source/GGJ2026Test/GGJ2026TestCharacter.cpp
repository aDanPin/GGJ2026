// Copyright Epic Games, Inc. All Rights Reserved.

#include "GGJ2026TestCharacter.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/InputComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"
#include "GameFramework/SpringArmComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "AIController.h"


//////////////////////////////////////////////////////////////////////////
// AGGJ2026TestCharacter

AGGJ2026TestCharacter::AGGJ2026TestCharacter()
{
	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);
		
	// Don't rotate when the controller rotates. Let that just affect the camera.
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Configure character movement
	GetCharacterMovement()->bOrientRotationToMovement = true; // Character moves in the direction of input...	
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f); // ...at this rotation rate

	// Note: For faster iteration times these variables, and many more, can be tweaked in the Character Blueprint
	// instead of recompiling to adjust them
	GetCharacterMovement()->JumpZVelocity = 700.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;

	// Create a camera boom (pulls in towards the player if there is a collision)
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.0f; // The camera follows at this distance behind the character	
	CameraBoom->bUsePawnControlRotation = true; // Rotate the arm based on the controller
	CameraBoom->SetRelativeLocation(FVector(0.f, 0.f, 400.f));

	// Create a follow camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName); // Attach the camera to the end of the boom and let the boom adjust to match the controller orientation
	FollowCamera->bUsePawnControlRotation = false; // Camera does not rotate relative to arm
	FollowCamera->SetRelativeRotation(FRotator(-45.f, 0.f, 0.f)); // Set the camera rotation to -45 degrees

	// Note: The skeletal mesh and anim blueprint references on the Mesh component (inherited from Character) 
	// are set in the derived blueprint asset named ThirdPersonCharacter (to avoid direct content references in C++)
}

void AGGJ2026TestCharacter::BeginPlay()
{
	// Call the base class  
	Super::BeginPlay();

	//Add Input Mapping Context
	if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
		}
	}

	FillMaskHolder();
	SwitchMask(-1);
}

//////////////////////////////////////////////////////////////////////////
// Input

void AGGJ2026TestCharacter::SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent)
{
	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(PlayerInputComponent)) {
		
		//Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Triggered, this, &ACharacter::Jump);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);

		//Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AGGJ2026TestCharacter::Move);

		EnhancedInputComponent->BindAction(InputOne, ETriggerEvent::Triggered, this, &AGGJ2026TestCharacter::OnInputOne);
		EnhancedInputComponent->BindAction(InputTwo, ETriggerEvent::Triggered, this, &AGGJ2026TestCharacter::OnInputTwo);
		EnhancedInputComponent->BindAction(InputThree, ETriggerEvent::Triggered, this, &AGGJ2026TestCharacter::OnInputThree);
		EnhancedInputComponent->BindAction(InputFour, ETriggerEvent::Triggered, this, &AGGJ2026TestCharacter::OnInputFour);
	}

}

void AGGJ2026TestCharacter::Move(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D MovementVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{

		// find out which way is forward
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		// get forward vector
		const FVector ForwardDirection = FVector::ForwardVector;
	
		// get right vector 
		const FVector RightDirection = FVector::RightVector;

		// add movement 		
		AddMovementInput(ForwardDirection, MovementVector.Y);
		AddMovementInput(RightDirection, MovementVector.X);
	}
}

void AGGJ2026TestCharacter::MoveTo(FVector WorldLocation)
{
	AIControllerClass = AAIController::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

	if (AAIController* AICtrl = Cast<AAIController>(GetController()))
	{
		AICtrl->MoveToLocation(WorldLocation, 100.f);
	}
}


void AGGJ2026TestCharacter::OnInputOne(const FInputActionValue&) { SwitchMask(0); }
void AGGJ2026TestCharacter::OnInputTwo(const FInputActionValue&) { SwitchMask(1); }
void AGGJ2026TestCharacter::OnInputThree(const FInputActionValue&) { SwitchMask(2); }
void AGGJ2026TestCharacter::OnInputFour(const FInputActionValue&) { SwitchMask(3); }

void AGGJ2026TestCharacter::SwitchMask(int Index)
{

	if (Index == -1) {
		for (int i = 0; i < _maskMeshes.Num(); ++i)
		{
			if (UStaticMeshComponent* M = _maskMeshes[i])
				M->SetVisibility(false);
		}
	}
	else {
		for (int i = 0; i < _maskMeshes.Num(); ++i)
		{
			if (UStaticMeshComponent* M = _maskMeshes[i])
				M->SetVisibility(i == Index);
		}
	}
	OwnMaskId = Index;
}

void AGGJ2026TestCharacter::FillMaskHolder()
{
	_maskMeshes.Empty();
	TArray<UStaticMeshComponent*> meshComps;
	GetComponents(meshComps);
	for (UStaticMeshComponent* mesh : meshComps)
	{
		if (mesh && mesh->GetName().Contains(TEXT("Mask")))
			_maskMeshes.Add(mesh);
	}
}

void AGGJ2026TestCharacter::GetMask(int maskId)
{
	if (maskId >= -1 && maskId < _maskMeshes.Num())
	{
		SwitchMask(maskId);
		OwnMaskId = maskId;
	}
}

int AGGJ2026TestCharacter::GetOwnMaskId()
{
	return OwnMaskId;
}

