// AlienCharacter.h
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AlienCharacter.generated.h"

class UAnimMontage;

/**
 * The crawling alien enemy.
 * Holds the speeds and attack data; the AI controller / behaviour tree decides WHEN to use them.
 *  - Patrolling: slow crawl (PatrolSpeed)
 *  - Player seen: fast crawl (ChaseSpeed)
 *  - Player within AttackRange: jump attack montage
 */
UCLASS()
class AAlienCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AAlienCharacter();

	/** Switch between slow patrol speed and fast chase speed. */
	UFUNCTION(BlueprintCallable, Category = "Alien")
	void SetChasing(bool bChasing);

	/** True if the target is close enough for the jump attack. */
	UFUNCTION(BlueprintPure, Category = "Alien")
	bool IsInAttackRange(const AActor* Target) const;

	/** Plays the jump attack. Returns false if it could not attack (already attacking, cooldown, no montage). */
	UFUNCTION(BlueprintCallable, Category = "Alien")
	bool PlayAttack(AActor* Target);

	UFUNCTION(BlueprintPure, Category = "Alien")
	bool IsAttacking() const { return bIsAttacking; }

protected:
	virtual void BeginPlay() override;

	/** Crawl speed while patrolling (cm/s). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Alien|Movement")
	float PatrolSpeed = 120.f;

	/** Crawl speed after spotting the player (cm/s). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Alien|Movement")
	float ChaseSpeed = 450.f;

	/** Distance at which the jump attack starts (cm). 100 = 1 metre. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Alien|Attack")
	float AttackRange = 100.f;

	/** Seconds to wait after an attack before attacking again. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Alien|Attack")
	float AttackCooldown = 1.5f;

	/** Optional forward push during the jump (0 = none, try 400-600 if the animation stays in place). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Alien|Attack")
	float LungeStrength = 0.f;

	/** The jump attack montage, e.g. AM_AlienAttack. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Alien|Attack")
	TObjectPtr<UAnimMontage> AttackMontage;

private:
	bool bIsAttacking = false;
	double LastAttackTime = -1000.0;

	UFUNCTION()
	void OnAttackMontageEnded(UAnimMontage* Montage, bool bInterrupted);
};