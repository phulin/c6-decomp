#pragma once

#include "Libraries.hpp"

#include "GameCore/Cache/AI/InfluenceMap.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "Types/Vector.hpp"

namespace GameCore::Cache::PlayerInfluenceMap::EventStream {

class Entry {
public:
    GameCore::PlayerTypes m_ePlayer;
    GameCore::Cache::AI::InfluenceMap::ShortArray m_kInfluenceMap;
};

} // namespace GameCore::Cache::PlayerInfluenceMap::EventStream
