#pragma once

#include "Libraries.hpp"

#include "GameCore/PlayerStats/Reflection/Variants1.hpp"
#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Cache::PlayerStats::EventStream {

class Entry {
public:
    GameCore::PlayerTypes m_ePlayer;
    GameCore::PlayerStats::Reflection::Variants1 m_kVariants;
};

} // namespace GameCore::Cache::PlayerStats::EventStream
