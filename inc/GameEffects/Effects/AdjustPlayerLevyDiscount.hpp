#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerLevyDiscount final : public GameEffects::Effects::PlayerEffect {
    int m_iPercent;
public:
    // XP2 declaration 0x234f340
    static const char * GetTypeName();
    // XP2 declaration 0x234f350
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234f360
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x234f3e0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x234f400
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
