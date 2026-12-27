#pragma once

#include "Libraries.hpp"

#include "GameAttribute.hpp"
#include "GameCore/PlayerTreasury/Reflection/Variants1.hpp"
#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Cache::PlayerTreasury::EventStream {

class Entry {
public:
    GameCore::PlayerTypes m_ePlayer;
    GameCore::PlayerTreasury::Reflection::Variants1 m_kVariants;
    GameAttribute m_GoldYield;
    GameAttribute m_TotalMaintenance;
};

} // namespace GameCore::Cache::PlayerTreasury::EventStream
