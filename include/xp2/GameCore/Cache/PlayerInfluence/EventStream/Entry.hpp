#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::PlayerInfluence::EventStream {

class Entry {
public:
    // XP2 declaration 0x27e09c0
    Entry();
    // XP2 declaration 0x27e0f40
    Entry(GameCore::Cache::PlayerInfluence::EventStream::Entry &&);
    // XP2 declaration 0x27e1570
    Entry(const GameCore::Cache::PlayerInfluence::EventStream::Entry &);
private:
    GameCore::PlayerTypes m_ePlayer;  // 0x0
    xp2::Type<"GameCore::PlayerInfluence::Reflection::Variants1"> m_kVariants;  // 0x4
};

} // namespace xp2::GameCore::Cache::PlayerInfluence::EventStream
