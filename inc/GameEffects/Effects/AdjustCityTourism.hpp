#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/GreatWorkObjectTypes.hpp"
#include "GameCore/ImprovementTypes.hpp"
#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/BaseEffect.hpp"
#include "GameEffects/ModifierObjectReference.hpp"

namespace GameEffects::Effects {

class AdjustCityTourism final : public GameEffects::Effects::BaseEffect {
    GameCore::ImprovementTypes m_eImprovement;
    GameCore::GreatWorkObjectTypes m_eGreatWorkObject;
    bool m_bAffectsWonders;
    bool m_bAffectsReligiousTourism;
    int m_iScalingFactor;
public:
    // XP2 declaration 0x23a3c10
    static const char * GetTypeName();
    // XP2 declaration 0x23a3c20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a3c30
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a3dc0
    bool Apply(GameEffects::CityReference object, int modifierId);
    // XP2 declaration 0x23a3e00
    bool Remove(GameEffects::CityReference object, int modifierId);
    // XP2 declaration 0x23a3e40
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x23a3e80
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);
};

} // namespace GameEffects::Effects
