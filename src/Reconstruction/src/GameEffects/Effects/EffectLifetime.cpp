#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustAlliancePlayerStrengthModifier.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustAttackerStrengthModifier.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustCivicBoost.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustDefenderStrengthModifier.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustExtraUnitCopyTag.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustPlayerStrengthModifier.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustPlotYield.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustTechnologyBoost.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustUnitCombatUnitCapture.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustUnitPostCombatYield.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitProduction.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustUnitStrengthFromCulturalIdentity.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AllianceEffect.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AlliancePlayersShareSuzerain.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AttachModifier.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AttachModifiertoPlotUnits.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AttachModifiertoAdjacentPlotUnits.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AttachModifierToMinorCivBonusType.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AttachModifierToPlayerType.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AttachUnitModifier.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_GrantRouteInRadius.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_GrantStrengthPerAdjacentUnitType.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Map_RemoveCliffsInDirection.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_TooltippedTrackedValue.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_UnitTeleport.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.parts/Allocator.inl"
#include "au/GameEffects/Effects/EffectLifetime.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x25fdfd0
TooltippedTrackedValue::TooltippedTrackedValue()
    : m_Amount(0), m_StringHash(0), m_String("") {}

// Linux XP2 RVA 0x2371c70
UnitTeleport::UnitTeleport()
    : m_iMinRange(0), m_iMaxRange(9999), m_bKeepDomain(true) {}

} // namespace GameEffects::Effects
