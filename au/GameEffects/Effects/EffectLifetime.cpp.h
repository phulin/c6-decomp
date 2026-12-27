#if AU < 3
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/IncursionData.hpp"
#include "Localization/ParameterArgument.hpp"
#endif
#if AU < 2
#include "GameCore/Optional.inl"
#include "Platform/StaticHeapAllocator.inl"
#include "TrackedValue.inl"
#include "TrackedValueLoad.inl"
#include "TrackedValueShrinkToFit.inl"
#endif
#if AU < 1
#include "Types/VectorAt.inl"
#include "Types/VectorCapacity.inl"
#endif
#if AU < 3
#include "auto/GameEffects/ArgumentDefinition.inl"
#include "auto/GameEffects/Effects/AdjustAlliancePlayerStrengthModifier.inl"
#include "auto/GameEffects/Effects/AdjustExtraUnitCopyTag.inl"
#include "auto/GameEffects/Effects/AdjustPlayerStrengthModifier.inl"
#include "auto/GameEffects/Effects/AdjustUnitCombatUnitCapture.inl"
#include "auto/GameEffects/Effects/AdjustUnitStrengthFromCulturalIdentity.inl"
#include "auto/GameEffects/Effects/AlliancePlayersShareSuzerain.inl"
#include "auto/GameEffects/Effects/AttachModifierEffect.inl"
#include "auto/GameEffects/Effects/AttachModifierPlotUnitsEffect.inl"
#include "auto/GameEffects/Effects/AttachModifierToAdjacentPlotUnits.inl"
#include "auto/GameEffects/Effects/AttachUnitModifier.inl"
#include "auto/GameEffects/Effects/BaseEffect.inl"
#include "auto/GameEffects/Effects/GrantStrengthPerAdjacentUnitType.inl"
#include "auto/GameEffects/Effects/TooltippedTrackedValue.inl"
#include "auto/GameEffects/Effects/UnitEffect.inl"
#include "auto/TrackedValue.inl"
#endif
