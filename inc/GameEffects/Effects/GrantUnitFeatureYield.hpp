#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/FeatureTypes.hpp"
#include "GameCore/YieldTypes.hpp"
#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class GrantUnitFeatureYield final : public GameEffects::Effects::UnitEffect {
    GameCore::FeatureTypes m_FeatureType;
    GameCore::YieldTypes m_YieldType;
    int m_Amount;
public:
    // XP2 declaration 0x236dd80
    static const char * GetTypeName();
    // XP2 declaration 0x236dd90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236dda0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x236de90
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x236df90
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
