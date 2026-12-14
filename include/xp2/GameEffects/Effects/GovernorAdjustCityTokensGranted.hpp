#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/GovernorEffect.hpp"

namespace xp2::GameEffects::Effects {

class GovernorAdjustCityTokensGranted : public GameEffects::Effects::GovernorEffect {
public:
    // XP2 declaration 0x23adae0
    static const char * GetTypeName();
    // XP2 declaration 0x23adaf0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436ca0
    virtual ~GovernorAdjustCityTokensGranted();
    // XP2 declaration 0x259f990
    GovernorAdjustCityTokensGranted();
private:
    int iNumTokens;  // 0x8
};

} // namespace xp2::GameEffects::Effects
