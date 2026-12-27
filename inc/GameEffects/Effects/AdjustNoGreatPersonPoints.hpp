#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/GreatPersonClassTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustNoGreatPersonPoints final : public GameEffects::Effects::PlayerEffect {
    GameCore::GreatPersonClassTypes m_GreatPersonClass;
public:
    // XP2 declaration 0x23d2290
    static const char * GetTypeName();
    // XP2 declaration 0x23d22a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d22b0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d2320
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d2340
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
