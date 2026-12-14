#pragma once

#include "XP2/Types.hpp"
#include "GameCore/PlayerTrade/Reflection/Variants1.hpp"

namespace GameCore::Cache::PlayerTrade::EventStream {

class Entry {
public:
    Entry();
    ~Entry();
    Entry(Entry&&);
    Entry(const Entry&);

    GameCore::PlayerTypes m_ePlayer;  // 0x0
    GameCore::PlayerTrade::Reflection::Variants1 m_kVariants;  // 0x8
};

} // namespace GameCore::Cache::PlayerTrade::EventStream
