// AlienCharacter.cpp
#include "AlienCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Animation/AnimInstance.h"
#include "Animation/AnimMontage.h"

AAlienCharacter::AAlienCharacter()
{
	PrimaryActorTick.bCanEverTick = false;

	// Turn to face the direction it crawls, not the controller's view direction
	bUseControllerRotationYaw = false;
	if (UCharacterMovementComponent* Move = GetCharacterMovement())
	{
		Move->bOrientRotationToMovement = true;
		Move->RotationRate = FRotator(0.f, 360.f, 0.f);
		Move->MaxWalkSpeed = PatrolSpeed;
	}
}

void AAlienCharacter::BeginPlay()
{
	Super::BeginPlay();
	SetChasing(false); // start in patrol mode with the editor-set PatrolSpeed
}

void AAlienCharacter::SetChasing(bool bChasing)
{
	if (UCharacterMovementComponent* Move = GetCharacterMovement())
	{
		Move->MaxWalkSpeed = bChasing ? ChaseSpeed : PatrolSpeed;
	}
}

bool AAlienCharacter::IsInAttackRange(const AActor* Target) const
{
	if (!Target)
	{
		return false;
	}
	// Horizontal distance only, so height differences (crawling vs standing) do not matter
	return FVector::Dist2D(GetActorLocation(), Target->GetActorLocation()) <= AttackRange;
}

bool AAlienCharacter::PlayAttack(AActor* Target)
{
	const double Now = GetWorld()->GetTimeSeconds();
	if (bIsAttacking || !AttackMontage || Now - LastAttackTime < AttackCooldown)
	{
		return false;
	}

	UAnimInstance* Anim = GetMesh() ? GetMesh()->GetAnimInstance() : nullptr;
	if (!Anim)
	{
		return false;
	}

	// Face the target before jumping
	if (Target)
	{
		FVector ToTarget = Target->GetActorLocation() - GetActorLocation();
		ToTarget.Z = 0.f;
		SetActorRotation(ToTarget.Rotation());
	}

	bIsAttacking = true;
	LastAttackTime = Now;
	GetCharacterMovement()->StopMovementImmediately();

	Anim->Montage_Play(AttackMontage);

	FOnMontageEnded EndDelegate;
	EndDelegate.BindUObject(this, &AAlienCharacter::OnAttackMontageEnded);
	Anim->Montage_SetEndDelegate(EndDelegate, AttackMontage);

	if (LungeStrength > 0.f)
	{
		LaunchCharacter(GetActorForwardVector() * LungeStrength + FVector(0.f, 0.f, LungeStrength * 0.4f), true, true);
	}

	UE_LOG(LogTemp, Log, TEXT("Alien: jump attack on %s"), *GetNameSafe(Target));
	return true;
}

void AAlienCharacter::OnAttackMontageEnded(UAnimMontage* Montage, bool bInterrupted)
{
	bIsAttacking = false;
}