#pragma once
#include "GameCore/Map/Improvement/Yields.hpp"
#include "FAutoVariableAccess.inl"
#include "FixedPointT.inl"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/AiMapChange.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/DynamicAdjacencyBonus.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Definition/Adjacency_YieldChange.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/DefinitionCollection.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/District.inl"
#include "GameCore/Definition/District_Adjacency.hpp"
#include "GameCore/Definition/ExcludedAdjacency.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_Adjacency.inl"
#include "GameCore/Definition/Improvement_BonusYieldChange.hpp"
#include "GameCore/Definition/Improvement_YieldChange.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Definitions/GetDistrictDefinitions.hpp"
#include "GameCore/Definitions/GetImprovementDefinitions.hpp"
#include "GameCore/Definitions/GetResourceDefinitions.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/CityAttributesAccess.inl"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Plot/Instance.inl"
#include "GameCore/Map/Plot/RiverAccess.inl"
#include "GameCore/Map/Plot/TerrainAccess.inl"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/PlotYieldData.hpp"
#include "GameEffects/PlotYields.hpp"
#include "Types/Vector.inl"
namespace GameCore::Map::Improvement {
inline GameCore::FixedPoint Yields::GetPlayerBonusYieldFromModifiers(GameCore::ImprovementTypes improvement, const GameCore::Map::Plot::Instance * plot, GameCore::YieldTypes yield) const {
    GameCore::FixedPoint total(0);
    auto * game = Context::Globals::GetGame();
    if (game) {
        auto * effects = game->GetGameEffects();
        if (effects) {
            auto & plotYields = effects->GetPlotYields();
            const auto cityID = plot->GetCityAttributes().GetOwningCity();
            const auto * city = GameCore::City::CManager::GetCity(cityID);
            const unsigned int handle = plotYields.AddPlotYields(plot, city, improvement);
            const auto * data = plotYields.GetPlotYields(handle);
            total += GameCore::FixedPoint(data->GetPlotYield(yield));
            plotYields.RemovePlotYields(handle);
        }
    }
    return total;
}
}
namespace GameCore::Map::Improvement {
inline int Yields::GetYieldFrom(GameCore::ImprovementTypes improvement, GameCore::YieldTypes yield, int x, int y) const {
    const auto * map = Context::Globals::GetMap();
    const auto * plot = map->GetPlot(x, y);
    if (plot) {
        return GetYieldFrom(improvement, yield, plot, nullptr);
    }
    return 0;
}
}
namespace GameCore::Map::Improvement {
inline int Yields::GetYieldFrom(GameCore::ImprovementTypes improvement, GameCore::YieldTypes yield, const GameCore::PlotCoord & loc) const {
    const auto * map = Context::Globals::GetMap();
    const auto * plot = map->GetPlot(loc);
    return plot > 0 ? GetYieldFrom(improvement, yield, plot, nullptr) : 0;
}
}
