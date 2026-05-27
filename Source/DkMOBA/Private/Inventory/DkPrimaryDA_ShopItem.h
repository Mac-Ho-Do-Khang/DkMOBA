#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "DkPrimaryDA_ShopItem.generated.h"

class UGameplayAbility;
class UGameplayEffect;

/**
 * @brief Container holding an ordered list of shop item references, used for crafting
 * combination and ingredient lookups.
 */
USTRUCT(BlueprintType)
struct FDkShopItemCollection
{
	GENERATED_BODY()

public:

	FDkShopItemCollection();
	FDkShopItemCollection(const TArray<const UDkPrimaryDA_ShopItem*>& InShopItems);

	/** @brief Returns an array of shop items contained in this collection. */
	TArray<const UDkPrimaryDA_ShopItem*> GetShopItems() const;

	/** @brief Adds a shop item to the collection, with an option to allow or disallow duplicates. */
	void AddShopItem(const UDkPrimaryDA_ShopItem* ShopItem, bool bAllowDuplicates = false);

	/** @brief Whether the collection contains a specific shop item. */
	bool ContainsShopItem(const UDkPrimaryDA_ShopItem* ShopItem) const;

private:

	/** @brief An array of shop items that are part of this collection. */
	TArray<const UDkPrimaryDA_ShopItem*> ShopItems;

};

/**
 * @brief Primary Data Asset representing a purchasable item available in the shop.
 *
 * Defines the item's icon, name, description, price, consumable and stackable
 * properties, gameplay effects applied on equip or consume, the ability granted on
 * use, and the ingredient items required to craft it.
 *
 * @note Need to configurate an entry of this class in: Project Settings -> Game - Asset Manager -> Asset Manager -> Add an entry:
 * - Primary Asset Type: the string returned from `GetShopItemAssetType()`
 * - Directories[0]: "/Game/Gameplay/Shop/Items" (where the subclassed primary data assets are placed)
 * - Rules -> Cook Rule: Always Cook
 * 
 * As a result, within `DefaultGame.ini`, there should be an entry like:
 * @code
 *	[/Script/Engine.AssetManagerSettings]
 *		...
 *		+PrimaryAssetTypesToScan=(PrimaryAssetType="ShopItem",AssetBaseClass="/Script/DkMOBA.DkPrimaryDA_ShopItem",bHasBlueprintClasses=False,bIsEditorOnly=False,Directories=((Path="/Game/Gameplay/Shop/Items")),SpecificAssets=,Rules=(Priority=-1,ChunkId=-1,bApplyRecursively=True,CookRule=AlwaysCook))
 *		...
 * @endcode
 */
UCLASS()
class UDkPrimaryDA_ShopItem : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:

	/** @brief Returns the primary asset ID for this shop item, which is used for asset management and referencing. */
	virtual FPrimaryAssetId GetPrimaryAssetId() const override;

	/** @brief Returns the primary asset string type for shop items. */
	static FPrimaryAssetType GetShopItemAssetType();

	/** @brief Returns the icon associated with this shop item. */
	UTexture2D* GetShopItemIcon() const;

	/** @brief Returns the name of this shop item. */
	FText GetShopItemName() const { return ShopItemName; }

	/** @brief Returns the description of this shop item. */
	FText GetShopItemDescription() const { return ShopItemDescription; }

	/** @brief Returns the price of this shop item. */
	float GetShopItemPrice() const { return ShopItemPrice; }

	/** @brief Returns the sell price of this shop item, which is typically a fraction of the original price. */
	float GetShopItemSellPrice() const { return ShopItemPrice * 0.5f; }

	/** @brief Retrieves the class of the gameplay ability granted by this inventory item, if any */
	UGameplayAbility* GetGrantedAbilityCDO() const;

	/** @brief Returns the gameplay effect that is applied when this shop item is consumed. */
	TSubclassOf<UGameplayEffect> GetEffectUponConsume() const { return EffectUponConsume; }

	/** @brief Returns the gameplay effect that is applied when this shop item is equipped. */
	TSubclassOf<UGameplayEffect> GetEffectUponEquip() const { return EffectUponEquip; }

	/** @brief Returns the gameplay ability that is granted to the player upon using this shop item. */
	TSubclassOf<UGameplayAbility> GetAbilityGrantedUponUse() const { return AbilityGrantedUponUse; }

	/** @brief Returns whether this shop item is consumable (i.e., can be used and then removed from inventory). */
	bool IsConsumable() const { return bIsConsumable; }

	/** @brief Returns whether this shop item can be stacked in the inventory. */
	bool IsStackable() const { return bIsStackable; }

	/** @brief Returns whether this shop item is craftable, meaning it has ingredient items required to create it. */
	bool IsCraftable() const { return ShopItemIngredients.Num() > 0; }

	/** @brief Returns the maximum stack count for this shop item if it is stackable. */
	int GetMaxStackCount() const { return MaxStackCount; }

	/** @brief Returns an array of ingredient shop items that are required to create this shop item, if any. */
	TArray<TSoftObjectPtr<UDkPrimaryDA_ShopItem>> GetShopItemIngredients() const { return ShopItemIngredients; }

private:

	/** @brief The icon associated with this shop item, used for UI representation. */
	UPROPERTY(EditDefaultsOnly, Category = "Shop Item")
	TSoftObjectPtr<UTexture2D> ShopItemIcon;
	
	/** @brief The price of this shop item in the in-game currency. */
	UPROPERTY(EditDefaultsOnly, Category = "Shop Item")
	float ShopItemPrice;

	/** @brief The display name of this shop item, shown in the UI. */
	UPROPERTY(EditDefaultsOnly, Category = "Shop Item")
	FText ShopItemName;

	/** @brief A description of this shop item, providing details about its effects and usage. */
	UPROPERTY(EditDefaultsOnly, Category = "Shop Item")
	FText ShopItemDescription;

	/** @brief Whether this shop item is consumable, meaning it can be used and then removed from the player's inventory. */
	UPROPERTY(EditDefaultsOnly, Category = "Shop Item")
	bool bIsConsumable;

	/** @brief The gameplay effect that is applied to the player when this shop item is consumed. */
	UPROPERTY(EditDefaultsOnly, Category = "Shop Item")
	TSubclassOf<UGameplayEffect> EffectUponConsume;

	/** @brief The gameplay effect that is applied to the player when this shop item is equipped. */
	UPROPERTY(EditDefaultsOnly, Category = "Shop Item")
	TSubclassOf<UGameplayEffect> EffectUponEquip;

	/** @brief The gameplay ability that is granted to the player upon using this shop item. */
	UPROPERTY(EditDefaultsOnly, Category = "Shop Item")
	TSubclassOf<UGameplayAbility> AbilityGrantedUponUse;

	/** @brief Whether this shop item can be stacked in the player's inventory, allowing multiple instances to occupy a single inventory slot. */
	UPROPERTY(EditDefaultsOnly, Category = "Shop Item")
	bool bIsStackable{ false };

	/** @brief The maximum number of this shop item that can be stacked in a single inventory slot if it is stackable. */
	UPROPERTY(EditDefaultsOnly, Category = "Shop Item")
	int MaxStackCount{ 5 };

	/** 
	 * @brief An array of ingredient shop items that are required to create this shop item, if it is a composite item. 
	 *
	 * This allows for crafting systems where players can combine multiple items to create a new one. 
	 */
	UPROPERTY(EditDefaultsOnly, Category = "Shop Item")
	TArray<TSoftObjectPtr<UDkPrimaryDA_ShopItem>> ShopItemIngredients;

};
