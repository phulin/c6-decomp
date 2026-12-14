#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/GovernorEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCanFaithPurchaseDistricts : public GameEffects::Effects::GovernorEffect {
public:
    // XP2 declaration 0x23ce440
    static const char * GetTypeName();
    // XP2 declaration 0x23ce450
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437550
    virtual ~AdjustCanFaithPurchaseDistricts();
    // XP2 declaration 0x25e84a0
    AdjustCanFaithPurchaseDistricts();
private:
    bool m_bFaithPurchaseDistricts;  // 0x8
};

} // namespace xp2::GameEffects::Effects
