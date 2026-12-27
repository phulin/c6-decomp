#include "Types/Vector.inl"
#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustAlliancePlayerStrengthModifier.hpp"
#include "GameEffects/Effects/AdjustAttackerStrengthModifier.hpp"
#include "GameEffects/Effects/AdjustCivicBoost.hpp"
#include "GameEffects/Effects/AdjustDefenderStrengthModifier.hpp"
#include "GameEffects/Effects/AdjustExtraUnitCopyTag.hpp"
#include "GameEffects/Effects/AdjustPlayerStrengthModifier.hpp"
#include "GameEffects/Effects/AdjustPlotYield.hpp"
#include "GameEffects/Effects/AdjustTechnologyBoost.hpp"
#include "GameEffects/Effects/AdjustUnitCombatUnitCapture.hpp"
#include "GameEffects/Effects/AdjustUnitPostCombatYield.hpp"
#include "GameEffects/Effects/AdjustUnitProduction.hpp"
#include "GameEffects/Effects/AdjustUnitStrengthFromCulturalIdentity.hpp"
#include "GameEffects/Effects/AllianceEffect.hpp"
#include "GameEffects/Effects/AlliancePlayersShareSuzerain.hpp"
#include "GameEffects/Effects/AttachModifierEffect.hpp"
#include "GameEffects/Effects/AttachModifierPlotUnitsEffect.hpp"
#include "GameEffects/Effects/AttachModifierToAdjacentPlotUnits.hpp"
#include "GameEffects/Effects/AttachModifierToMinorCivBonusType.hpp"
#include "GameEffects/Effects/AttachModifierToPlayerType.hpp"
#include "GameEffects/Effects/AttachUnitModifier.hpp"
#include "GameEffects/Effects/GrantRouteInRadius.hpp"
#include "GameEffects/Effects/GrantStrengthPerAdjacentUnitType.hpp"
#include "GameEffects/Effects/MapRemoveCliffsInDirection.hpp"
#include "GameEffects/Effects/TooltippedTrackedValue.hpp"
#include "GameEffects/Effects/UnitTeleport.hpp"
#include "GameEffects/ArgumentDefinition.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "au/GameEffects/Effects/EffectLifetime.cpp.h"

namespace GameEffects::Effects {




















































// Linux XP2 RVA 0x25fdfd0
TooltippedTrackedValue::TooltippedTrackedValue()
    : m_Amount(0), m_StringHash(0), m_String("") {}

// Linux XP2 RVA 0x2371c70
UnitTeleport::UnitTeleport()
    : m_iMinRange(0), m_iMaxRange(9999), m_bKeepDomain(true) {}

} // namespace GameEffects::Effects
