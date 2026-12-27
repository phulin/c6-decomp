#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/YieldTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustGreatPersonPatronageDiscountPercent final : public GameEffects::Effects::PlayerEffect {
    GameCore::YieldTypes m_YieldType;
    int m_Amount;
public:
    // XP2 declaration 0x234d0a0
    static const char * GetTypeName();
    // XP2 declaration 0x234d0b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234d0c0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x234d180
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x234d1a0
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
