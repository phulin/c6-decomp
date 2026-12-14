#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerIsCloseToVictory : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2385f10
    // XP2 declaration 0x2385f70
    virtual ~PlayerIsCloseToVictory();
    // XP2 declaration 0x2386050
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnOwnerTurnStart;  // 0x88
};

} // namespace xp2::GameEffects::Requirements
