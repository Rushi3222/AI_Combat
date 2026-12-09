// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"

//for AI perception
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Sight.h"
#include "Perception/AIPerceptionTypes.h"

#include "Navigation/PathFollowingComponent.h"


#include "EnemyAIController.generated.h"

/**
 *
 */
UCLASS()
class AIPROJECT_API AEnemyAIController : public AAIController
{
	GENERATED_BODY()

protected:

	virtual void OnPossess(APawn* InPawn) override;

	virtual void OnMoveCompleted(FAIRequestID RequestId, const FPathFollowingResult& Result) override;

	//AI perception componet

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI")
	TObjectPtr<UAIPerceptionComponent> AIPerception;

	UPROPERTY()
	TObjectPtr<UAISenseConfig_Sight> SightConfig;

	UFUNCTION()
	void OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus
	);

private:

	int32 CurrentPatrolPointIndex;

	FTimerHandle Patrol_TimerHandle;

	void MoveToNextPatrolPoint();

public:

	AEnemyAIController();


	// this is for the AI chase towards the player when detected
private:
	bool bISChasing = false;

	AActor* TargetActor = nullptr;

	void StartChasing(AActor * Target);
	void StopChasing();

	//this is for the checking the range of attack 
	float AttackRange = 200.0f;

	void CheckRangeForAttack();

	FTimerHandle AttackCheckTimerHandle;

	//this is for the the actual attack performing
	FTimerHandle AttackTimerHandle;

	void PerformAttack();

public:

	UPROPERTY(BlueprintReadOnly,Category = "AI")
	bool bIsAttacking = false;




};
