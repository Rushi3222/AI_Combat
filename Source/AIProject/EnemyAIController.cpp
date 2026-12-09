// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyAIController.h"

#include "EnemyCharacter.h"

#include "TimerManager.h"

#include "Kismet/GameplayStatics.h"


void AEnemyAIController::OnPossess(APawn* InPawn)
{

	Super::OnPossess(InPawn);

	CurrentPatrolPointIndex = 0;


	MoveToNextPatrolPoint();





}

void AEnemyAIController::OnMoveCompleted(FAIRequestID RequestID, const FPathFollowingResult& Result)
{

	Super::OnMoveCompleted(RequestID, Result);

	//this is becasue when the AI Enemy is chasing the player index will not increase
	if (bISChasing)
	{
		return;
	}

	AEnemyCharacter* Enemy = Cast<AEnemyCharacter>(GetPawn());

	if (!Enemy || Enemy->PatrolPoints.Num() == 0)
	{

		UE_LOG(LogTemp, Warning, TEXT("No Patrol Points!"));
	   	return;
	}

	CurrentPatrolPointIndex = (CurrentPatrolPointIndex + 1) % Enemy->PatrolPoints.Num();
	UE_LOG(LogTemp, Warning,TEXT("Next Patrol Index: %d"), CurrentPatrolPointIndex);

	GetWorldTimerManager().SetTimer(Patrol_TimerHandle, this, &AEnemyAIController::MoveToNextPatrolPoint, 1.0f, false);



}

void AEnemyAIController::OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus)
{
	if (!Actor)
	{
		return;

	}

	if (Stimulus.WasSuccessfullySensed())
	{   
		//this will  happen when the player is get in the sight
		StartChasing(Actor);


	}
	else
	{  

		// this will happen when the player is go out of the range of sight
		StopChasing();
	}








}

void AEnemyAIController::MoveToNextPatrolPoint()
{

	AEnemyCharacter* Enemy = Cast<AEnemyCharacter>(GetPawn());

	if (!Enemy || Enemy->PatrolPoints.Num() == 0)
	{
		return;
	}

	if (!Enemy->PatrolPoints.IsValidIndex(CurrentPatrolPointIndex))
	{
		CurrentPatrolPointIndex = 0;


	}

	AActor* TargetPoint = Enemy->PatrolPoints[CurrentPatrolPointIndex];

	if (TargetPoint)
	{

		MoveToActor(TargetPoint, 50.0f);


	}



}

AEnemyAIController::AEnemyAIController()
{
	AIPerception = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("AI Perception"));

	SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("SightConfig"));

	SightConfig->SightRadius = 1500.0f;
	SightConfig->LoseSightRadius = 1900.0f;

	SightConfig->PeripheralVisionAngleDegrees = 70.0f;

	SightConfig->DetectionByAffiliation.bDetectEnemies = true;
	SightConfig->DetectionByAffiliation.bDetectFriendlies = true;
	SightConfig->DetectionByAffiliation.bDetectNeutrals = true;

	AIPerception->ConfigureSense(*SightConfig);

	AIPerception->SetDominantSense(SightConfig->GetSenseImplementation());

	AIPerception->OnTargetPerceptionUpdated.AddDynamic(this, &AEnemyAIController::OnTargetPerceptionUpdated);

}


//this code is of chasing the player
void AEnemyAIController::StartChasing(AActor* Target)
{
	TargetActor = Target;
	bISChasing = true;

	GetWorldTimerManager().ClearTimer(Patrol_TimerHandle);

	MoveToActor(TargetActor, 100.0f);

	GetWorldTimerManager().SetTimer(AttackCheckTimerHandle, this, &AEnemyAIController::CheckRangeForAttack,0.2f,true);
}


//this function for the stopping the chasing of the player when player is out of the range or the sight
// and also clearing the timer of the attack checking 
// also setting the target actor to null
void AEnemyAIController::StopChasing()
{
	bISChasing = false;
	TargetActor = nullptr;

	StopMovement();

	MoveToNextPatrolPoint();

	GetWorldTimerManager().ClearTimer(AttackCheckTimerHandle);
}


//this functio is used for the checking the is player in the range of attack,
// if the player is in the range of attacck  the attack function gets called and enemy will attaack on the player

void AEnemyAIController::CheckRangeForAttack()
	{

	  if (!TargetActor)return; //checks is this the actor means the player , if its not player it will return

	  APawn* EnemyPawn = GetPawn();

	  if (!EnemyPawn) return;

	  float Distance = FVector::Dist(EnemyPawn->GetActorLocation(), TargetActor->GetActorLocation());

	  if (Distance <= AttackRange)
	  {
		  StopMovement();

		  AEnemyAIController* Enemy = Cast<AEnemyAIController>(GetPawn());

		  if (Enemy)
		  {
			  Enemy->bIsAttacking = true;
		  }


		 // UE_LOG(LogTemp, Warning, TEXT("Enemy is in attack range!"));
		   

		  if (!GetWorldTimerManager().IsTimerActive(AttackTimerHandle))
		  {
			  GetWorldTimerManager().SetTimer(
				  AttackTimerHandle, this, &AEnemyAIController::PerformAttack, 1.5f, true, 0.0f);
			  
		  }
	  }
	  else
	  { 

		  AEnemyAIController* Enemy = Cast<AEnemyAIController>(GetPawn());
		  
		  if (Enemy)
		  {
			  Enemy->bIsAttacking = false;
		  }
		  
		  GetWorldTimerManager().ClearTimer(AttackTimerHandle);

		  MoveToActor(TargetActor, 100.0f);
	  }

	}
//this function  is for the actual attack perform
void AEnemyAIController::PerformAttack()
{
	if (!TargetActor) return;

	APawn* EnemyPawn = GetPawn();

	if (!EnemyPawn) return;

	UGameplayStatics::ApplyDamage(TargetActor, 10.0f, this, EnemyPawn, nullptr);

	//UE_LOG(LogTemp, Warning, TEXT(" Enemy attacked on the player"));


}
