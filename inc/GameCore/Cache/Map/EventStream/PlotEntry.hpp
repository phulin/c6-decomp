#pragma once

#include "Libraries.hpp"

#include "GameCore/Cache/Map/EventStream/Command.hpp"
#include "GameCore/Map/Plot/Reflection/CacheVariants1.hpp"
#include "GameCore/Map/Plot/Reflection/CityAttributes1.hpp"
#include "GameCore/Map/Plot/Reflection/Constants1.hpp"
#include "GameCore/Map/Plot/Reflection/Variants1.hpp"

namespace GameCore::Cache::Map::EventStream {

class PlotEntry {
public:
    GameCore::Cache::Map::EventStream::Command m_eCommand;
    GameCore::Map::Plot::Reflection::Constants1 m_kConstants;
    GameCore::Map::Plot::Reflection::Variants1 m_kVariants;
    GameCore::Map::Plot::Reflection::CacheVariants1 m_kCacheVariants;
    GameCore::Map::Plot::Reflection::CityAttributes1 m_kCityAttributes;
};

} // namespace GameCore::Cache::Map::EventStream
