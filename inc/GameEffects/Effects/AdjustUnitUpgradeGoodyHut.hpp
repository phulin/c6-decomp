#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitUpgradeGoodyHut final : public GameEffects::Effects::UnitEffect {
    int m_Amount;
public:
    // XP2 declaration 0x235be20
    static const char * GetTypeName();
    // XP2 declaration 0x235be30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235be40
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x235bec0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x235bf10
    virtual bool Remove(GameEffects::UnitReference object);
    // XP2 declaration 0x235bf20
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
