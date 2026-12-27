#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitExperienceLevel final : public GameEffects::Effects::UnitEffect {
    int m_Amount;
public:
    // XP2 declaration 0x2357490
    static const char * GetTypeName();
    // XP2 declaration 0x23574a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23574b0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2357530
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x2357580
    virtual bool Remove(GameEffects::UnitReference object);
    // XP2 declaration 0x2357590
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
