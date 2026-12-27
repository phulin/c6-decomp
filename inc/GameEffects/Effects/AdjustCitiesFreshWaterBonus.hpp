#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustCitiesFreshWaterBonus final : public GameEffects::Effects::PlayerEffect {
    bool m_bHasBonus;
public:
    // XP2 declaration 0x2345810
    static const char * GetTypeName();
    // XP2 declaration 0x2345820
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2345830
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2345890
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23458b0
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
