#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/RandomEventTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustRandomEventNoUnitDamage final : public GameEffects::Effects::PlayerEffect {
    GameCore::RandomEventTypes m_Event;
    bool m_NoDamage;
public:
    // XP2 declaration 0x23d63d0
    static const char * GetTypeName();
    // XP2 declaration 0x23d63e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d63f0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d6490
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d64c0
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
