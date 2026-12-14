#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityAttacksPerTurn : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23a2a80
    static const char * GetTypeName();
    // XP2 declaration 0x23a2a90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435a30
    virtual ~AdjustCityAttacksPerTurn();
    // XP2 declaration 0x2578770
    AdjustCityAttacksPerTurn();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
