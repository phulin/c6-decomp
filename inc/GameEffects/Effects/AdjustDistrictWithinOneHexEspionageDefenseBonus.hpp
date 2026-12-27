#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/DistrictReference.hpp"
#include "GameEffects/Effects/DistrictEffect.hpp"

namespace GameEffects::Effects {

class AdjustDistrictWithinOneHexEspionageDefenseBonus final : public GameEffects::Effects::DistrictEffect {
    int m_iAmount;
public:
    // XP2 declaration 0x234add0
    static const char * GetTypeName();
    // XP2 declaration 0x234ade0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234adf0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x234ae70
    virtual bool Apply(GameEffects::DistrictReference object);
    // XP2 declaration 0x234ae90
    virtual bool Remove(GameEffects::DistrictReference object);
};

} // namespace GameEffects::Effects
