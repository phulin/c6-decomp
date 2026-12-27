#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustSpyCounterspyEntireCity final : public GameEffects::Effects::UnitEffect {
    bool m_bEntireCity;
public:
    // XP2 declaration 0x23d6d20
    static const char * GetTypeName();
    // XP2 declaration 0x23d6d30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d6d40
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d6dc0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23d6de0
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
