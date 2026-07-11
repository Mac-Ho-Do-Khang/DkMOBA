#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AbilitySystemInterface.h"
#include "GameplayEffectTypes.h"
#include "GAS/DkGameplayAbilityTypes.h"
#include "GenericTeamAgentInterface.h"
#include "Widgets/DkRenderActorTargetInterface.h"

#include "DkCharacterBase.generated.h"

class UAIPerceptionStimuliSourceComponent;
class UDkAbilitySystemComponent;
class UDkAttributeSet;
class UDkContextEffectComponent;
class UGameplayAbility;
class UWidgetComponent;

/**
 * @brief Base character class shared by all characters in the game.
 *
 * Hosts the Ability System Component and a base Attribute Set, handles server- and
 * client-side initialization, and provides shared logic for stun, aiming, and
 * attribute-change callbacks. Implements `IAbilitySystemInterface`,
 * `IGenericTeamAgentInterface`, and `IDkRenderActorTargetInterface`.
 */
UCLASS()
class ADkCharacterBase : public ACharacter, 
						 public IAbilitySystemInterface, 
						 public IGenericTeamAgentInterface, 
						 public IDkRenderActorTargetInterface
{
	GENERATED_BODY()

public:
	/** @brief Sets default values for this character's properties */
	ADkCharacterBase();

	/** @brief Called only server-side when the character is possessed by a controller (player or AI) */
	virtual void PossessedBy(AController* NewController) override;

	/** @brief Initializes the character's ability system component and applies initial effects (server-side) */
	void ServerInit();

	/** @brief Initializes the character's ability system component (client-side) */
	void ClientInit();

	/** @brief Checks if this character is locally controlled by the player */
	bool IsLocallyControlledByPlayer() const;

protected:
	/** @brief Called when the game starts or when spawned */
	virtual void BeginPlay() override;

public:
	/** @brief Called every frame */
	virtual void Tick(float DeltaTime) override;

// ----------------------------------------------------------------------------
//							Gameplay Ability System
// ----------------------------------------------------------------------------

public:

	/** 
	 * @brief Returns the ability system component associated with this character
	 * 
	 * Must be implemented by any class that implements `IAbilitySystemInterface` to 
	 * provide access to the ability system component
	 */
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	/** 
	 * @brief Sends a gameplay event with the specified tag and payload to this character's own ability system component.
	 * 
	 * @note The `Reliable` specifier requires 2 implementations of this function: 
	 * - one with `_Implementation` suffix that contains the actual logic, and 
	 * - one with `_Validate` suffix that contains the validation logic.
	 */
	UFUNCTION(Server, Reliable, WithValidation)
	void ServerSendGameplayEventToSelf(const FGameplayTag& EventTag, const FGameplayEventData& Payload);

	/** @brief Returns the map of active abilities and their corresponding input bindings from the ASC. */
	const TMap<EDkAbilityInputID, TSubclassOf<UGameplayAbility>>& GetActiveAbilitiesBindings() const;

protected:

	/** @brief Upgrades the ability associated with the specified input ID by granting the next level of that ability to the character. */
	void UpgradeAbilityWithInputID(EDkAbilityInputID AbilityInputID);

private:

	/** @brief The ability system component that manages this character's abilities and effects */
	UPROPERTY(VisibleDefaultsOnly, Category = "Gameplay Ability")
	UDkAbilitySystemComponent* DkAbilitySystemComponent;

	/** @brief The attribute set that defines this character's attributes (e.g., health, mana, strength) */
	UPROPERTY(VisibleDefaultsOnly, Category = "Gameplay Ability")
	UDkAttributeSet* DkAttributeSet;

	/** @brief Binds delegates to listen for changes in the character's gameplay attributes (e.g., health, mana) */
	void BindGameplayAttributeChangeDelegates();

	/** @brief Callback function that is called whenever the character's move speed attribute changes */
	void OnMoveSpeedAttributeChanged(const FOnAttributeChangeData& Data);

	/** @brief Callback function that is called whenever the character's max health attribute changes */
	void OnMaxHealthAttributeChanged(const FOnAttributeChangeData& Data);

	/** @brief Callback function that is called whenever the character's max mana attribute changes */
	void OnMaxManaAttributeChanged(const FOnAttributeChangeData& Data);

// ----------------------------------------------------------------------------
//									Focusing Logic
// ----------------------------------------------------------------------------

public:

	/** @brief Checks if the character is currently in focus mode (e.g., channeling, aiming, etc.) */
	bool IsInFocusMode() const { return bIsInFocusMode; }

private:

	/** 
	 * @brief Called when the character starts focusing (e.g., channeling an ability, preparing a skillshot, etc.)
	 * 
	 * To be overridden by child classes to expand on the default focus behavior
	 */
	void OnCharacterFocusingStatusUpdated(const FGameplayTag CallbackTag, int32 NewCount);

	/** @brief Whether the character is currently in focus mode (e.g., channeling, aiming, etc.) */
	bool bIsInFocusMode{ false };

// ----------------------------------------------------------------------------
//									Stun Logic
// ----------------------------------------------------------------------------

public:

	/** 
	 * @brief Called when the character gets stunned
	 * 
	 * To be overridden by child classes to expand on the default stun behavior
	 */
	virtual void OnStunned() {}

	/** 
	 * @brief Called when the character is no longer stunned
	 * 
	 * To be overridden by child classes to expand on the default unstun behavior
	 */
	virtual void OnUnstunned() {}

private:

	/** @brief The montage that will be played when the character gets stunned */
	UPROPERTY(EditDefaultsOnly, Category = "Stun")
	UAnimMontage* StunMontage;

	/** 
	 * @brief Callback function that is called whenever the character's stun status changes 
	 * (e.g., when they get stunned or the stun wears off) 
	 */
	UFUNCTION()
	void OnCharacterStunStatusUpdated(const FGameplayTag CallbackTag, int32 NewCount);

// ----------------------------------------------------------------------------
//									Aim Logic
// ----------------------------------------------------------------------------

private:

	/** @brief Updates the character's aiming state by adjusting the relevant camera and movement properties. */
	void UpdateAimingState(bool bIsAiming);

	/** 
	 * @brief Callback function that is called whenever the character's aiming status changes 
	 * (e.g., when they start or stop aiming) 
	 */
	UFUNCTION()
	void OnCharacterAimingStatusUpdated(const FGameplayTag CallbackTag, int32 NewCount);

	/** 
	 * @brief To be overridden by child classes to implement custom logic when the character's aiming status 
	 * changes (e.g., update animation blueprint) 
	 */
	virtual void OnCharacterAimingStatusChanged(bool bIsAiming) {}

// ----------------------------------------------------------------------------
//								Die and Respawn Logic
// ----------------------------------------------------------------------------

public:

	/** @brief Checks if the character is currently alive. */
	bool IsAlive() const;

	/** @brief Checks if the character is currently dead. */
	bool IsDead() const;

	/** @brief Revives the character immediately by removing dead gameplay tag */
	void ReviveCharacter();

private:

	/** @brief Handles the character's death logic, such as playing death animation, disabling input, etc. */
	void Die();

	/** @brief Handles the character's respawn logic, such as resetting attributes, enabling input, etc. */
	void Respawn();

	/** @brief To be overridden by child classes to implement custom logic when the character dies */
	virtual void OnDead() {}

	/** @brief To be overridden by child classes to implement custom logic when the character respawns */
	virtual void OnRespawned() {}

	/** @brief Plays the death montage animation when the character dies */
	void PlayDeathMontage();

	/** 
	 * @brief Callback function that is called when the death montage finishes playing
	 * 
	 * Used to handle any logic that should occur after the death animation 
	 */
	void OnDeathMontageFinished();

	/** @brief Enables or disables ragdoll physics on the character's mesh */
	void SetRagdollEnabled(bool bEnabled);

	/** 
	 * @brief The cached relative transform to apply to the character's mesh when enabling ragdoll physics, 
	 * to ensure it stays in the correct position and orientation 
	 */
	UPROPERTY(EditDefaultsOnly, Category = "Death and Respawn")
	FTransform RagdollMeshRelativeTransform;

	/** @brief The montage that will be played when the character dies */
	UPROPERTY(EditDefaultsOnly, Category = "Death and Respawn")
	UAnimMontage* DeathMontage;

	/** @brief Timer handle for managing the death montage duration and callback */
	FTimerHandle DeathMontageTimerHandle;

	/** 
	 * @brief The offset (in seconds) from the end of the death montage.
	 * 
	 * Negative values will trigger the callback before the montage actually finishes, allowing any necessary logic
	 * that shall be done before the montage actually finishes (e.g., ragdoll)
	 */
	UPROPERTY(EditDefaultsOnly, Category = "Death and Respawn")
	float DeathMontageFinishOffset{ -0.8f };

	/** @brief Callback function that is called whenever the character's death status changes (e.g., when they die or respawn) */
	UFUNCTION()
	void OnCharacterDeathStatusUpdated(const FGameplayTag CallbackTag, int32 NewCount);

// ----------------------------------------------------------------------------
//								Team-based Logic
// ----------------------------------------------------------------------------

public:

	/** @brief Returns the team ID of this controller for AI perception and team-based logic */
	virtual FGenericTeamId GetGenericTeamId() const override;

	/** @brief Sets the team ID of this controller for AI perception and team-based logic */
	virtual void SetGenericTeamId(const FGenericTeamId& NewTeamID) override;

	/** @brief Replicates properties to clients */
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

protected:

	/** @brief Callback function that is called on clients when the team ID is replicated */
	UFUNCTION()
	virtual void OnRep_TeamID();

private:

	/** 
	 * @brief The team ID of this controller for AI perception and team-based logic 
	 * 
	 * @note We re-implement the team ID here in the character class instead of relying on the controller's team ID because:
	 * - In a multiplayer configuration, player controllers may not be available for all clients
	 * - Once the team ID is set, it won't likely change throughout the game, so a little duplicating wouldn't hurt
	 */
	UPROPERTY(ReplicatedUsing = OnRep_TeamID)
	FGenericTeamId TeamID{};

// ----------------------------------------------------------------------------
//										UI
// ----------------------------------------------------------------------------

protected:

	/** 
	 * @brief Sets the visibility of the overhead stats widget
	 * 
	 * @param bVisible Whether the widget should be visible or hidden
	 * @param bClearTimer Whether to clear the visibility update timer when hiding the widget
	 */
	void SetOverheadStatsWidgetVisibility(bool bVisible, bool bClearTimer = true);

private:

	/** @brief Widget component for displaying overhead stats (e.g., health bar, mana bar) above the character */
	UPROPERTY(VisibleDefaultsOnly, Category = "UI")
	UWidgetComponent* OverheadStatsWidgetComponent;

	/** @brief Configures the overhead stats widget to display the character's current attributes */
	void ConfigureOverheadStatsWidget();

	/**
	 * @brief Returns this character's team attitude relative to the local player's pawn
	 * (used to color the overhead health bar: ally vs. enemy vs. neutral)
	 */
	ETeamAttitude::Type GetAttitudeTowardsLocalPlayer() const;

	/** @brief Re-applies the overhead health bar color based on the current team relationship to the local player */
	void RefreshOverheadStatsWidgetTeamColor();

	/** @brief The interval (in seconds) at which the overhead stats widget's visibility will be updated */
	UPROPERTY(VisibleDefaultsOnly, Category = "UI")
	float OverheadStatsWidgetVisibilityUpdateInterval{ 1.f };

	/** 
	 * @brief The distance squared at which the overhead stats widget will be visible to the player
	 * 
	 * Use squared distance for performance reasons to avoid costly square root calculations
	 */
	UPROPERTY(VisibleDefaultsOnly, Category = "UI")
	float OverheadStatsWidgetVisibilityDistanceSquared{ 4000000.f };

	/** @brief Timer handle for periodically updating the visibility of the overhead stats widget */
	FTimerHandle OverheadStatsWidgetVisibilityUpdateTimerHandle;

	/** @brief Updates the visibility of the overhead stats widget based on distance to the player and other factors */
	void UpdateOverheadStatsWidgetVisibility();

// ----------------------------------------------------------------------------
//										AI
// ----------------------------------------------------------------------------

private:

	/** 
	 * @brief The AI perception stimuli source component that allows this character to be sensed by AI using sight, hearing, etc.
	 * 
	 * By default, all pawns are configured to be sensed by AI. However, we only desire CharacterBase and its child classes to be sensed,
	 * so we override default behavior in `AISense.h`:
	 * 
	 * @code
	 *		UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AI Perception", config)
	 *		uint32 bAutoRegisterAllPawnsAsSources : 1;
	 * @endcode
	 * 
	 * by injecting this into `DefaultGame.ini`:
	 * 
	 * @code
	 *		[/Script/AIModule.AISense_Sight]
	 *		bAutoRegisterAllPawnsAsSources=False
	 * @endcode
	 * 
	 * Then re-enable the default behavior by adding this component here and registering it as a stimuli source for the relevant senses.
	 * This is for us to have better control over when characters are and aren't sensed by AI (e.g., disable being sensed when the character is dead or invisible)
	 */
	UPROPERTY()
	UAIPerceptionStimuliSourceComponent* AIPerceptionStimuliSourceComponent;

	/** @brief Set whether AI can sense this character */
	void SetAIPerceptionStimuliSourceEnabled(bool bEnabled);

// ----------------------------------------------------------------------------
//										Audio
// ----------------------------------------------------------------------------

private:

	/** @brief Plays surface-aware motion sounds/particles (footsteps, etc.) driven by "Play Context Effect" anim notifies. */
	UPROPERTY(VisibleAnywhere, Category = "Audio")
	UDkContextEffectComponent* ContextEffectComponent;

// ----------------------------------------------------------------------------
//						Capture Logic for Render Target
// ----------------------------------------------------------------------------

public:

	virtual FVector GetCaptureLocalPosition() const override;

	virtual FRotator GetCaptureLocalRotation() const override;

private:

	/** @brief The local position offset for capturing the character's headshot render target */
	UPROPERTY(EditDefaultsOnly, Category = "Capture")
	FVector HeadshotCaptureLocalPosition;

	/** @brief The local rotation offset for capturing the character's headshot render target */
	UPROPERTY(EditDefaultsOnly, Category = "Capture")
	FRotator HeadshotCaptureLocalRotation;
};
