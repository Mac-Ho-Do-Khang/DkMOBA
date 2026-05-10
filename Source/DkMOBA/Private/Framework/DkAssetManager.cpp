#include "Framework/DkAssetManager.h"
#include "Character/DkPrimaryDA_CharacterDefinition.h"

UDkAssetManager& UDkAssetManager::Get()
{
	if (UDkAssetManager * Singleton{ Cast<UDkAssetManager>(GEngine->AssetManager.Get()) })
	{
		return *Singleton;
	}
	else
	{
		UE_LOG(LogLoad, Fatal, TEXT("Invalid Asset Manager Class!"));
		return *NewObject<UDkAssetManager>();
	}
}

void UDkAssetManager::LoadShopItems(const FStreamableDelegate& LoadFinishedCallback)
{
	LoadPrimaryAssetsWithType(
		UDkPrimaryDA_ShopItem::GetShopItemAssetType(), 
		TArray<FName>{},
		FStreamableDelegate::CreateUObject(this, &UDkAssetManager::OnShopItemsLoadFinished, LoadFinishedCallback)
	);
}

void UDkAssetManager::LoadCharacterDefinitions(const FStreamableDelegate& LoadFinishedCallback)
{
	LoadPrimaryAssetsWithType(
		UDkPrimaryDA_CharacterDefinition::GetCharacterDefinitionAssetType(),
		TArray<FName>{},
		LoadFinishedCallback
	);
}

bool UDkAssetManager::GetLoadedShopItems(TArray<const UDkPrimaryDA_ShopItem*>& OutLoadedShopItems) const
{
	TArray<UObject*> LoadedObjects;
	bool bShopItemsLoaded{ GetPrimaryAssetObjectList(UDkPrimaryDA_ShopItem::GetShopItemAssetType(), LoadedObjects) };

	if (bShopItemsLoaded)
	{
		for (UObject* LoadedObject : LoadedObjects)
		{
			if (const UDkPrimaryDA_ShopItem* LoadedShopItem{ Cast<UDkPrimaryDA_ShopItem>(LoadedObject) })
			{
				OutLoadedShopItems.Add(LoadedShopItem);
			}
		}
	}

	return bShopItemsLoaded;
}

bool UDkAssetManager::GetLoadedCharacterDefinitions(TArray<UDkPrimaryDA_CharacterDefinition*>& OutLoadedCharacterDefinitions) const
{
	TArray<UObject*> LoadedObjects;
	bool bCharacterDefinitionsLoaded{ 
		GetPrimaryAssetObjectList(UDkPrimaryDA_CharacterDefinition::GetCharacterDefinitionAssetType(), LoadedObjects) 
	};

	if (bCharacterDefinitionsLoaded)
	{
		for (UObject* LoadedObject : LoadedObjects)
		{
			if (UDkPrimaryDA_CharacterDefinition* LoadedCharacterDefinition{ Cast<UDkPrimaryDA_CharacterDefinition>(LoadedObject) })
			{
				OutLoadedCharacterDefinitions.Add(LoadedCharacterDefinition);
			}
		}
	}

	return bCharacterDefinitionsLoaded;
}

const FDkShopItemCollection* UDkAssetManager::GetCombinationsForShopItem(const UDkPrimaryDA_ShopItem* IngredientItem) const
{
	return ShopItemCombinationMap.Find(IngredientItem);
}

const FDkShopItemCollection* UDkAssetManager::GetIngredientsForShopItem(const UDkPrimaryDA_ShopItem* ShopItem) const
{
	return ShopItemIngredientMap.Find(ShopItem);
}

void UDkAssetManager::OnShopItemsLoadFinished(FStreamableDelegate LoadFinishedCallback)
{
	LoadFinishedCallback.ExecuteIfBound();
	BuildShopItemMaps();
}

void UDkAssetManager::BuildShopItemMaps()
{
	TArray<const UDkPrimaryDA_ShopItem*> LoadedShopItems;
	if (GetLoadedShopItems(LoadedShopItems))
	{
		for (const UDkPrimaryDA_ShopItem* ShopItem : LoadedShopItems)
		{
			if (ShopItem->GetShopItemIngredients().Num() == 0)
			{
				continue;
			}

			TArray<const UDkPrimaryDA_ShopItem*> IngredientItems;
			for (const TSoftObjectPtr<UDkPrimaryDA_ShopItem>& Ingredient : ShopItem->GetShopItemIngredients())
			{
				UDkPrimaryDA_ShopItem* IngredientItem = Ingredient.LoadSynchronous();
				IngredientItems.Add(IngredientItem);
				AddToCombinationMap(IngredientItem, ShopItem);
			}
				
			ShopItemIngredientMap.Add(ShopItem, FDkShopItemCollection{ IngredientItems });
		}
	}
}

void UDkAssetManager::AddToCombinationMap(const UDkPrimaryDA_ShopItem* IngredientItem, const UDkPrimaryDA_ShopItem* ShopItem)
{
	FDkShopItemCollection* CombinationCollection = ShopItemCombinationMap.Find(IngredientItem);
	if (CombinationCollection)
	{
		if (!CombinationCollection->ContainsShopItem(ShopItem))
		{
			CombinationCollection->AddShopItem(ShopItem);
		}
	}
	else
	{
		ShopItemCombinationMap.Add(IngredientItem, FDkShopItemCollection{ TArray<const UDkPrimaryDA_ShopItem*>{ ShopItem } });
	}
}

