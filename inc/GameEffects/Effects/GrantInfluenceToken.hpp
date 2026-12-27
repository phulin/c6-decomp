#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/YieldTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class GrantInfluenceToken final : public GameEffects::Effects::PlayerEffect {
    GameCore::YieldTypes m_Yield;
    int m_Amount;
public:
    // XP2 declaration 0x236ba10
    static const char * GetTypeName();
    // XP2 declaration 0x236ba20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236ba50
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x236bad0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x236baf0
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x236bb00
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
