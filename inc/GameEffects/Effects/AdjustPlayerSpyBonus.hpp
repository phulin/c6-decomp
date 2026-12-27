#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerSpyBonus final : public GameEffects::Effects::PlayerEffect {
    bool m_bOffense;
    int m_iAmount;
public:
    // XP2 declaration 0x2350050
    static const char * GetTypeName();
    // XP2 declaration 0x2350060
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2350070
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2350120
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x2350160
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
