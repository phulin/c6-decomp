#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class Instance; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Effects_BaseEffect.h"

namespace GameEffects::Effects {

class AttachModifierToAdjacentPlotUnits final : public GameEffects::Effects::BaseEffect {
    GameEffects::Instance * m_pGameEffects;
    GameEffects::ModifierId m_ModifierId;
    GameEffects::ArgumentList m_Arguments;
public:
    // XP2 declaration 0x259a9d0
    AttachModifierToAdjacentPlotUnits() = default;
    AttachModifierToAdjacentPlotUnits(const GameEffects::Effects::AttachModifierToAdjacentPlotUnits &);
    AttachModifierToAdjacentPlotUnits(GameEffects::Effects::AttachModifierToAdjacentPlotUnits &&);
    GameEffects::Effects::AttachModifierToAdjacentPlotUnits & operator=(const GameEffects::Effects::AttachModifierToAdjacentPlotUnits &);
    GameEffects::Effects::AttachModifierToAdjacentPlotUnits & operator=(GameEffects::Effects::AttachModifierToAdjacentPlotUnits &&);
    // XP2 declaration 0x2436980
    // XP2 declaration 0x24369b0
    virtual ~AttachModifierToAdjacentPlotUnits() = default;
    // XP2 declaration 0x23aad10
    static const char * GetTypeName();
    // XP2 declaration 0x23aad20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23aad70
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23aaf50
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x23ab220
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x23ab230
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects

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
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AttachModifierToMinorCivBonusType.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AttachModifierToPlayerType.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AttachUnitModifier.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_GrantRouteInRadius.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_GrantStrengthPerAdjacentUnitType.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Map_RemoveCliffsInDirection.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_TooltippedTrackedValue.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_UnitTeleport.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
namespace GameEffects::Effects {
}
