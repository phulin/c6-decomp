#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/GovernorEffect.hpp"

namespace xp2::GameEffects::Effects {

class GovernorAdjustCityTokensGrantedModifier : public GameEffects::Effects::GovernorEffect {
public:
    // XP2 declaration 0x23adc80
    static const char * GetTypeName();
    // XP2 declaration 0x23adc90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436cc0
    virtual ~GovernorAdjustCityTokensGrantedModifier();
    // XP2 declaration 0x259fef0
    GovernorAdjustCityTokensGrantedModifier();
private:
    int iPercentageModifier;  // 0x8
};

} // namespace xp2::GameEffects::Effects
