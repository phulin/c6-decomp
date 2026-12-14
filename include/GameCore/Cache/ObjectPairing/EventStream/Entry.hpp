#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"

namespace GameCore::Cache::ObjectPairing::EventStream {

class Entry {
public:
    // XP2 declaration 0x27c5050
    Entry();
    // XP2 declaration 0x27c55e0
    Entry(GameCore::Cache::ObjectPairing::EventStream::Entry &&);
    // XP2 declaration 0x27c5be0
    Entry(const GameCore::Cache::ObjectPairing::EventStream::Entry &);
private:
    unsigned int eType;  // 0x0
    GameCore::Player::ComponentID m_kParent;  // 0x8
    GameCore::Player::ComponentID m_kChild;  // 0x10
};

} // namespace GameCore::Cache::ObjectPairing::EventStream
