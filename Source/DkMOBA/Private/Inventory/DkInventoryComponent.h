#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "DkInventoryComponent.generated.h"

class UAbilitySystemComponent;
class UDkPrimaryDA_ShopItem;


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class UDkInventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:	

	UDkInventoryComponent();

	/** @brief Attempts to purchase the specified shop item by checking if the owner has enough gold and then applying the item's effects if the purchase is successful. */
	void TryPurchaseShopItem(const UDkPrimaryDA_ShopItem* ShopItem);

	/** @brief Returns the current amount of gold the owner of this inventory component has. */
	float GetGoldAmount() const;

protected:

	/** @brief Called when the game starts. */
	virtual void BeginPlay() override;

private:

	/** @brief Gets the ability system component associated with the owner of this inventory component. */
	UPROPERTY()
	TObjectPtr<UAbilitySystemComponent> OwnerAbilitySystemComponent;

// ----------------------------------------------------------------------------
//								Server-side logic
// ----------------------------------------------------------------------------
		
private:

	UFUNCTION(Server, Reliable, WithValidation)
	void ServerPurchaseShopItem(const UDkPrimaryDA_ShopItem* ShopItem);

};
