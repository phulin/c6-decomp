#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/GovernorEffect.hpp"

namespace xp2::GameEffects::Effects {

class GovernorAdjustCityCopyStrategicsForImport : public GameEffects::Effects::GovernorEffect {
public:
    // XP2 declaration 0x23dca40
    static const char * GetTypeName();
    // XP2 declaration 0x23dca50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438b40
    virtual ~GovernorAdjustCityCopyStrategicsForImport();
    // XP2 declaration 0x261e500
    GovernorAdjustCityCopyStrategicsForImport();
private:
    int iNumTokens;  // 0x8
};

} // namespace xp2::GameEffects::Effects
