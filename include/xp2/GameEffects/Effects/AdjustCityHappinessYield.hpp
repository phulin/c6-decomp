#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityHappinessYield : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2346e40
    static const char * GetTypeName();
    // XP2 declaration 0x2346e50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431300
    virtual ~AdjustCityHappinessYield();
    // XP2 declaration 0x24742a0
    AdjustCityHappinessYield();
private:
    GameCore::HappinessTypes m_eHappiness;  // 0x8
    GameCore::YieldTypes m_eYieldType;  // 0xc
    int m_iAmount;  // 0x10
};

} // namespace xp2::GameEffects::Effects
