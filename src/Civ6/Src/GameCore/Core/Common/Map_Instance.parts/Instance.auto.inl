#pragma once
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.parts/InstanceValues.hpp"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/Core/Common/Feature_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Area_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Landmass_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Region_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Resource_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
inline void GameCore::Map::Instance::Setup() {
}
namespace GameCore::Map {
inline const GameCore::Map::Area::Builder & Instance::GetAreaBuilder() const { return m_pkValues->m_kAreaBuilder; }
}
namespace GameCore::Map {
inline const GameCore::Map::Region::Builder & Instance::GetRegionBuilder() const { return m_pkValues->m_kRegionBuilder; }
}
namespace GameCore::Map {
inline const GameCore::Map::Plot::Instance * Instance::GetPlotUnchecked(int iIndex) const {
    return &m_aPlots.get()[iIndex];
}
}
namespace GameCore::Map {
inline int Instance::GetLandPlotCount() const {
    return m_iLandPlots.get();
}
}
namespace GameCore::Map {
inline int Instance::GetOwnedPlotCount() const {
    return m_iOwnedPlots.get();
}
}
namespace GameCore::Map {
inline GameCore::Game::Instance * Instance::GetGame() const {
    return static_cast<GameCore::Game::Instance*>(m_pkParent);
}
}
namespace GameCore::Map {
inline const GameCore::Map::Landmass::Builder & Instance::GetLandmassBuilder() const {
    return m_pkValues->m_kLandmassBuilder;
}
}
namespace GameCore::Map {
inline const GameCore::Game::Instance & Instance::GetParent() const {
    return *static_cast<GameCore::Game::Instance*>(m_pkParent);
}
}
namespace GameCore::Map {
inline GameCore::Game::Instance & Instance::EditParent() {
    return *static_cast<GameCore::Game::Instance*>(m_pkParent);
}
}
namespace GameCore::Map {
inline GameCore::Map::Plot::Instance * Instance::EditPlot(int iIndex) {
    if (static_cast<uint>(iIndex) >= m_aPlots.get().size()) return nullptr;
    return &m_aPlots.edit()[iIndex];
}
}
namespace GameCore::Map {
inline const GameCore::Map::Plot::Instance * Instance::GetPlot(int iIndex) const {
    if (static_cast<uint>(iIndex) >= m_aPlots.get().size()) return nullptr;
    return &m_aPlots.get()[iIndex];
}
}
namespace GameCore::Map {
inline GameCore::Map::Plot::Instance * Instance::EditPlotUnchecked(int iIndex) {
    return &m_aPlots.edit()[iIndex];
}
}
namespace GameCore::Map {
inline void Instance::ChangeOwnedPlots(int iChange) {
    m_iOwnedPlots += iChange;
}
}
