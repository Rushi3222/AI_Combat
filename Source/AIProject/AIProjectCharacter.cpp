// Copyright Epic Games, Inc. All Rights Reserved.

#include "AIProjectCharacter.h"
#include "Engine/LocalPlayer.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/Controller.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "GameFramework/PlayerController.h"

#include "Kismet/GameplayStatics.h"
#include "DrawDebugHelpers.h"
#include "CollisionShape.h"
#include "PlayerHealthWidget.h"

DEFINE_LOG_CATEGORY(LogTemplateCharacter);

//////////////////////////////////////////////////////////////////////////
// AAIProjectCharacter

AAIProjectCharacter::AAIProjectCharacter()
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
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;

	// Create a camera boom (pulls in towards the player if there is a collision)
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.0f; // The camera follows at this distance behind the character	
	CameraBoom->bUsePawnControlRotation = true; // Rotate the arm based on the controller

	// Create a follow camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName); // Attach the camera to the end of the boom and let the boom adjust to match the controller orientation
	FollowCamera->bUsePawnControlRotation = false; // Camera does not rotate relative to arm

	// Note: The skeletal mesh and anim blueprint references on the Mesh component (inherited from Character) 
	// are set in the derived blueprint asset named ThirdPersonCharacter (to avoid direct content references in C++)
}

void AAIProjectCharacter::BeginPlay()
{
	// Call the base class  
	Super::BeginPlay();

	//health system for the character
	CurrentHealth = MaxHealth;

	OnTakeAnyDamage.AddDynamic(this, &AAIProjectCharacter::HandleDamage);

	//health bar widget
	APlayerController* pc = Cast<APlayerController>(GetController());

	if (pc && PlayerHealthWidgetClass)
	{
		PlayerHealthWidget = CreateWidget<UPlayerHealthWidget>(pc, PlayerHealthWidgetClass);

		if (PlayerHealthWidget)
		{
			PlayerHealthWidget->AddToViewport();
			PlayerHealthWidget->UpdateHealth(1.0f);
		}
	}

}

//////////////////////////////////////////////////////////////////////////
// Input

void AAIProjectCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	// Add Input Mapping Context
	if (APlayerController* PlayerController = Cast<APlayerController>(GetController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
		}
	}

	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent)) {

		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);

		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AAIProjectCharacter::Move);

		// Looking
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AAIProjectCharacter::Look);

		//Attacking
		EnhancedInputComponent->BindAction(AttackAction, ETriggerEvent::Started, this, &AAIProjectCharacter::Attack);
		//EnhancedInputComponent->BindAction(AttackAction, ETriggerEvent::Completed, this, &AAIProjectCharacter::StopAttack);


	}
	else
	{
		UE_LOG(LogTemplateCharacter, Error, TEXT("'%s' Failed to find an Enhanced Input component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}
}

void AAIProjectCharacter::Move(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D MovementVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		// find out which way is forward
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		// get forward vector
		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

		// get right vector 
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		// add movement 
		AddMovementInput(ForwardDirection, MovementVector.Y);
		AddMovementInput(RightDirection, MovementVector.X);
	}
}

void AAIProjectCharacter::Look(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		// add yaw and pitch input to controller
		AddControllerYawInput(LookAxisVector.X);
		AddControllerPitchInput(LookAxisVector.Y);
	}
}

void AAIProjectCharacter::HandleDamage(AActor* DamagedAActor, float Damage, const UDamageType* DamageType, AController* InstigatedBy, AActor* DamageCasuser)
{
	if (IsDead == true)
	{
		return;
	}

	if (IsDead == true) //this if condition checks that player is  dead or not if the plaayer is dead then the damage appling is stops 
	{
		return;

		
	}
	else
	{
		CurrentHealth -= Damage;

		CurrentHealth = FMath::Clamp(CurrentHealth, 0.0f, MaxHealth);


		UE_LOG(LogTemp, Warning, TEXT("Health is:%f"), CurrentHealth);
	}

		

	if (PlayerHealthWidget && MaxHealth > 0.0f)// in this the it checks playerhealthWidget and the Maxhealth should be bigger than the 0 ,
	{                                         //then only this condition will be executed

		const float HealthPercentage = CurrentHealth / MaxHealth;
		PlayerHealthWidget->UpdateHealth(HealthPercentage);
	}


	if (CurrentHealth <= 0.0f)  //checks is the player dead then the code will executes
	{

		IsDead = true;
		//this will avoid the loop of again and game over screen
		UE_LOG(LogTemp, Warning, TEXT("player is dead"));

		APlayerController* PC = Cast<APlayerController>(GetController());

		if (PC && GameOverWidgetClass)
		{
			GameOverWidget = CreateWidget<UUserWidget>(
				PC,
				GameOverWidgetClass
			);

			if (GameOverWidget)
			{
				GameOverWidget->AddToViewport();

				PC->bShowMouseCursor = true;

				FInputModeUIOnly InputMode;
				PC->SetInputMode(InputMode);
			}
		}

		//it will disable the movement of the player
		GetCharacterMovement()->DisableMovement();  

		//this will make NoCollision of the Capsule so that after nothing will be collied with it
		GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
}

void AAIProjectCharacter::Attack()
{
	if (IsDead || bIsAttacking)
	{
		return;
	}

	bIsAttacking = true;

	if (AttackMontage)
	{
		PlayAnimMontage(AttackMontage);
	}

	//this is for the attack cooldown time

	GetWorldTimerManager().SetTimer(AttackCoolDownTimer, this, &AAIProjectCharacter::ResetAttack, AttackCooldown, false);


	UE_LOG(LogTemp, Warning, TEXT("Attack is started"));

	//calculate attack poition in front of player
	FVector Start = GetActorLocation();

	FVector End = Start + (GetActorForwardVector() * AttackRange);

	//this is for the Attack area
	FCollisionShape Sphere = FCollisionShape::MakeSphere(100.0f);

	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);

	TArray<FHitResult>HitResults;

	bool bHit = GetWorld()->SweepMultiByChannel(
		HitResults,
		Start,
		End,
		FQuat::Identity,
		ECC_Pawn,
		Sphere,
		Params
	);

	// Debug visualization
	DrawDebugLine(
		GetWorld(),
		Start,
		End,
		FColor::Red,
		false,
		2.0f
	);

	DrawDebugSphere(
		GetWorld(),
		End,
		100.0f,
		12,
		FColor::Red,
		false,
		2.0f
	);

	if (bHit)
	{
		for (const FHitResult& Hit : HitResults)
		{

			AActor* HitActor = Hit.GetActor();

			if (HitActor)
			{
				UGameplayStatics::ApplyDamage(HitActor, AttackDamage, GetController(), this, UDamageType::StaticClass());
			}

			UE_LOG(LogTemp, Warning, TEXT("Player hit %s"), *HitActor->GetName());

		}
	}


}


//for the resetattack
void AAIProjectCharacter::ResetAttack()
{ 
	bIsAttacking = false;


}

void AAIProjectCharacter::PerformAttackHit()
{
	if (IsDead)
	{
		return;

	}

	FVector Start = GetActorLocation();

	FVector End = Start + GetActorForwardVector() * AttackRange;

	FCollisionShape Sphere = FCollisionShape::MakeSphere(100.0f);

	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);

	TArray<FHitResult>HitResults;

	bool bHit = GetWorld()->SweepMultiByChannel(
		HitResults, Start, End, FQuat::Identity, ECC_Pawn, Sphere, Params
	);

	if (bHit)
	{
		for (const FHitResult& Hit : HitResults)
		{
			AActor* HitActor = Hit.GetActor();

			if (HitActor)
			{
				UGameplayStatics::ApplyDamage(
					HitActor,AttackDamage,GetController(),this,UDamageType::StaticClass()
				);

				UE_LOG(LogTemp, Warning, TEXT("Player hit:%s"), *HitActor->GetName());
			}

		}
	}

}