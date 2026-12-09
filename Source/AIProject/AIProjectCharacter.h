// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Logging/LogMacros.h"

#include "Blueprint/UserWidget.h"
#include "Animation/AnimMontage.h"

#include "AIProjectCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UInputMappingContext;
class UInputAction;
struct FInputActionValue;

class UPlayerHealthWidget;


DECLARE_LOG_CATEGORY_EXTERN(LogTemplateCharacter, Log, All);

UCLASS(config=Game)
class AAIProjectCharacter : public ACharacter
{
	GENERATED_BODY()

	/** Camera boom positioning the camera behind the character */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* CameraBoom;

	/** Follow camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FollowCamera;
	
	/** MappingContext */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputMappingContext* DefaultMappingContext;

	/** Jump Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* JumpAction;

	/** Move Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* MoveAction;

	/** Look Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* LookAction;

public:
	AAIProjectCharacter();
	

protected:

	/** Called for movement input */
	void Move(const FInputActionValue& Value);

	/** Called for looking input */
	void Look(const FInputActionValue& Value);
			

protected:
	// APawn interface
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
	// To add mapping context
	virtual void BeginPlay()override;

public:
	/** Returns CameraBoom subobject **/
	FORCEINLINE class USpringArmComponent* GetCameraBoom() const { return CameraBoom; }
	/** Returns FollowCamera subobject **/
	FORCEINLINE class UCameraComponent* GetFollowCamera() const { return FollowCamera; }

	//this is the health system for the character , from this the AI Enemy will reduce the health make the character dead
	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category ="Health")
	float MaxHealth = 100.0f;

	UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category = "Health")
	float CurrentHealth = 100.0f;

	UFUNCTION()
	void HandleDamage(AActor* DamagedActor, float Damage, const UDamageType* DamageType, AController* InstigatedBy, AActor* DamageCauser);


	//this is for the Game Over UI part
	//when the health of charcter is 0 and character is dead  then the game over UI will be displayed  

	UPROPERTY(EditDefaultsOnly,Category = "UI")
	TSubclassOf<UUserWidget> GameOverWidgetClass;

	UPROPERTY()
	TObjectPtr<UUserWidget>GameOverWidget;

	//this is for the PlayerHealthBar UI part
	UPROPERTY(EditDefaultsOnly,Category = "UI")
	TSubclassOf<UPlayerHealthWidget> PlayerHealthWidgetClass;

	UPROPERTY()
	TObjectPtr<UPlayerHealthWidget> PlayerHealthWidget;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Health")
	bool IsDead = false;


	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Health")
	float  AttackDamage = 25.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Health")
	float AttackRange = 200.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Health")
	bool bIsAttacking = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* AttackAction;

	void Attack();

	//this for the attack cooldown fro the next attack
	UPROPERTY(Editanywhere,BlueprintReadWrite,Category="Combat")
	float AttackCooldown = 1.0f;

	FTimerHandle AttackCoolDownTimer;

	void ResetAttack();

	UPROPERTY(EditAnywhere,BluePrintReadOnly,Category = "Combat")
	TObjectPtr<UAnimMontage>AttackMontage;

	UFUNCTION(BlueprintCallable,Category = "Combat")
	void PerformAttackHit();

};

