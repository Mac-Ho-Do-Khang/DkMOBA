#include "Inventory/DkInventoryItem.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "GameplayEffect.h"
#include "GAS/DkAbilitySystemStatics.h"
#include "GAS/DkAttributeSet.h"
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

void UDkInventoryItem::InitializeItem(
	const FDkInventoryItemHandle& NewHandle,
	const UDkPrimaryDA_ShopItem*  NewShopItem,
	UAbilitySystemComponent*	  AbilitySystemComponent)
{
	Handle = NewHandle;
	ShopItem = NewShopItem;
	OwnerAbilitySystemComponent = AbilitySystemComponent;

	if (OwnerAbilitySystemComponent)
	{
		OwnerAbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(UDkAttributeSet::GetManaAttribute())
			.AddUObject(this, &UDkInventoryItem::OnManaUpdated);
	}

	ApplyGASModifications();
}

void UDkInventoryItem::ApplyGASModifications()
{
	if (!ShopItem || !OwnerAbilitySystemComponent)
	{
		return;
	}

	if (!OwnerAbilitySystemComponent->GetOwner() || !OwnerAbilitySystemComponent->GetOwner()->HasAuthority())
	{
		return;
	}

	TSubclassOf<UGameplayEffect> EquipEffectClass{ ShopItem->GetEffectUponEquip() };
	if (EquipEffectClass)
	{
		AppliedEquipEffectHandle = OwnerAbilitySystemComponent->BP_ApplyGameplayEffectToSelf(
			EquipEffectClass, 1, OwnerAbilitySystemComponent->MakeEffectContext()
		);
	}

	TSubclassOf<UGameplayAbility> GrantedAbilityClass{ ShopItem->GetAbilityGrantedUponUse() };
	if (GrantedAbilityClass)
	{
		GrantedAbilitySpecHandle = OwnerAbilitySystemComponent->GiveAbility(FGameplayAbilitySpec{ GrantedAbilityClass });
	}
}

void UDkInventoryItem::OnManaUpdated(const FOnAttributeChangeData& Data)
{
	OnAbilityCanCastStateUpdated.Broadcast(CanCastGrantedAbility());
}

void UDkInventoryItem::RemoveGASModifications()
{
	if (!ShopItem || !OwnerAbilitySystemComponent)
	{
		return;
	}

	OwnerAbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(UDkAttributeSet::GetManaAttribute())
		.RemoveAll(this);

	if (OwnerAbilitySystemComponent->GetOwner()->HasAuthority())
	{
		if (AppliedEquipEffectHandle.IsValid())
		{
			OwnerAbilitySystemComponent->RemoveActiveGameplayEffect(AppliedEquipEffectHandle);
		}

		if (GrantedAbilitySpecHandle.IsValid())
		{
			OwnerAbilitySystemComponent->SetRemoveAbilityOnEnd(GrantedAbilitySpecHandle);
		}
	}
}

bool UDkInventoryItem::TryActivateGrantedAbility()
{
	if (!GrantedAbilitySpecHandle.IsValid() || !OwnerAbilitySystemComponent)
	{
		return false;
	}

	if (OwnerAbilitySystemComponent->TryActivateAbility(GrantedAbilitySpecHandle))
	{
		return true;
	}

	return false;
}

void UDkInventoryItem::ApplyConsumeEffects()
{
	if (!ShopItem || !OwnerAbilitySystemComponent)
	{
		return;
	}

	if (TSubclassOf<UGameplayEffect> ConsumeEffectClass{ ShopItem->GetEffectUponConsume() })
	{
		OwnerAbilitySystemComponent->BP_ApplyGameplayEffectToSelf(
			ConsumeEffectClass, 1, OwnerAbilitySystemComponent->MakeEffectContext()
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

float UDkInventoryItem::GetAbilityCooldownRemaining() const
{
	if (!IsGrantingAnyAbility())
	{
		return 0.f;
	}

	return UDkAbilitySystemStatics::GetCooldownRemainingForAbility(
		GetShopItem()->GetGrantedAbilityCDO(), *OwnerAbilitySystemComponent
	);
}

float UDkInventoryItem::GetAbilityCooldownDuration() const
{
	if (!IsGrantingAnyAbility())
	{
		return 0.f;
	}

	return UDkAbilitySystemStatics::GetCooldownDurationForAbility(
		GetShopItem()->GetGrantedAbilityCDO(), *OwnerAbilitySystemComponent, 1
	);
}

float UDkInventoryItem::GetAbilityCooldownManaCost() const
{
	if (!IsGrantingAnyAbility())
	{
		return 0.f;
	}

	return UDkAbilitySystemStatics::GetManaCostForAbility(
		GetShopItem()->GetGrantedAbilityCDO(), *OwnerAbilitySystemComponent, 1
	);
}

bool UDkInventoryItem::CanCastGrantedAbility() const
{
	if (!IsGrantingAnyAbility() || !OwnerAbilitySystemComponent)
	{
		return false;
	}

	FGameplayAbilitySpec* GrantedAbilitySpec{ OwnerAbilitySystemComponent->FindAbilitySpecFromHandle(GrantedAbilitySpecHandle) };
	if (GrantedAbilitySpec)
	{
		return UDkAbilitySystemStatics::CheckCostForAbility(*GrantedAbilitySpec, *OwnerAbilitySystemComponent);
	}

	return UDkAbilitySystemStatics::CheckStaticCostForAbility(GetShopItem()->GetGrantedAbilityCDO(), *OwnerAbilitySystemComponent);
}

FGameplayAbilitySpecHandle UDkInventoryItem::GetGrantedAbilitySpecHandle()
{
	return GrantedAbilitySpecHandle;
}

void UDkInventoryItem::SetGrantedAbilitySpecHandle(FGameplayAbilitySpecHandle NewGrantedAbilitySpecHandle)
{
	GrantedAbilitySpecHandle = NewGrantedAbilitySpecHandle;
}
