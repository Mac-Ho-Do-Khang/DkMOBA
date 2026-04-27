#include "Animation/DkAnimNotify_SendTargetGroup.h"
#include "AbilitySystemBlueprintLibrary.h"

void UDkAnimNotify_SendTargetGroup::Notify(
	USkeletalMeshComponent*			 MeshComp, 
	UAnimSequenceBase*				 Animation, 
	const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);

	if (!MeshComp || !MeshComp->GetOwner())
	{
		return;
	}

	// Need at least 2 sockets to (locations) to perform a trace and send an event with target data.
	if (TargetSocketNames.Num() <= 1)
	{
		return;
	}

	if (!UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(MeshComp->GetOwner()))
	{
		return;
	}

	FGameplayEventData EventData;

	for (int i{ 1 }; i < TargetSocketNames.Num(); ++i)
	{
		FGameplayAbilityTargetData_LocationInfo* LocationInfo{ new FGameplayAbilityTargetData_LocationInfo{} };
		FVector StartLocation{ MeshComp->GetSocketLocation(TargetSocketNames[i - 1]) };
		FVector EndLocation{ MeshComp->GetSocketLocation(TargetSocketNames[i]) };

		LocationInfo->SourceLocation.LiteralTransform.SetLocation(StartLocation);
		LocationInfo->TargetLocation.LiteralTransform.SetLocation(EndLocation);

		EventData.TargetData.Add(LocationInfo);
	}

	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(
		MeshComp->GetOwner(),
		GameplayEventTag,
		EventData
	);
}
