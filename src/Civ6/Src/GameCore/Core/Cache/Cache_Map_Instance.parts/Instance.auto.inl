#pragma once
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Component.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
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
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Map_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Map_Reflection.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "Reconstruction/inc/GameCore/Cache/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_District_EventStream.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_EventStream.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Area_Container.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Landmass_Container.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Map_Reflection.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Region_Container.h"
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
            C6_SRC_CORE_CACHE("Cache_Map_Instance.cpp");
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
