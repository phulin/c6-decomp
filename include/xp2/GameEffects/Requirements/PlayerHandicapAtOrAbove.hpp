#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerHandicapAtOrAbove : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x237f450
    static const char * GetTypeName();
    // XP2 declaration 0x237f460
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435220
    virtual ~PlayerHandicapAtOrAbove();
    // XP2 declaration 0x251e450
    PlayerHandicapAtOrAbove();
private:
    GameCore::HandicapTypes m_handicap;  // 0x88
};

} // namespace xp2::GameEffects::Requirements
