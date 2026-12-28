#pragma once
#include "GameCore/WorldBuilder/Map/Serializer.hpp"
#include "GameCore/WorldBuilder/IDatabasePtr.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/WorldBuilder/Manager.hpp"
#include "GameCore/WorldBuilder/Map/Functions.hpp"
#include "GameCore/WorldBuilder/Player/Serializer.hpp"
#include "Database/IDatabaseConnection1.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/CityContainer.hpp"
#include "GameCore/Map/CityPlots.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributesWorking.inl"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/PlotCoord.hpp"
namespace GameCore::WorldBuilder::Map {
inline bool Serializer::ReadConfiguration(
    GameCore::WorldBuilder::IDatabasePtr pkDatabase,
    GameCore::Configuration::Game::Instance& kConfig) {
    return ReadMapConfiguration(pkDatabase, kConfig);
}
}
