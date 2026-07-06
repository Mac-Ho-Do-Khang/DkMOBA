#include "Audio/DkAnimNotify_ContextEffect.h"
#include "Audio/DkContextEffectComponent.h"
#include "Components/SkeletalMeshComponent.h"

void UDkAnimNotify_ContextEffect::Notify(
	USkeletalMeshComponent*          MeshComp,
	UAnimSequenceBase*               Animation,
	const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);

	if (!MeshComp)
	{
		return;
	}

	AActor* OwnerActor{ MeshComp->GetOwner() };
	if (!OwnerActor)
	{
		return;
	}

	if (UDkContextEffectComponent* ContextEffectComponent{ OwnerActor->FindComponentByClass<UDkContextEffectComponent>() })
	{
		ContextEffectComponent->PlayContextEffect(MeshComp, Socket, EffectTag, VolumeMultiplier, PitchMultiplier);
	}
}

FString UDkAnimNotify_ContextEffect::GetNotifyName_Implementation() const
{
	return EffectTag.IsValid() ? EffectTag.ToString() : TEXT("Context Effect");
}
