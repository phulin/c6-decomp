#pragma once
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Cache/Context/Instance.hpp"
#include "GameCore/Cache/Game/Instance.hpp"
#include "GameCore/Cache/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Cache/Map/Player/Visibility/Manager.inl"
#include "GameCore/Map/IInstance.inl"
#include "GameCore/Cache/Map/Component/IInstance.hpp"
#include "GameCore/PlotCoord.hpp"
namespace GameCore::Cache::Map {
inline const GameCore::Cache::Map::Player::Visibility::Instance & Instance::GetPlayerVisibility(GameCore::PlayerTypes ePlayer) const {
    return m_kPlayerVisibility.GetVisibility(ePlayer);
}
}
namespace GameCore::Cache::Map {
inline GameCore::Cache::Map::Player::Visibility::Instance & Instance::EditPlayerVisibility(GameCore::PlayerTypes ePlayer) {
    return m_kPlayerVisibility.EditVisibility(ePlayer);
}
}
namespace GameCore::Cache::Map {
inline const GameCore::Cache::Map::Player::Visibility::Manager & Instance::GetPlayerVisibility() const {
    return m_kPlayerVisibility;
}
}
namespace GameCore::Cache::Map {
inline GameCore::Cache::Map::Player::Visibility::Manager & Instance::EditPlayerVisibility() {
    return m_kPlayerVisibility;
}
}
namespace GameCore::Cache::Map {
inline const GameCore::Cache::Map::Plot::Instance * Instance::GetPlotFromDeltaWithRangeCheck(GameCore::PlotCoord kLoc, int iDX, int iDY, int iRange) const {
    return static_cast<const Plot::Instance*>(GameCore::Map::IInstance::GetPlotFromDeltaWithRangeCheck(kLoc, iDX, iDY, iRange));
}
}
#include "GameCore/Map/UnitContainer.hpp"
#include "FAutoVariableAccess.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Reflection/Resources1.hpp"
#include "GameCore/Map/Reflection/Counts1.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Cache/Context/Functions.hpp"
#include "GameCore/Cache/Map/Functions.hpp"
#include "GameCore/Cache/City/EventStream/Entry.hpp"
#include "GameCore/Cache/District/EventStream/Entry.hpp"
#include "GameCore/Cache/Map/EventStream/PlotEntry.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Area/Container.hpp"
#include "GameCore/Map/Landmass/Container.hpp"
#include "GameCore/Map/Reflection/Constants1.hpp"
#include "GameCore/Map/Region/Container.hpp"
namespace GameCore::Cache::Map {
inline const GameCore::Cache::Map::CityPlots & Instance::GetCityPlots() const {
    return m_kCityPlots;
}
}
namespace GameCore::Cache::Map {
inline const GameCore::Cache::Map::UnitContainer & Instance::GetUnits() const {
    return m_kUnits;
}
}
namespace GameCore::Cache::Map {
inline GameCore::Cache::Map::UnitContainer & Instance::EditUnits() {
    return m_kUnits;
}
}
namespace GameCore::Cache::Map {
inline const GameCore::Cache::Map::CityContainer & Instance::GetCities() const {
    return m_kCities;
}
}
namespace GameCore::Cache::Map {
inline GameCore::Cache::Map::CityContainer & Instance::EditCities() {
    return m_kCities;
}
}
namespace GameCore::Cache::Map {
inline int Instance::GetLandPlotCount() const {
    return m_kCounts.m_iLandPlots;
}
}
namespace GameCore::Cache::Map {
inline int Instance::GetOwnedPlotCount() const {
    return m_kCounts.m_iOwnedPlots;
}
}
namespace GameCore::Cache::Map {
inline int Instance::GetNaturalWonderCount() const {
    return m_kCounts.m_iNaturalWonderCount;
}
}
namespace GameCore::Cache::Map {
inline const GameCore::Cache::Game::Instance & Instance::GetParent() const {
    return *static_cast<GameCore::Cache::Game::Instance*>(m_pkParent);
}
}
namespace GameCore::Cache::Map {
inline GameCore::Cache::Game::Instance & Instance::EditParent() {
    return *static_cast<GameCore::Cache::Game::Instance*>(m_pkParent);
}
}
namespace GameCore::Cache::Map {
inline const GameCore::Cache::Map::Plot::Instance * Instance::GetPlotByIndex(int iIndex) const {
    return m_aPlots && iIndex >= 0 && iIndex < GetPlotCount() ? &m_aPlots[iIndex] : nullptr;
}
}
namespace GameCore::Cache::Map {
inline const GameCore::Cache::Map::Plot::Instance * Instance::GetPlotFromDelta(GameCore::PlotCoord kLoc, int iDX, int iDY) const {
    return static_cast<const Plot::Instance*>(GameCore::Map::IInstance::GetPlotFromDelta(kLoc, iDX, iDY));
}
}
namespace GameCore::Cache::Map {
inline const GameCore::Cache::Map::Plot::Instance * Instance::GetAdjacentPlot(int iX, int iY, GameCore::DirectionTypes eDirection) const {
    return static_cast<const Plot::Instance*>(GameCore::Map::IInstance::GetAdjacentPlot(iX, iY, eDirection));
}
}
namespace GameCore::Cache::Map {
inline const GameCore::Cache::Map::Plot::Instance * Instance::GetAdjacentPlot(const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eDirection) const {
    return static_cast<const Plot::Instance*>(GameCore::Map::IInstance::GetAdjacentPlot(kLocation, eDirection));
}
}
namespace GameCore::Cache::Map {
inline void Instance::InitPlots() {
    if (!m_aPlots) {
        const int count = GetPlotCount();
        if (!count) return;
        constexpr const char* source =
            "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.cpp";
        m_aPlots = new (Platform::GetMemBlockType(), source, 280, 51, 0)
            Plot::Instance[count];
    }
}
}
namespace GameCore::Cache::Map {
inline const GameCore::Cache::Map::Plot::Instance * Instance::GetPlot(int iIndex) const {
    return m_aPlots && iIndex >= 0 && iIndex < GetPlotCount() ? &m_aPlots[iIndex] : nullptr;
}
}
namespace GameCore::Cache::Map {
inline const GameCore::Cache::Map::Plot::Instance * Instance::GetPlotUnchecked(int iIndex) const {
    return m_aPlots ? m_aPlots + iIndex : nullptr;
}
}
namespace GameCore::Cache::Map {
inline GameCore::Cache::Map::Plot::Instance * Instance::EditPlot(int iIndex) {
    return m_aPlots && iIndex >= 0 && iIndex < GetPlotCount() ? &m_aPlots[iIndex] : nullptr;
}
}
namespace GameCore::Cache::Map {
inline GameCore::Cache::Map::Plot::Instance * Instance::EditPlotUnchecked(int iIndex) {
    return m_aPlots ? m_aPlots + iIndex : nullptr;
}
}
