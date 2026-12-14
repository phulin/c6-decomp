#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/GovernorEffect.hpp"

namespace xp2::GameEffects::Effects {

class GovernorAdjustCityCopyLuxuriesForImport : public GameEffects::Effects::GovernorEffect {
public:
    // XP2 declaration 0x23ad9d0
    static const char * GetTypeName();
    // XP2 declaration 0x23ad9e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436c80
    virtual ~GovernorAdjustCityCopyLuxuriesForImport();
    // XP2 declaration 0x259f430
    GovernorAdjustCityCopyLuxuriesForImport();
private:
    int iNumTokens;  // 0x8
};

} // namespace xp2::GameEffects::Effects
