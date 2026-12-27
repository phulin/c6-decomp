#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustAutoThemedBuildingsWithXSlots final : public GameEffects::Effects::PlayerEffect {
    int m_Amount;
    bool m_bIsWonder;
public:
    // XP2 declaration 0x23cdce0
    static const char * GetTypeName();
    // XP2 declaration 0x23cdcf0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23cdd00
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23cddb0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23cddf0
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
