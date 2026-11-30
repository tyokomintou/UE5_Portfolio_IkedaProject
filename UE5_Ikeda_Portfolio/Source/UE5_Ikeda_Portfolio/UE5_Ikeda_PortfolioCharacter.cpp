// Copyright Epic Games, Inc. All Rights Reserved.

#include "UE5_Ikeda_PortfolioCharacter.h"
#include "Animation/AnimInstance.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "EnhancedInputComponent.h"
#include "InputActionValue.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "InteractableInterface.h"
#include "DrawDebugHelpers.h"
#include "PhysicsEngine/PhysicsHandleComponent.h"
#include "UE5_Ikeda_Portfolio.h"

AUE5_Ikeda_PortfolioCharacter::AUE5_Ikeda_PortfolioCharacter()
{
	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(55.f, 96.0f);
	
	// Create the first person mesh that will be viewed only by this character's owner
	FirstPersonMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("First Person Mesh"));

	FirstPersonMesh->SetupAttachment(GetMesh());
	FirstPersonMesh->SetOnlyOwnerSee(true);
	FirstPersonMesh->FirstPersonPrimitiveType = EFirstPersonPrimitiveType::FirstPerson;
	FirstPersonMesh->SetCollisionProfileName(FName("NoCollision"));

	// Create the Camera Component	
	FirstPersonCameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("First Person Camera"));
	FirstPersonCameraComponent->SetupAttachment(FirstPersonMesh, FName("head"));
	FirstPersonCameraComponent->SetRelativeLocationAndRotation(FVector(-2.8f, 5.89f, 0.0f), FRotator(0.0f, 90.0f, -90.0f));
	FirstPersonCameraComponent->bUsePawnControlRotation = true;
	FirstPersonCameraComponent->bEnableFirstPersonFieldOfView = true;
	FirstPersonCameraComponent->bEnableFirstPersonScale = true;
	FirstPersonCameraComponent->FirstPersonFieldOfView = 70.0f;
	FirstPersonCameraComponent->FirstPersonScale = 0.6f;

	// configure the character comps
	GetMesh()->SetOwnerNoSee(true);
	GetMesh()->FirstPersonPrimitiveType = EFirstPersonPrimitiveType::WorldSpaceRepresentation;

	GetCapsuleComponent()->SetCapsuleSize(34.0f, 96.0f);

	// Configure character movement
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;
	GetCharacterMovement()->AirControl = 0.5f;

	PhysicsHandle = CreateDefaultSubobject<UPhysicsHandleComponent>( TEXT( "PhysicsHandle" ) );
}

void AUE5_Ikeda_PortfolioCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{	
	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &AUE5_Ikeda_PortfolioCharacter::DoJumpStart);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &AUE5_Ikeda_PortfolioCharacter::DoJumpEnd);

		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AUE5_Ikeda_PortfolioCharacter::MoveInput);

		// Looking/Aiming
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AUE5_Ikeda_PortfolioCharacter::LookInput);
		EnhancedInputComponent->BindAction(MouseLookAction, ETriggerEvent::Triggered, this, &AUE5_Ikeda_PortfolioCharacter::LookInput);
	
		// Interact
		EnhancedInputComponent->BindAction(InteractAction, ETriggerEvent::Started, this, &AUE5_Ikeda_PortfolioCharacter::InteractInput);

		// InteractEKey
		EnhancedInputComponent->BindAction(InteractEKeyAction, ETriggerEvent::Started, this, &AUE5_Ikeda_PortfolioCharacter::InteractEKeyInput);
	}
	else
	{
		UE_LOG(LogUE5_Ikeda_Portfolio, Error, TEXT("'%s' Failed to find an Enhanced Input Component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}
}


void AUE5_Ikeda_PortfolioCharacter::MoveInput(const FInputActionValue& Value)
{
	// get the Vector2D move axis
	FVector2D MovementVector = Value.Get<FVector2D>();

	// pass the axis values to the move input
	DoMove(MovementVector.X, MovementVector.Y);

}

void AUE5_Ikeda_PortfolioCharacter::LookInput(const FInputActionValue& Value)
{
	// get the Vector2D look axis
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	// pass the axis values to the aim input
	DoAim(LookAxisVector.X, LookAxisVector.Y);

}

void AUE5_Ikeda_PortfolioCharacter::DoAim(float Yaw, float Pitch)
{
	if (GetController())
	{
		// pass the rotation inputs
		AddControllerYawInput(Yaw);
		AddControllerPitchInput(Pitch);
	}
}

void AUE5_Ikeda_PortfolioCharacter::DoMove(float Right, float Forward)
{
	if (GetController())
	{
		// pass the move inputs
		AddMovementInput(GetActorRightVector(), Right);
		AddMovementInput(GetActorForwardVector(), Forward);
	}
}

void AUE5_Ikeda_PortfolioCharacter::DoJumpStart()
{
	// pass Jump to the character
	Jump();
}

void AUE5_Ikeda_PortfolioCharacter::DoJumpEnd()
{
	// pass StopJumping to the character
	StopJumping();
}

void AUE5_Ikeda_PortfolioCharacter::InteractInput(const FInputActionValue& Value) {
	Interact();
}

void AUE5_Ikeda_PortfolioCharacter::InteractEKeyInput( const FInputActionValue& Value ) {
	InteractEKey( );
}

//インタラクト
void AUE5_Ikeda_PortfolioCharacter::Interact( ) {
	FVector CameraLocation;
	FRotator CameraRotation;
	GetActorEyesViewPoint( CameraLocation, CameraRotation );

	FVector TraceEnd = CameraLocation + ( CameraRotation.Vector( ) * 300.0f ); // 3メートル前方

	FHitResult HitResult;
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor( this );

	bool bHit = GetWorld( )->LineTraceSingleByChannel(
		HitResult,
		CameraLocation,
		TraceEnd,
		ECC_Visibility,
		QueryParams
	);

	//DrawDebugLine(GetWorld(), CameraLocation, TraceEnd, FColor::Red, false, 2.0f, 0, 1.0f);

	if ( bHit && HitResult.GetActor( ) ) {
		AActor* HitActor = HitResult.GetActor( );

		// ヒットしたアクターがインターフェースを保持しているか確認
		if ( HitActor->Implements<UInteractableInterface>( ) ) {
			// インターフェース経由で Interact 関数を実行
			IInteractableInterface::Execute_Interact( HitActor, this );
		}
	}
}

void AUE5_Ikeda_PortfolioCharacter::InteractEKey( ) {
	// すでに視線が合っている対象があれば、それに対して Eキー用インタラクトを実行
	if ( CurrentFocusedActor && CurrentFocusedActor->Implements<UInteractableInterface>( ) ) {
		IInteractableInterface::Execute_InteractEKey( CurrentFocusedActor, this );
	}
}

void AUE5_Ikeda_PortfolioCharacter::Tick(float DeltaTime ) {
	Super::Tick( DeltaTime );
	if ( PhysicsHandle && PhysicsHandle->GetGrabbedComponent( ) ) {

		UPrimitiveComponent* GrabbedComp = PhysicsHandle->GetGrabbedComponent();
		if (GrabbedComp->GetComponentLocation().Z < GetActorLocation().Z - GrabbedComp->GetComponentLocation().Z)
		{
			PhysicsHandle->ReleaseComponent();
			return;
		}

		FVector TargetLocation = FirstPersonCameraComponent->GetComponentLocation( ) + ( FirstPersonCameraComponent->GetForwardVector( ) * 200.0f );
		FRotator TargetRotation = FirstPersonCameraComponent->GetComponentRotation( );

		PhysicsHandle->SetTargetLocationAndRotation( TargetLocation, TargetRotation );
	}
	UpdateFocusActor( );
}

void AUE5_Ikeda_PortfolioCharacter::UpdateFocusActor( ) {
	FVector CameraLocation;
	FRotator CameraRotation;
	GetActorEyesViewPoint( CameraLocation, CameraRotation );

	FVector TraceEnd = CameraLocation + ( CameraRotation.Vector( ) * 500.0f );

	FHitResult HitResult;
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor( this );

	bool bHit = GetWorld( )->LineTraceSingleByChannel(
		HitResult,
		CameraLocation,
		TraceEnd,
		ECC_Visibility,
		QueryParams
	);

	AActor* HitActor = ( bHit && HitResult.GetActor( ) && HitResult.GetActor( )->Implements<UInteractableInterface>( ) )
		? HitResult.GetActor( )
		: nullptr;

	// 視線の先が別のアクターに変わった時だけ通知を送る
	if ( CurrentFocusedActor != HitActor ) {
		if ( CurrentFocusedActor ) {
			IInteractableInterface::Execute_EndFocus( CurrentFocusedActor );
		}

		CurrentFocusedActor = HitActor;

		if ( CurrentFocusedActor ) {
			IInteractableInterface::Execute_BeginFocus( CurrentFocusedActor );
		}
	}
}