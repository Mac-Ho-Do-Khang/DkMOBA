#include "Animation/DkAnimNotify_SendGameplayEvent.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "GameplayTagsManager.h"

void UDkAnimNotify_SendGameplayEvent::Notify(
	USkeletalMeshComponent*			 MeshComp, 
	UAnimSequenceBase*				 Animation, 
	const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);

	if (!MeshComp || !MeshComp->GetOwner())
	{
		return;
	}

	if (!UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(MeshComp->GetOwner()))
	{
		return;
	}

	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(
		MeshComp->GetOwner(),
		GameplayEventTag,
		FGameplayEventData{}
	);
}

FString UDkAnimNotify_SendGameplayEvent::GetNotifyName_Implementation() const
{
	if (GameplayEventTag.IsValid())
	{
		TArray<FName> TagNameParts;
		UGameplayTagsManager::Get().SplitGameplayTagFName(GameplayEventTag, TagNameParts);
		return TagNameParts.Last().ToString();
	}

	return "N/A";
}
