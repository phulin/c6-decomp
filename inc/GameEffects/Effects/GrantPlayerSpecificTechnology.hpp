#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/TechTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class GrantPlayerSpecificTechnology final : public GameEffects::Effects::PlayerEffect {
    GameCore::TechTypes m_TechType;
public:
    // XP2 declaration 0x236c1f0
    static const char * GetTypeName();
    // XP2 declaration 0x236c200
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236c210
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x236c280
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x236c2d0
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x236c2e0
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
