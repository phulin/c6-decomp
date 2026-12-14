#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Collections/SimpleCollection.hpp"

namespace xp2::GameEffects::Collections {

class EmergencyPlayers : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x239cbc0
    // XP2 declaration 0x239cc30
    virtual ~EmergencyPlayers();
    // XP2 declaration 0x239cc60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2569570
    EmergencyPlayers();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerAddedToGameEventHandle;  // 0x58
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerRemovedFromGameEventHandle;  // 0x68
};

} // namespace xp2::GameEffects::Collections
