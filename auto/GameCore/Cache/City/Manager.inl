#pragma once
#include "GameCore/Cache/City/Manager.hpp"
#include "GameCore/Map/PlotIndex.inl"
#include "GameCore/Map/IInstance.inl"
#include "GameCore/Cache/Map/Plot/CityAttributes.hpp"
#include "GameCore/Cache/Map/Functions.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Player/ComponentIDValue.inl"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Cache/Player/Manager.inl"
#include "GameCore/Player/Functions.hpp"
#include "GameCore/Cache/Player/Functions.hpp"
#include "GameCore/Cache/District/Instance.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Cache/Player/Districts.hpp"
#include "GameCore/Map/CityContainer.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Cache/Player/Cities.hpp"
#include "GameCore/Cache/Player/Manager.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "GameCore/City/Commands/Request.hpp"
#include "GameCore/City/Operations/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Interfaces/IEngineUtility1.hpp"
#include "GameCore/Messages/CityCommand.hpp"
#include "GameCore/Messages/CityOperation.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Cache/Context/Functions.hpp"
namespace GameCore::Cache::City {
inline const GameCore::Cache::Map::Plot::CityAttributes & Manager::GetAttributes(const GameCore::PlotCoord & kLocation) {
    return GetAttributes(GameCore::Cache::Context::GetMap().GetPlotIndex(kLocation));
}
}
namespace GameCore::Cache::City {
inline const GameCore::Cache::Map::Plot::CityAttributes & Manager::GetAttributes(int x, int y) {
    return GetAttributes(GameCore::Cache::Context::GetMap().GetPlotIndex(x, y));
}
}
