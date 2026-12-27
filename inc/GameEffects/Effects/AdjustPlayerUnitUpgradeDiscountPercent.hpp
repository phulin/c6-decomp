#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerUnitUpgradeDiscountPercent final : public GameEffects::Effects::PlayerEffect {
    int m_iAmount;
public:
    // XP2 declaration 0x2351e80
    static const char * GetTypeName();
    // XP2 declaration 0x2351e90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2351ea0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2351f20
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x2351f40
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
