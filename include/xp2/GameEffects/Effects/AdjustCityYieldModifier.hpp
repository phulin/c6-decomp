#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityYieldModifier : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23491d0
    static const char * GetTypeName();
    // XP2 declaration 0x23491e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24316b0
    // XP2 declaration 0x24316e0
    virtual ~AdjustCityYieldModifier();
    // XP2 declaration 0x247dc90
    AdjustCityYieldModifier();
private:
    xp2::Type<"Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1, 0> >"> m_Yields;  // 0x8
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> m_Amounts;  // 0x20
};

} // namespace xp2::GameEffects::Effects
