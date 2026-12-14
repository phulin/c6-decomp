#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Collections/SimpleCollection.hpp"

namespace xp2::GameEffects::Collections {

class MajorOpposingPlayers : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x233fc50
    // XP2 declaration 0x233fcf0
    virtual ~MajorOpposingPlayers();
    // XP2 declaration 0x233fd20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x245d5d0
    MajorOpposingPlayers();
private:
    GameCore::TeamTypes m_eTeam;  // 0x58
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerAddedToGameEventHandle;  // 0x60
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerRemovedFromGameEventHandle;  // 0x70
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerRevivedEventHandle;  // 0x80
};

} // namespace xp2::GameEffects::Collections
