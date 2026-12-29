#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustTradeRouteYieldPerSpecialtyDistrictForInternational final : public GameEffects::Effects::PlayerEffect {
    GameCore::YieldTypes m_YieldType;
    GameCore::FixedPoint m_Amount;
public:
    // XP2 declaration 0x23a8bc0
    static const char * GetTypeName();
    // XP2 declaration 0x23a8bd0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a8be0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a8ca0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23a8cf0
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
