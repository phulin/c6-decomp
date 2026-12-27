#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/GovernmentSlotTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustGovernmentSlotType final : public GameEffects::Effects::PlayerEffect {
    GameCore::GovernmentSlotTypes m_GovernmentSlotType;
public:
    // XP2 declaration 0x234cea0
    static const char * GetTypeName();
    // XP2 declaration 0x234ceb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234cec0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x234cf30
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x234cf50
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
