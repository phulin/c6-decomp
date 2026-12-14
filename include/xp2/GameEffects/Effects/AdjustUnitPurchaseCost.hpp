#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitPurchaseCost : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x235aae0
    static const char * GetTypeName();
    // XP2 declaration 0x235aaf0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24335b0
    // XP2 declaration 0x24335e0
    virtual ~AdjustUnitPurchaseCost();
    // XP2 declaration 0x24c6a70
    AdjustUnitPurchaseCost();
private:
    xp2::Type<"Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1, 0> >"> m_Units;  // 0x8
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> m_Amounts;  // 0x20
};

} // namespace xp2::GameEffects::Effects
