#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class GameTurnAtLeast : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x237a3d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x237a3e0
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;
    // XP2 declaration 0x237a680
    // XP2 declaration 0x237a6e0
    virtual ~GameTurnAtLeast();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnGameTurnIncrementedEventHandle;  // 0x88
    int m_MinGameTurn;  // 0x98
    bool m_AdjustForGameSpeed;  // 0x9c
};

} // namespace xp2::GameEffects::Requirements
