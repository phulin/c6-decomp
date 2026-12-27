#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerAlwaysFullReligiousTourism final : public GameEffects::Effects::PlayerEffect {
    bool m_bEnable;
public:
    // XP2 declaration 0x234e0a0
    static const char * GetTypeName();
    // XP2 declaration 0x234e0b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234e0c0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x234e120
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x234e140
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
