#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerPreventHarvestResource final : public GameEffects::Effects::PlayerEffect {
    bool m_bEnable;
public:
    // XP2 declaration 0x23d4140
    static const char * GetTypeName();
    // XP2 declaration 0x23d4150
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d4160
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d41c0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d41f0
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
