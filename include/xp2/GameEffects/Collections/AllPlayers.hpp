#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Collections/SimpleCollection.hpp"

namespace xp2::GameEffects::Collections {

class AllPlayers : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x233e730
    // XP2 declaration 0x233e7d0
    virtual ~AllPlayers();
    // XP2 declaration 0x233e800
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2459290
    AllPlayers();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerAddedToGameEventHandle;  // 0x58
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerRemovedFromGameEventHandle;  // 0x68
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerRevivedEventHandle;  // 0x78
};

} // namespace xp2::GameEffects::Collections
