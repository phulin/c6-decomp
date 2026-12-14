#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustInfluencePointsPerTurn : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x234db00
    static const char * GetTypeName();
    // XP2 declaration 0x234db10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431f00
    virtual ~AdjustInfluencePointsPerTurn();
    // XP2 declaration 0x24910e0
    AdjustInfluencePointsPerTurn();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
