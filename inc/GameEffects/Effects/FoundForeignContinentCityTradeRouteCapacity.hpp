#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class FoundForeignContinentCityTradeRouteCapacity final : public GameEffects::Effects::PlayerEffect {
    int m_Amount;
public:
    // XP2 declaration 0x23dc820
    static const char * GetTypeName();
    // XP2 declaration 0x23dc830
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23dc860
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23dc8e0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23dc900
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x23dc920
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
