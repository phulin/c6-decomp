#pragma once
#include "GameCore/Map/Instance.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Map/InstanceValues.hpp"
#include "GameCore/Map/Landmass/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Instance.inl"
#include "GameCore/Map/Continent/Instance.hpp"
#include "GameCore/Map/Feature/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.inl"
#include "GameCore/Pathfinder/Instance.hpp"
#include "GameCore/Map/Area/Builder.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Landmass/Builder.hpp"
#include "GameCore/Map/Region/Builder.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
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
