#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityStrategicResourceRequirementModifier : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23cf3c0
    static const char * GetTypeName();
    // XP2 declaration 0x23cf3d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437750
    virtual ~AdjustCityStrategicResourceRequirementModifier();
    // XP2 declaration 0x25eda60
    AdjustCityStrategicResourceRequirementModifier();
private:
    int m_iDelta;  // 0x8
};

} // namespace xp2::GameEffects::Effects
