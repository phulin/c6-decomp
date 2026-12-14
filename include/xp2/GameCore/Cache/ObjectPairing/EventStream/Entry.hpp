#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::ObjectPairing::EventStream {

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
    xp2::Type<"GameCore::Player::ComponentID"> m_kParent;  // 0x8
    xp2::Type<"GameCore::Player::ComponentID"> m_kChild;  // 0x10
};

} // namespace xp2::GameCore::Cache::ObjectPairing::EventStream
