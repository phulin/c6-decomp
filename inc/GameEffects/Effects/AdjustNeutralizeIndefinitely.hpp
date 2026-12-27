#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustNeutralizeIndefinitely final : public GameEffects::Effects::PlayerEffect {
    bool m_bNeutralizedIndefinitely;
public:
    // XP2 declaration 0x23a5600
    static const char * GetTypeName();
    // XP2 declaration 0x23a5610
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a5620
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a5680
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23a56d0
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
