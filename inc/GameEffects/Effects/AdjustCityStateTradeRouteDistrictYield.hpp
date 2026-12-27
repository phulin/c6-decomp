#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/YieldTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustCityStateTradeRouteDistrictYield final : public GameEffects::Effects::PlayerEffect {
    GameCore::YieldTypes m_eYieldType;
    int m_iAmount;
public:
    // XP2 declaration 0x2347c10
    static const char * GetTypeName();
    // XP2 declaration 0x2347c20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2347c30
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2347cf0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x2347d40
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
