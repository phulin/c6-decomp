#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AddReligiousBeliefYield : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2344160
    static const char * GetTypeName();
    // XP2 declaration 0x2344170
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2430ef0
    virtual ~AddReligiousBeliefYield();
    // XP2 declaration 0x246aab0
    AddReligiousBeliefYield();
private:
    GameCore::BeliefYieldTypes m_BeliefYieldType;  // 0x8
    GameCore::YieldTypes m_YieldType;  // 0xc
    int m_iAmount;  // 0x10
    int m_iPerXItems;  // 0x14
    GameCore::DistrictTypes m_DistrictType;  // 0x18
};

} // namespace xp2::GameEffects::Effects
