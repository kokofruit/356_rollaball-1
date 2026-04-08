// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "Perception/AIPerceptionTypes.h"
#include "EnemyAIController.generated.h"

class UAISenseConfig_Sight;

/**
 * 
 */
UCLASS()
class ROLLABALL_API AEnemyAIController : public AAIController
{
	GENERATED_BODY()

public:
	AEnemyAIController();

	UFUNCTION(BlueprintCallable, Category="AI")
	void MoveToNextPatrolPoint();

protected:
	virtual void OnPossess(APawn* InPawn) override;

	/** Perception component */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="AI")
	UAIPerceptionComponent* PerceptionComp;

	/** Sight configuration */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="AI")
	UAISenseConfig_Sight* SightConfig;

	// Patrolling
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="AI")
	TArray<AActor*> PatrolPoints;

	int32 CurrentPatrolPointIndex;


	bool bIsChasingPlayer = false;

	virtual void OnMoveCompleted(FAIRequestID RequestID, EPathFollowingResult::Type Result) override;

	/** Called when perception updates */
	UFUNCTION()
	void OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus);

	// virtual void BeginPlay() override;

private:
	APawn* ControlledPawn;
};
