#pragma once

#include "Libraries.hpp"

#include "GameCore/PlayerTrade/Reflection/Variants1.hpp"
#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Cache::PlayerTrade::EventStream {

class Entry {
public:
    GameCore::PlayerTypes m_ePlayer;
    GameCore::PlayerTrade::Reflection::Variants1 m_kVariants;
};

} // namespace GameCore::Cache::PlayerTrade::EventStream
