#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class PlayerDistrictCreateYield : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2370b40
    static const char * GetTypeName();
    // XP2 declaration 0x2370b50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434ce0
    virtual ~PlayerDistrictCreateYield();
    // XP2 declaration 0x24f9160
    PlayerDistrictCreateYield();
private:
    GameCore::YieldTypes m_Yield;  // 0x8
    GameCore::DistrictTypes m_DistrictType;  // 0xc
    int m_Amount;  // 0x10
    bool m_YieldBasedOnAppeal;  // 0x14
    bool m_MustReplaceImprovement;  // 0x15
    GameCore::ImprovementTypes m_ImprovementType;  // 0x18
};

} // namespace xp2::GameEffects::Effects
