#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerHasHighestRankInAnyVictory : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23bdd40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23bde00
    // XP2 declaration 0x23bde60
    virtual ~PlayerHasHighestRankInAnyVictory();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnGameTurnIncrementedEventHandle;  // 0x88
};

} // namespace xp2::GameEffects::Requirements
