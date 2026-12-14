#pragma once

#include "XP2/Types.hpp"
#include "GameAttribute.hpp"
#include "GameCore/PlayerReligion/Reflection/Variants1.hpp"

namespace GameCore::Cache::PlayerReligion::EventStream {

class Entry {
public:
    Entry();
    ~Entry();

    GameCore::PlayerTypes m_ePlayer;  // 0x0
    GameCore::PlayerReligion::Reflection::Variants1 m_kVariants;  // 0x8
    GameAttribute m_FaithYield;  // 0x38
};

} // namespace GameCore::Cache::PlayerReligion::EventStream
