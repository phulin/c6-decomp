#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustGrievanceDecay final : public GameEffects::Effects::PlayerEffect {
    int m_Amount;
public:
    // XP2 declaration 0x23d14d0
    static const char * GetTypeName();
    // XP2 declaration 0x23d14e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d1510
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d1590
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d15b0
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d15d0
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
