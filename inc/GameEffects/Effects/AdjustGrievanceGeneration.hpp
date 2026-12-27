#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustGrievanceGeneration final : public GameEffects::Effects::PlayerEffect {
    int m_Amount;
public:
    // XP2 declaration 0x23d15e0
    static const char * GetTypeName();
    // XP2 declaration 0x23d15f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d1620
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d16a0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d16c0
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d16e0
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
