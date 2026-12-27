#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class DisableGrievanceDecay final : public GameEffects::Effects::PlayerEffect {
    bool m_Disable;
public:
    // XP2 declaration 0x23dc710
    static const char * GetTypeName();
    // XP2 declaration 0x23dc720
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23dc750
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23dc7c0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23dc7e0
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x23dc810
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
