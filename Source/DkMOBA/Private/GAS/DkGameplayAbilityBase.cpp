#include "GAS/DkGameplayAbilityBase.h"
#include "Components/SkeletalMeshComponent.h"

TObjectPtr<UAnimInstance> UDkGameplayAbilityBase::GetOwnerAnimInstance() const
{
	if (USkeletalMeshComponent * OwnerSkeletalMesh{ GetOwningComponentFromActorInfo() })
	{
		return OwnerSkeletalMesh->GetAnimInstance();
	}

	return nullptr;
}
