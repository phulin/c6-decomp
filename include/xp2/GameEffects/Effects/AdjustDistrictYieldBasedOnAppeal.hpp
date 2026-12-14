#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustDistrictYieldBasedOnAppeal : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23a4c20
    static const char * GetTypeName();
    // XP2 declaration 0x23a4c30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435e00
    // XP2 declaration 0x2435e30
    virtual ~AdjustDistrictYieldBasedOnAppeal();
    // XP2 declaration 0x2582490
    AdjustDistrictYieldBasedOnAppeal();
private:
    GameCore::DistrictTypes m_District;  // 0x8
    GameCore::YieldTypes m_Yield;  // 0xc
    int m_iRequiredAppeal;  // 0x10
    int m_iTilesRequired;  // 0x14
    int m_iYieldChange;  // 0x18
    GameCore::LocalizationString m_Description;  // 0x20
};

} // namespace xp2::GameEffects::Effects
