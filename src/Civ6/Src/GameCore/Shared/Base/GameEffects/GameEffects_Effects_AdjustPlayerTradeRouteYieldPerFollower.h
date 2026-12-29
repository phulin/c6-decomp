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

class AdjustPlayerTradeRouteYieldPerFollower final : public GameEffects::Effects::PlayerEffect {
    GameCore::FixedPoint m_Amount;
    GameCore::YieldTypes m_YieldType;
public:
    // XP2 declaration 0x23514d0
    static const char * GetTypeName();
    // XP2 declaration 0x23514e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23514f0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23515b0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x2351600
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
