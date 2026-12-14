#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityIgnoreStrategicResourceRequirements : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23a3490
    static const char * GetTypeName();
    // XP2 declaration 0x23a34a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a34b0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a3510
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x23a3530
    virtual bool Remove(GameEffects::CityReference object);
    // XP2 declaration 0x2435b70
    virtual ~AdjustCityIgnoreStrategicResourceRequirements();
    // XP2 declaration 0x257bd70
    AdjustCityIgnoreStrategicResourceRequirements();
private:
    bool m_Ignore;  // 0x8
};

} // namespace xp2::GameEffects::Effects
