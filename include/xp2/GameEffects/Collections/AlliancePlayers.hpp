#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Collections/SimpleCollection.hpp"

namespace xp2::GameEffects::Collections {

class AlliancePlayers : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x2399eb0
    // XP2 declaration 0x2399f20
    virtual ~AlliancePlayers();
    // XP2 declaration 0x2399f50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25639f0
    AlliancePlayers();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerAddedToGameEventHandle;  // 0x58
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerRemovedFromGameEventHandle;  // 0x68
};

} // namespace xp2::GameEffects::Collections
