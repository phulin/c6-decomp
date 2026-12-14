#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityYieldChange : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2348db0
    static const char * GetTypeName();
    // XP2 declaration 0x2348dc0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431640
    // XP2 declaration 0x2431670
    virtual ~AdjustCityYieldChange();
    // XP2 declaration 0x247d130
    AdjustCityYieldChange();
private:
    xp2::Type<"Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1, 0> >"> m_Yields;  // 0x8
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> m_Amounts;  // 0x20
};

} // namespace xp2::GameEffects::Effects
