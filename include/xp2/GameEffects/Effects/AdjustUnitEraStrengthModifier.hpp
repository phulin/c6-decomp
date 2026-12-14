#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitEraStrengthModifier : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2357110
    static const char * GetTypeName();
    // XP2 declaration 0x2357120
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2357130
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23571b0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23571e0
    virtual bool Remove(GameEffects::UnitReference object);
    // XP2 declaration 0x2357210
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x2432e80
    virtual ~AdjustUnitEraStrengthModifier();
    // XP2 declaration 0x24b6cd0
    AdjustUnitEraStrengthModifier();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
