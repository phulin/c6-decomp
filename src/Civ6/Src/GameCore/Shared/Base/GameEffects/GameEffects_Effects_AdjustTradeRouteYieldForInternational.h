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

class AdjustTradeRouteYieldForInternational final : public GameEffects::Effects::PlayerEffect {
    GameCore::YieldTypes m_Yield;
    GameCore::FixedPoint m_Amount;
    bool m_Intercontinental;
public:
    // XP2 declaration 0x2354db0
    static const char * GetTypeName();
    // XP2 declaration 0x2354dc0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2354dd0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2354ec0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x2354f10
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
