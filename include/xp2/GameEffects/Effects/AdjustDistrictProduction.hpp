#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustDistrictProduction : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x234a880
    static const char * GetTypeName();
    // XP2 declaration 0x234a890
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431960
    virtual ~AdjustDistrictProduction();
    // XP2 declaration 0x2483950
    AdjustDistrictProduction();
private:
    GameCore::DistrictTypes m_District;  // 0x8
    int m_ProductionModifier;  // 0xc
};

} // namespace xp2::GameEffects::Effects
