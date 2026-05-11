#include "Widgets/DkAbilityGaugeWidget.h"
#include "Abilities/GameplayAbility.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "GAS/DkAbilitySystemStatics.h"
#include "GAS/DkAttributeSet.h"
#include "GAS/DkPlayerAttributeSet.h"
#include "Widgets/DkAbilityTooltipWidget.h"

void UDkAbilityGaugeWidget::NativeConstruct()
{
	Super::NativePreConstruct();

	AbilityCooldownCounterText->SetVisibility(ESlateVisibility::Hidden);

	UAbilitySystemComponent* OwnerASC{ UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetOwningPlayerPawn()) };
	if (OwnerASC)
	{
		OwnerASC->AbilityCommittedCallbacks.AddUObject(this, &UDkAbilityGaugeWidget::OnAbilityCommitted);
		OwnerASC->AbilitySpecDirtiedCallbacks.AddUObject(this, &UDkAbilityGaugeWidget::OnAbilitySpecDirtied);
		OwnerASC->GetGameplayAttributeValueChangeDelegate(UDkPlayerAttributeSet::GetUpgradePointsAttribute())
			.AddUObject(this, &UDkAbilityGaugeWidget::OnUpgradePointsChanged);
		OwnerASC->GetGameplayAttributeValueChangeDelegate(UDkAttributeSet::GetManaAttribute())
			.AddUObject(this, &UDkAbilityGaugeWidget::OnManaChanged);

		// Set the initial state of the upgrade points display based on the current value of the attribute
		bool bUpgradePointsAttributeFound{ false };
		float CurrentUpgradePoints{ 
			OwnerASC->GetGameplayAttributeValue(UDkPlayerAttributeSet::GetUpgradePointsAttribute(), bUpgradePointsAttributeFound) 
		};

		if (bUpgradePointsAttributeFound)
		{
			FOnAttributeChangeData InitialUpgradePointsChangeData;
			InitialUpgradePointsChangeData.NewValue = CurrentUpgradePoints;
			OnUpgradePointsChanged(InitialUpgradePointsChangeData);
		}
	}

	OwnerAbilitySystemComponent = OwnerASC;

	CooldownWholeFormattingOptions.MaximumFractionalDigits = 0;
	CooldownOneDecimalsFormattingOptions.MaximumFractionalDigits = 1;

	// Set the initial level of the ability to 0 (unlearnt)
	AbilityLevelGauge->GetDynamicMaterial()->SetScalarParameterValue(AbilityLevelParameterName, 0);
}

void UDkAbilityGaugeWidget::NativeOnListItemObjectSet(UObject* ListItemObject)
{
	IUserObjectListEntry::NativeOnListItemObjectSet(ListItemObject);
	AbilityCDO = Cast<UGameplayAbility>(ListItemObject);

	float AbilityRawCooldownDuration{ UDkAbilitySystemStatics::GetStaticCooldownDurationForAbility(AbilityCDO) };
	float AbilityRawManaCost{ UDkAbilitySystemStatics::GetStaticManaCostForAbility(AbilityCDO) };

	AbilityCostText->SetText(FText::AsNumber(AbilityRawManaCost));
	AbilityCooldownDurationText->SetText(FText::AsNumber(AbilityRawCooldownDuration));
}

void UDkAbilityGaugeWidget::ConfigureWithWidgetData(const FDkAbilityWidgetData* WidgetData)
{
	if (AbilityIcon && WidgetData)
	{
		AbilityIcon->GetDynamicMaterial()->SetTextureParameterValue(
			IconMaterialParameterName, WidgetData->AbilityIconTexture.LoadSynchronous()
		);

		CreateTooltipWidget(WidgetData);
	}
}

void UDkAbilityGaugeWidget::OnAbilityCommitted(UGameplayAbility* CommittedAbility)
{
	if (CommittedAbility && CommittedAbility->GetClass()->GetDefaultObject() == AbilityCDO)
	{
		float AbilityCooldownTimeRemaining{}, AbilityCooldownDuration{};

		CommittedAbility->GetCooldownTimeRemainingAndDuration(
			CommittedAbility->GetCurrentAbilitySpecHandle(), 
			CommittedAbility->GetCurrentActorInfo(),
			AbilityCooldownTimeRemaining, 
			AbilityCooldownDuration
		);

		StartCooldownDisplay(AbilityCooldownTimeRemaining, AbilityCooldownDuration);
	}
}

void UDkAbilityGaugeWidget::OnAbilitySpecDirtied(const FGameplayAbilitySpec& DirtiedSpec)
{
	if (DirtiedSpec.Ability != AbilityCDO)
	{
		return;
	}

	AbilityLevelGauge->GetDynamicMaterial()->SetScalarParameterValue(AbilityLevelParameterName, DirtiedSpec.Level);

	bIsAbilityLearnt = DirtiedSpec.Level > 0;
	UpdateCanAbilityBeCasted();

	float NewAbilityCooldownDuration{
		UDkAbilitySystemStatics::GetCooldownDurationForAbility(AbilityCDO, *OwnerAbilitySystemComponent, DirtiedSpec.Level)
	};
	float NewAbilityCost{
		UDkAbilitySystemStatics::GetManaCostForAbility(AbilityCDO, *OwnerAbilitySystemComponent, DirtiedSpec.Level)
	};
	AbilityCooldownDurationText->SetText(FText::AsNumber(NewAbilityCooldownDuration));
	AbilityCostText->SetText(FText::AsNumber(NewAbilityCost));
}

void UDkAbilityGaugeWidget::OnUpgradePointsChanged(const FOnAttributeChangeData& ChangedData)
{
	bool bHasUpgradePoints{ ChangedData.NewValue > 0 };
	const FGameplayAbilitySpec* AbilitySpec{ GetAbilitySpec() };

	if (AbilitySpec)
	{
		if (UDkAbilitySystemStatics::IsAbilityAtMaxLevel(*AbilitySpec))
		{
			AbilityIcon->GetDynamicMaterial()->SetScalarParameterValue(AbilityUpgradePointsAvailableParameterName, 0);
			return;
		}
	}

	AbilityIcon->GetDynamicMaterial()->SetScalarParameterValue(
		AbilityUpgradePointsAvailableParameterName, bHasUpgradePoints ? 1 : 0
	);
}

void UDkAbilityGaugeWidget::OnManaChanged(const FOnAttributeChangeData& ChangedData)
{
	UpdateCanAbilityBeCasted();
}

void UDkAbilityGaugeWidget::UpdateCanAbilityBeCasted()
{
	bool bCanAbilityBeCasted{ bIsAbilityLearnt };

	const FGameplayAbilitySpec* AbilitySpec{ GetAbilitySpec() };
	if (AbilitySpec)
	{
		if (OwnerAbilitySystemComponent 
			&& !UDkAbilitySystemStatics::CheckCostForAbility(*AbilitySpec, *OwnerAbilitySystemComponent))
		{
			bCanAbilityBeCasted = false;
		}
	}

	AbilityIcon->GetDynamicMaterial()->SetScalarParameterValue(AbilityCastableParameterName, bCanAbilityBeCasted ? 1 : 0);
}

void UDkAbilityGaugeWidget::StartCooldownDisplay(float CooldownTimeRemaining, float CooldownDuration)
{
	AbilityCooldownCounterText->SetVisibility(ESlateVisibility::Visible);
	AbilityCooldownCounterText->SetText(FText::AsNumber(FMath::CeilToInt(CooldownTimeRemaining)));
	CachedAbilityCooldownDuration = CooldownDuration;
	CachedAbilityCooldownTimeRemaining = CooldownTimeRemaining;

	GetWorld()->GetTimerManager().SetTimer(
		CooldownTimerHandle, this,
		&UDkAbilityGaugeWidget::OnAbilityCooldownFinished,
		CachedAbilityCooldownTimeRemaining
	);

	GetWorld()->GetTimerManager().SetTimer(
		CooldownUpdateTimerHandle, this,
		&UDkAbilityGaugeWidget::UpdateCooldownDisplay,
		CooldownUpdateInterval,
		true // Looping
	);
}

void UDkAbilityGaugeWidget::OnAbilityCooldownFinished()
{
	CachedAbilityCooldownDuration = CachedAbilityCooldownTimeRemaining;
	AbilityCooldownCounterText->SetVisibility(ESlateVisibility::Hidden);
	GetWorld()->GetTimerManager().ClearTimer(CooldownUpdateTimerHandle);
	AbilityIcon->GetDynamicMaterial()->SetScalarParameterValue(CooldownProgressMaterialParameterName, 1.f);
}

void UDkAbilityGaugeWidget::UpdateCooldownDisplay()
{
	CachedAbilityCooldownTimeRemaining -= CooldownUpdateInterval;

	FNumberFormattingOptions* FormattingOptionsToUse{ 
		CachedAbilityCooldownTimeRemaining > 1.0f ? &CooldownWholeFormattingOptions : &CooldownOneDecimalsFormattingOptions 
	};
	AbilityCooldownCounterText->SetText(FText::AsNumber(CachedAbilityCooldownTimeRemaining, FormattingOptionsToUse));

	AbilityIcon->GetDynamicMaterial()->SetScalarParameterValue(
		CooldownProgressMaterialParameterName, 1.f - CachedAbilityCooldownTimeRemaining / CachedAbilityCooldownDuration
	);
}

const FGameplayAbilitySpec* UDkAbilityGaugeWidget::GetAbilitySpec()
{
	if (!OwnerAbilitySystemComponent || !AbilityCDO)
	{
		return nullptr;
	}

	if (!CachedAbilitySpecHandle.IsValid())
	{
		FGameplayAbilitySpec* FoundAbilitySpec{ OwnerAbilitySystemComponent->FindAbilitySpecFromClass(AbilityCDO->GetClass()) };
		if (FoundAbilitySpec)
		{
			CachedAbilitySpecHandle = FoundAbilitySpec->Handle;
			return FoundAbilitySpec;
		}
	}

	return OwnerAbilitySystemComponent->FindAbilitySpecFromHandle(CachedAbilitySpecHandle);
}

void UDkAbilityGaugeWidget::CreateTooltipWidget(const FDkAbilityWidgetData* AbilityWidgetData)
{
	if (!AbilityTooltipWidgetClass || !AbilityWidgetData)
	{
		return;
	}

	UDkAbilityTooltipWidget* TooltipWidget{ CreateWidget<UDkAbilityTooltipWidget>(GetOwningPlayer(), AbilityTooltipWidgetClass)};
	if (TooltipWidget)
	{
		TooltipWidget->SetAbilityInformation(
			AbilityWidgetData->AbilityName,
			AbilityWidgetData->AbilityDescription,
			AbilityWidgetData->AbilityIconTexture.LoadSynchronous(),
			UDkAbilitySystemStatics::GetStaticCooldownDurationForAbility(AbilityCDO),
			UDkAbilitySystemStatics::GetStaticManaCostForAbility(AbilityCDO)
		);

		SetToolTip(TooltipWidget);
	}
}