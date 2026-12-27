#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerLoyaltyMartialLawModifier final : public GameEffects::Effects::PlayerEffect {
    int m_iDelta;
public:
    // XP2 declaration 0x23a79b0
    static const char * GetTypeName();
    // XP2 declaration 0x23a79c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a79d0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a7a50
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23a7a70
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
