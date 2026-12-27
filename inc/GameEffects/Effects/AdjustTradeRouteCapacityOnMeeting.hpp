#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustTradeRouteCapacityOnMeeting final : public GameEffects::Effects::PlayerEffect {
    int m_Amount;
public:
    // XP2 declaration 0x23548b0
    static const char * GetTypeName();
    // XP2 declaration 0x23548c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23548d0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2354950
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x2354970
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x2354990
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
