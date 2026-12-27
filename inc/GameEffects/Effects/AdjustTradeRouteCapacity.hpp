#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustTradeRouteCapacity final : public GameEffects::Effects::PlayerEffect {
    int m_Amount;
public:
    // XP2 declaration 0x23547d0
    static const char * GetTypeName();
    // XP2 declaration 0x23547e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23547f0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2354870
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x2354890
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
