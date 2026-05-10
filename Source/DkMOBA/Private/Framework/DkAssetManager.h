#pragma once

#include "CoreMinimal.h"
#include "Engine/AssetManager.h"
#include "Inventory/DkPrimaryDA_ShopItem.h"

#include "DkAssetManager.generated.h"

class UDkPrimaryDA_CharacterDefinition;

/**
 * @brief Custom Asset Manager that handles asynchronous loading and lookup of shop item data assets.
 *
 * Builds combination and ingredient maps after loading to allow quick queries about
 * item crafting relationships.
 *
 * @note Need to change the asset manager class used in:
 * Project Settings -> Engine - General Settings -> Default Classes -> Asset Manager Class to this class
 */
UCLASS()
class UDkAssetManager : public UAssetManager
{
	GENERATED_BODY()

public:

	/** @brief Get the singleton instance of the asset manager */
	static UDkAssetManager& Get();

	/** @brief Load all the shop items asynchronously */
	void LoadShopItems(const FStreamableDelegate& LoadFinishedCallback);

	/** @brief Load all the character definitions asynchronously */
	void LoadCharacterDefinitions(const FStreamableDelegate& LoadFinishedCallback);

	/** @brief Get all the loaded shop items. Returns `false` if the shop items haven't been loaded yet */
	bool GetLoadedShopItems(TArray<const UDkPrimaryDA_ShopItem*>& OutLoadedShopItems) const;

	/** @brief Get all the loaded character definitions. Returns `false` if the character definitions haven't been loaded yet */
	bool GetLoadedCharacterDefinitions(TArray<UDkPrimaryDA_CharacterDefinition*>& OutLoadedCharacterDefinitions) const;

	/** @brief Get the possible combinations (i.e., which items can be created using this item as an ingredient) for the specified shop item. */
	const FDkShopItemCollection* GetCombinationsForShopItem(const UDkPrimaryDA_ShopItem* IngredientItem) const;

	/** @brief Get the ingredients required to create the specified shop item. */
	const FDkShopItemCollection* GetIngredientsForShopItem(const UDkPrimaryDA_ShopItem* ShopItem) const;

private:

	/** @brief Callback for when the shop items have finished loading */
	void OnShopItemsLoadFinished(FStreamableDelegate LoadFinishedCallback);

	/** @brief Builds the maps that associate shop items with their combinations and ingredients for quick lookup. */
	void BuildShopItemMaps();

	/** 
	 * @brief Adds a shop item to the combination map for each of its ingredients.
	 * 
	 * @param IngredientItem The shop item that serves as an ingredient in a combination.
	 * @param ShopItem The shop item that can be created using the ingredient item, 
	 *			which will be added to the combination map under the ingredient item.
	 */
	void AddToCombinationMap(const UDkPrimaryDA_ShopItem* IngredientItem, const UDkPrimaryDA_ShopItem* ShopItem);

	/** @brief Map of shop items to their possible combinations (i.e., to which items is this item an ingredient of). */
	UPROPERTY()
	TMap<const UDkPrimaryDA_ShopItem*, FDkShopItemCollection> ShopItemCombinationMap;

	/** @brief Map of shop items to their ingredients. */
	UPROPERTY()
	TMap<const UDkPrimaryDA_ShopItem*, FDkShopItemCollection> ShopItemIngredientMap;
	
};
