#pragma once

#include "Libraries.hpp"

#include "GameCore/PlayerTypes.hpp"
#include "GameCore/UnitTrade/Reflection/Variants1.hpp"

namespace GameCore::Cache::UnitTrade::EventStream {

class Entry {
public:
    GameCore::PlayerTypes m_ePlayer;
    int m_id;
    GameCore::UnitTrade::Reflection::Variants1 m_kVariants;
};

} // namespace GameCore::Cache::UnitTrade::EventStream
