#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/RandomEventTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerRandomEventsAvoided final : public GameEffects::Effects::PlayerEffect {
    GameCore::RandomEventTypes m_Event;
public:
    // XP2 declaration 0x23d4220
    static const char * GetTypeName();
    // XP2 declaration 0x23d4230
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d4240
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d42b0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d42d0
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
