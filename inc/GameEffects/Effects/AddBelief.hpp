#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AddBelief final : public GameEffects::Effects::PlayerEffect {
    int m_iAmount;
public:
    // XP2 declaration 0x23438c0
    static const char * GetTypeName();
    // XP2 declaration 0x23438d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2343910
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23439a0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23439c0
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x23439d0
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
