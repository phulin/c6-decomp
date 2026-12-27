#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/YieldTypes.hpp"
#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class GrantUnitNaturalWonderYield final : public GameEffects::Effects::UnitEffect {
    GameCore::YieldTypes m_YieldType;
    int m_Amount;
public:
    // XP2 declaration 0x236e390
    static const char * GetTypeName();
    // XP2 declaration 0x236e3a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236e3b0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x236e470
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x236e570
    virtual bool Remove(GameEffects::UnitReference object);
    // XP2 declaration 0x236e580
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
