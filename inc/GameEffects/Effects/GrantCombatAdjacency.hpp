#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class GrantCombatAdjacency final : public GameEffects::Effects::PlayerEffect {
    bool m_Enable;
public:
    // XP2 declaration 0x236a090
    static const char * GetTypeName();
    // XP2 declaration 0x236a0a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236a0b0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x236a110
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x236a130
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x236a140
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
