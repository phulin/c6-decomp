#pragma once
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Player/Manager.inl"
#include "GameCore/Map/River/Manager.inl"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Map/Feature/Manager.hpp"
#include "GameCore/Context/Instance.inl"
#include "GameCore/Game/Instance.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/River/Instance.inl"
#include "GameCore/XP2/Map/Instance.hpp"
#include "GameCore/Map/River/RiverDataModel.hpp"
#include "GameCore/Player/Manager.hpp"
namespace GameCore::Map::River {
inline uint Manager::GetNumRivers() const { return GetRiverModel().GameCore::Map::River::RiverDataModel::GetNumRivers(); }
}
namespace GameCore::Map {
inline int River::Manager::GetNumFloodableRivers() const {
    return GetRiverModel().GameCore::Map::River::RiverDataModel::GetNumFloodableRivers();
}
}
namespace GameCore::Map {
inline int River::Manager::GetNumFloods() const {
    return GetRiverModel().GameCore::Map::River::RiverDataModel::GetNumFloods();
}
}
namespace GameCore::Map {
inline const GameCore::Map::River::Instance * River::Manager::GetRiver(GameCore::NamedRiverTypes eRiver) const {
    return GetRiverModel().GetRiver(eRiver);
}
}
namespace GameCore::Map {
inline GameCore::Map::River::NamedRiverTypesVector River::Manager::GetRiverTypes(int iPlotIndex) const {
    return GetRiverModel().GameCore::Map::River::RiverDataModel::GetRiverTypes(iPlotIndex);
}
}
namespace GameCore::Map {
inline GameCore::Map::River::RiverID River::Manager::GetRiverIDAtEdge(int iPlotIndex, GameCore::DirectionTypes eEdgeDirection) const {
    return GetRiverModel().GameCore::Map::River::RiverDataModel::GetRiverIDAtEdge(iPlotIndex, eEdgeDirection);
}
}
namespace GameCore::Map {
inline GameCore::NamedRiverTypes River::Manager::GetRiverForFloodplain(int iPlotIndex) const {
    return GetRiverModel().GameCore::Map::River::RiverDataModel::GetRiverForFloodplain(iPlotIndex);
}
}
namespace GameCore::Map {
inline const GameCore::Map::River::Instance * River::Manager::GetRiverInstanceForFloodplain(int iPlotIndex) const {
    return GetRiverModel().GetRiverInstanceForFloodplain(iPlotIndex);
}
}
namespace GameCore::Map {
inline int River::Manager::GetRiverEdgesAtPlot(int iPlotIndex) const {
    return GetRiverModel().GameCore::Map::River::RiverDataModel::GetRiverEdgesAtPlot(iPlotIndex);
}
}
namespace GameCore::Map {
inline bool River::Manager::CanBeFlooded(int iPlotIndex) const {
    return GetRiverModel().GameCore::Map::River::RiverDataModel::CanBeFlooded(iPlotIndex);
}
}
namespace GameCore::Map {
inline bool River::Manager::IsPlotFloodable(int plotIndex) const {
    return GetRiverModel().GameCore::Map::River::RiverDataModel::IsPlotFloodable(plotIndex);
}
}
namespace GameCore::Map {
inline GameCore::FixedPoint River::Manager::GetFloodPeriod(int plotIndex, int minSeverity) const {
    return GetRiverModel().GameCore::Map::River::RiverDataModel::GetFloodPeriod(plotIndex, minSeverity);
}
}
namespace GameCore::Map::River {
inline bool Manager::IsPlotInRiverID(RiverID riverID, int iPlotIndex) const {
    for (auto id : GetRiverIDs(iPlotIndex))
        if (id == riverID) return true;
    return false;
}
}
namespace GameCore::Map::River {
inline bool Manager::HasDistrictOnFloodplain(GameCore::DistrictTypes eDistrict,
                                      GameCore::NamedRiverTypes eRiver,
                                      bool bMustBeCompleted,
                                      GameCore::PlayerTypes eFilterByPlayer,
                                      GameCore::PlayerTypes & eOwningPlayer) const {
    return GetRiverModel().GameCore::Map::River::RiverDataModel::HasDistrictOnFloodplain(
        eDistrict, eRiver, bMustBeCompleted, eFilterByPlayer, eOwningPlayer);
}
}
namespace GameCore::Map::River {
inline bool Manager::AvoidsRandomEvent(int iPlotIndex, GameCore::RandomEventTypes eEvent) const {
    return GetRiverModel().RiverDataModel::AvoidsRandomEvent(iPlotIndex, eEvent);
}
}
