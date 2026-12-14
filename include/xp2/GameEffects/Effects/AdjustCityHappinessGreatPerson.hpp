#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityHappinessGreatPerson : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2346cd0
    static const char * GetTypeName();
    // XP2 declaration 0x2346ce0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24312e0
    virtual ~AdjustCityHappinessGreatPerson();
    // XP2 declaration 0x2473d10
    AdjustCityHappinessGreatPerson();
private:
    GameCore::HappinessTypes m_eHappiness;  // 0x8
    GameCore::GreatPersonClassTypes m_eGreatPersonClassType;  // 0xc
    int m_iAmount;  // 0x10
};

} // namespace xp2::GameEffects::Effects
