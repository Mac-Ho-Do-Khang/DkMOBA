#pragma once

#include "CoreMinimal.h"
#include "Styling/SlateBrush.h"

#include "DkHighlightBorderStyle.generated.h"

/**
 * @brief Reusable style describing a hollow, rounded outline used to highlight a "selected" item.
 *
 * Shared so the same look can be applied in multiple places (e.g. the center node of the crafting
 * tree and the selected entry in the shop) from a single configuration.
 */
USTRUCT()
struct FDkHighlightBorderStyle
{
	GENERATED_BODY()

	/** @brief The color of the highlight outline. */
	UPROPERTY(EditDefaultsOnly, Category = "Highlight")
	FLinearColor Color{ .8f, .8f, .8f, 1.f }; // White-ish

	/** @brief The thickness (in pixels) of the highlight outline. */
	UPROPERTY(EditDefaultsOnly, Category = "Highlight")
	float Width{ 2.5f };

	/** @brief The corner radii (top-left, top-right, bottom-right, bottom-left) of the highlight outline. */
	UPROPERTY(EditDefaultsOnly, Category = "Highlight")
	FVector4 CornerRadii{ 6.f, 6.f, 6.f, 6.f };

	/** @brief How far the highlight is offset from the highlighted widget's edges on each side. */
	UPROPERTY(EditDefaultsOnly, Category = "Highlight")
	FMargin Padding{ 2.5f };

	/** @brief Builds a hollow, rounded outline brush matching this style. */
	FSlateBrush MakeBrush() const;
};
