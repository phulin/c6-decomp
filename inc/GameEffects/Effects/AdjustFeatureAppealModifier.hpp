#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/FeatureTypes.hpp"
#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class AdjustFeatureAppealModifier final : public GameEffects::Effects::CityEffect {
    GameCore::FeatureTypes m_Feature;
    int m_Amount;
public:
    // XP2 declaration 0x234c050
    static const char * GetTypeName();
    // XP2 declaration 0x234c060
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234c070
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x234c130
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x234c150
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
