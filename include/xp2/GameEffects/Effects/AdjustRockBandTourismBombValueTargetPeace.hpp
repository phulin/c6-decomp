#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustRockBandTourismBombValueTargetPeace : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x23d6a60
    static const char * GetTypeName();
    // XP2 declaration 0x23d6a70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24382e0
    virtual ~AdjustRockBandTourismBombValueTargetPeace();
    // XP2 declaration 0x260c260
    AdjustRockBandTourismBombValueTargetPeace();
private:
    int m_iAmount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
