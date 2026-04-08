// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyAIController.h"

#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Sight.h"

AEnemyAIController::AEnemyAIController()
{
	// Create perception component
	PerceptionComp = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("PerceptionComp"));
	SetPerceptionComponent(*PerceptionComp);


	// Create sight config
	SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("SightConfig"));
	SightConfig->SightRadius = 1500.f;
	SightConfig->LoseSightRadius = 1800.f;
	SightConfig->PeripheralVisionAngleDegrees = 70.f;
	SightConfig->SetMaxAge(2.f);

	// Detect only enemies (players)
	SightConfig->DetectionByAffiliation.bDetectEnemies = true;
	SightConfig->DetectionByAffiliation.bDetectFriendlies = true;
	SightConfig->DetectionByAffiliation.bDetectNeutrals = true;

	// Register sight sense
	PerceptionComp->ConfigureSense(*SightConfig);
	PerceptionComp->SetDominantSense(SightConfig->GetSenseImplementation());

	// Bind perception callback
	PerceptionComp->OnTargetPerceptionUpdated.AddDynamic(
		this, &AEnemyAIController::OnTargetPerceptionUpdated
	);
	
	// Init patrolling stuff
	CurrentPatrolPointIndex = 0;
}

void AEnemyAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	ControlledPawn = InPawn;
	
	UE_LOG(LogTemp, Warning, TEXT("AI Possessed Pawn: %s"), *InPawn->GetName());
}

void AEnemyAIController::OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus)
{

	if (!Actor || !ControlledPawn)
	{
		UE_LOG(LogTemp, Warning, TEXT("Perception updated: Actor/ControlledPawn was NULL"));
		return;
	}
	
	APawn* PlayerPawn = Cast<APawn>(Actor);
	if (!PlayerPawn) return;
	
	if (Stimulus.WasSuccessfullySensed())
	{
		bIsChasingPlayer = true;
		MoveToActor(PlayerPawn, 5.f);
	}
	else
	{
		bIsChasingPlayer = false;
		MoveToNextPatrolPoint();
	}
	
}

void AEnemyAIController::MoveToNextPatrolPoint()
{
	// early return if there are no points
	if (PatrolPoints.Num() == 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("There are no points to patrol."));
		return;
	}
	
	UE_LOG(LogTemp, Warning, TEXT("Well at least this is runnign"));
	
	AActor* NextPoint = PatrolPoints[CurrentPatrolPointIndex];
	MoveToActor(NextPoint, 5.f);
	
	CurrentPatrolPointIndex = (CurrentPatrolPointIndex + 1) % PatrolPoints.Num();
}

void AEnemyAIController::OnMoveCompleted(FAIRequestID RequestID, EPathFollowingResult::Type Result)
{
	Super::OnMoveCompleted(RequestID, Result);
	
	// only continue patrolling if not chasing
	if (!bIsChasingPlayer) MoveToNextPatrolPoint();
	
}

