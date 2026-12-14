#pragma once

#include "xp2/types.hpp"
#include "GameCore/PlayerInfluence/Reflection/Variants1.hpp"

namespace GameCore::Cache::PlayerInfluence::EventStream {

class Entry {
public:
    Entry();
    Entry(Entry&&);
    Entry(const Entry&);

    GameCore::PlayerTypes m_ePlayer;  // 0x0
    GameCore::PlayerInfluence::Reflection::Variants1 m_kVariants;  // 0x4
};

} // namespace GameCore::Cache::PlayerInfluence::EventStream
