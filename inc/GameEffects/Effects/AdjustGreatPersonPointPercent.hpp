#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/GreatPersonClassTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustGreatPersonPointPercent final : public GameEffects::Effects::PlayerEffect {
    GameCore::GreatPersonClassTypes m_GreatPersonClass;
    int m_Amount;
public:
    // XP2 declaration 0x234d1c0
    static const char * GetTypeName();
    // XP2 declaration 0x234d1d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234d1e0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x234d2a0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x234d2c0
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
