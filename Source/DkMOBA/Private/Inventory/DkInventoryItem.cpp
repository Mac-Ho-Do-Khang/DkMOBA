#include "Inventory/DkInventoryItem.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "GAS/DkAbilitySystemStatics.h"
#include "GameplayEffect.h"
#include "Inventory/DkPrimaryDA_ShopItem.h"

FDkInventoryItemHandle::FDkInventoryItemHandle()
	: HandleId(GetInvalidHandleId())
{
}

FDkInventoryItemHandle::FDkInventoryItemHandle(uint32 InHandleId)
	: HandleId(InHandleId)
{
}

FDkInventoryItemHandle FDkInventoryItemHandle::CreateNewHandle()
{
	return FDkInventoryItemHandle(GenerateNextHandleId());
}

FDkInventoryItemHandle FDkInventoryItemHandle::InvalidHandle()
{
	static FDkInventoryItemHandle InvalidHandle{ FDkInventoryItemHandle{} };
	return InvalidHandle;
}

bool FDkInventoryItemHandle::IsValid() const
{
	return HandleId != GetInvalidHandleId();
}

uint32 FDkInventoryItemHandle::GenerateNextHandleId()
{
	static uint32 StaticHandleId = 1; // Start from 1 to avoid using 0 as a valid handle
	return StaticHandleId++;
}

uint32 FDkInventoryItemHandle::GetInvalidHandleId()
{
	return 0; // 0 is considered an invalid handle ID
}

bool operator==(const FDkInventoryItemHandle& Lhs, const FDkInventoryItemHandle& Rhs)
{
	return Lhs.GetHandleId() == Rhs.GetHandleId();
}

uint32 GetTypeHash(const FDkInventoryItemHandle& KeyHandle)
{
	return KeyHandle.GetHandleId();
}

bool UDkInventoryItem::IsValid() const
{
	return ShopItem != nullptr;
}

UDkInventoryItem::UDkInventoryItem()
{
	StackCount = 1;
}

void UDkInventoryItem::InitializeItem(const FDkInventoryItemHandle& NewHandle, const UDkPrimaryDA_ShopItem* NewShopItem)
{
	Handle = NewHandle;
	ShopItem = NewShopItem;
}

void UDkInventoryItem::ApplyGASModifications(UAbilitySystemComponent* AbilitySystemComponent)
{
	if (!ShopItem || !AbilitySystemComponent)
	{
		return;
	}

	if (!AbilitySystemComponent->GetOwner() || !AbilitySystemComponent->GetOwner()->HasAuthority())
	{
		return;
	}

	TSubclassOf<UGameplayEffect> EquipEffectClass{ ShopItem->GetEffectUponEquip() };
	if (EquipEffectClass)
	{
		AppliedEquipEffectHandle = AbilitySystemComponent->BP_ApplyGameplayEffectToSelf(
			EquipEffectClass, 1, AbilitySystemComponent->MakeEffectContext()
		);
	}

	TSubclassOf<UGameplayAbility> GrantedAbilityClass{ ShopItem->GetAbilityGrantedUponUse() };
	if (GrantedAbilityClass)
	{
		const FGameplayAbilitySpec* FoundAbilitySpec{ AbilitySystemComponent->FindAbilitySpecFromClass(GrantedAbilityClass) };
		if (FoundAbilitySpec)
		{
			GrantedAbilitySpecHandle = FoundAbilitySpec->Handle;
		}
		else
		{
			GrantedAbilitySpecHandle = AbilitySystemComponent->GiveAbility(FGameplayAbilitySpec{ GrantedAbilityClass });
		}
	}
}

void UDkInventoryItem::RemoveGASModifications(UAbilitySystemComponent* AbilitySystemComponent)
{
	if (!ShopItem || !AbilitySystemComponent)
	{
		return;
	}

	if (AppliedEquipEffectHandle.IsValid())
	{
		AbilitySystemComponent->RemoveActiveGameplayEffect(AppliedEquipEffectHandle);
	}

	if (GrantedAbilitySpecHandle.IsValid())
	{
		AbilitySystemComponent->SetRemoveAbilityOnEnd(GrantedAbilitySpecHandle);
	}
}

bool UDkInventoryItem::TryActivateGrantedAbility(UAbilitySystemComponent* AbilitySystemComponent)
{
	if (!GrantedAbilitySpecHandle.IsValid() || !AbilitySystemComponent)
	{
		return false;
	}

	if (AbilitySystemComponent->TryActivateAbility(GrantedAbilitySpecHandle))
	{
		return true;
	}

	return false;
}

void UDkInventoryItem::ApplyConsumeEffects(UAbilitySystemComponent* AbilitySystemComponent)
{
	if (!ShopItem || !AbilitySystemComponent)
	{
		return;
	}

	if (TSubclassOf<UGameplayEffect> ConsumeEffectClass{ ShopItem->GetEffectUponConsume() })
	{
		AbilitySystemComponent->BP_ApplyGameplayEffectToSelf(
			ConsumeEffectClass, 1, AbilitySystemComponent->MakeEffectContext()
		);
	}
}

int UDkInventoryItem::GetStackCount() const
{
	return StackCount;
}

bool UDkInventoryItem::SetStackCount(int NewStackCount)
{
	if (NewStackCount > 0 && NewStackCount <= ShopItem->GetMaxStackCount())
	{
		StackCount = NewStackCount;
		return true;
	}


	return false;
}

bool UDkInventoryItem::IncrementStackCount()
{
	if (IsStackFull())
	{
		return false;
	}

	++StackCount;
	return true;
}

bool UDkInventoryItem::DecrementStackCount()
{
	--StackCount;

	if (StackCount <= 0)
	{
		return false;
	}

	return true;
}

void UDkInventoryItem::SetSlotNumber(int NewSlotNumber)
{
	SlotNumber = NewSlotNumber;
}

bool UDkInventoryItem::IsStackFull() const
{
	return StackCount >= ShopItem->GetMaxStackCount();
}

bool UDkInventoryItem::IsForShopItem(const UDkPrimaryDA_ShopItem* ShopItemToCheck) const
{
	return ShopItemToCheck && ShopItem == ShopItemToCheck;
}

bool UDkInventoryItem::IsGrantingAbility(TSubclassOf<UGameplayAbility> AbilityToCheck) const
{
	if (!ShopItem || !AbilityToCheck)
	{
		return false;
	}

	TSubclassOf<UGameplayAbility> GrantedAbilityClass{ ShopItem->GetAbilityGrantedUponUse() };
	return GrantedAbilityClass && GrantedAbilityClass == AbilityToCheck;
}

bool UDkInventoryItem::IsGrantingAnyAbility() const
{
	if (!ShopItem)
	{
		return false;
	}
	
	TSubclassOf<UGameplayAbility> GrantedAbilityClass{ ShopItem->GetAbilityGrantedUponUse() };
	return GrantedAbilityClass != nullptr;
}
