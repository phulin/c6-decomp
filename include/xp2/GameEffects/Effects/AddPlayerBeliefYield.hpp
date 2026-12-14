#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AddPlayerBeliefYield : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2343e50
    static const char * GetTypeName();
    // XP2 declaration 0x2343e60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2430eb0
    virtual ~AddPlayerBeliefYield();
    // XP2 declaration 0x246a000
    AddPlayerBeliefYield();
private:
    GameCore::BeliefYieldTypes m_BeliefYieldType;  // 0x8
    GameCore::YieldTypes m_YieldType;  // 0xc
    int m_iAmount;  // 0x10
    int m_iPerXItems;  // 0x14
    GameCore::DistrictTypes m_DistrictType;  // 0x18
};

} // namespace xp2::GameEffects::Effects
