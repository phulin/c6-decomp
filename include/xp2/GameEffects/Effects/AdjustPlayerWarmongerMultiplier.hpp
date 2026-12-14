#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerWarmongerMultiplier : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23a83c0
    static const char * GetTypeName();
    // XP2 declaration 0x23a83d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24363b0
    virtual ~AdjustPlayerWarmongerMultiplier();
private:
    GameCore::FixedPoint m_amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
