#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustAdditionalPillaging : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23cccc0
    static const char * GetTypeName();
    // XP2 declaration 0x23cccd0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437300
    virtual ~AdjustAdditionalPillaging();
    // XP2 declaration 0x25e2900
    AdjustAdditionalPillaging();
private:
    int m_Amount;  // 0x8
    GameCore::DistrictTypes m_DistrictType;  // 0xc
    GameCore::ImprovementTypes m_ImprovementType;  // 0x10
    GameCore::PlunderTypes m_PlunderType;  // 0x14
};

} // namespace xp2::GameEffects::Effects
