#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Collections/SimpleCollection.hpp"

namespace xp2::GameEffects::Collections {

class TeamPlayers : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x2342b90
    // XP2 declaration 0x2342c30
    virtual ~TeamPlayers();
    // XP2 declaration 0x2342c60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2466d90
    TeamPlayers();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerAddedToGameEventHandle;  // 0x58
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerRemovedFromGameEventHandle;  // 0x68
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerRevivedEventHandle;  // 0x78
};

} // namespace xp2::GameEffects::Collections
