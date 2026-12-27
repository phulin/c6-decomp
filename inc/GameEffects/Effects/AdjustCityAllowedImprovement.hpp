#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/ImprovementTypes.hpp"
#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class AdjustCityAllowedImprovement final : public GameEffects::Effects::CityEffect {
    GameCore::ImprovementTypes m_eImprovement;
public:
    // XP2 declaration 0x23a2740
    static const char * GetTypeName();
    // XP2 declaration 0x23a2750
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a2760
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a27d0
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x23a27f0
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
