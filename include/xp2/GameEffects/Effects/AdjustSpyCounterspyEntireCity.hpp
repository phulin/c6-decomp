#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustSpyCounterspyEntireCity : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x23d6d20
    static const char * GetTypeName();
    // XP2 declaration 0x23d6d30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438340
    virtual ~AdjustSpyCounterspyEntireCity();
    // XP2 declaration 0x260d280
    AdjustSpyCounterspyEntireCity();
private:
    bool m_bEntireCity;  // 0x8
};

} // namespace xp2::GameEffects::Effects
