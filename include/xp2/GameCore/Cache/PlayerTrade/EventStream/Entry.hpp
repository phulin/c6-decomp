#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::PlayerTrade::EventStream {

class Entry {
public:
    // XP2 declaration 0x27ef460
    Entry();
    // XP2 declaration 0x27ef4e0
    ~Entry();
    // XP2 declaration 0x27ef9f0
    Entry(GameCore::Cache::PlayerTrade::EventStream::Entry &&);
    // XP2 declaration 0x27efff0
    Entry(const GameCore::Cache::PlayerTrade::EventStream::Entry &);
private:
    GameCore::PlayerTypes m_ePlayer;  // 0x0
    xp2::Type<"GameCore::PlayerTrade::Reflection::Variants1"> m_kVariants;  // 0x8
};

} // namespace xp2::GameCore::Cache::PlayerTrade::EventStream
