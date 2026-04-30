#include "Widgets/DkAbilityGaugeWidget.h"
#include "Abilities/GameplayAbility.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "GAS/DkAbilitySystemStatics.h"

void UDkAbilityGaugeWidget::NativeConstruct()
{
	Super::NativePreConstruct();

	AbilityCooldownCounterText->SetVisibility(ESlateVisibility::Hidden);

	UAbilitySystemComponent* OwnerASC{ UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetOwningPlayerPawn()) };
	if (OwnerASC)
	{
		OwnerASC->AbilityCommittedCallbacks.AddUObject(this, &UDkAbilityGaugeWidget::OnAbilityCommitted);
	}

	CooldownWholeFormattingOptions.MaximumFractionalDigits = 0;
	CooldownOneDecimalsFormattingOptions.MaximumFractionalDigits = 1;
}

void UDkAbilityGaugeWidget::NativeOnListItemObjectSet(UObject* ListItemObject)
{
	IUserObjectListEntry::NativeOnListItemObjectSet(ListItemObject);
	AbilityCDO = Cast<UGameplayAbility>(ListItemObject);

	float AbilityCooldownDuration{ UDkAbilitySystemStatics::GetStaticCooldownDurationForAbility(AbilityCDO) };
	float AbilityCost{ UDkAbilitySystemStatics::GetStaticCostForAbility(AbilityCDO) };

	AbilityCostText->SetText(FText::AsNumber(AbilityCost));
	AbilityCooldownDurationText->SetText(FText::AsNumber(AbilityCooldownDuration));
}

void UDkAbilityGaugeWidget::ConfigureWithWidgetData(const FDkAbilityWidgetData* WidgetData)
{
	if (AbilityIcon && WidgetData)
	{
		AbilityIcon->GetDynamicMaterial()->SetTextureParameterValue(
			IconMaterialParameterName, WidgetData->AbilityIconTexture.LoadSynchronous()
		);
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
