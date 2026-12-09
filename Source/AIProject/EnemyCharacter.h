// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "EnemyCharacter.generated.h"

UCLASS()
class AIPROJECT_API AEnemyCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AEnemyCharacter();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	UPROPERTY(EditInstanceOnly,Category = "AI|Patrol")
	TArray<AActor*> PatrolPoints;


	 //this is for the atacking the player when detected
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI")
	bool bIsAttacking = false;

	//this is for the health of the enemy
	UPROPERTY(EditAnywhere,BluePrintReadWrite,Category = "Health")
	float MaxHealth = 100.0f;

	UPROPERTY(VisibleAnywhere, BluePrintReadOnly, Category = "Health")
	float CurrentHealth = 100.0f;

	//Damage Function
	UFUNCTION()
	void HandleDamage(AActor* DamagedActor, float Damage, const UDamageType* DamageType, AController* InstigatedBy, AActor* DamageCauser);

};
