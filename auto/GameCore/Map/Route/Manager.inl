#pragma once
#include "GameCore/Map/Route/Manager.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Route/Portal/Instance.inl"
#include "Data/TypedVariantManager.hpp"
#include "GameCore/Map/Area/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Portal/AreaInstance.hpp"
#include "GameCore/Map/SparseAttributeTable.inl"
#include "GameCore/PlotCoord.hpp"
#include "Platform/Memory.hpp"
#include "Serialization/IStream.inl"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.inl"
#include "Serialization/OStream.hpp"
#include "GameCore/Map/Functions.hpp"
inline uint GameCore::Map::Route::Manager::GetPortalCount() const {
    return m_kMapAreaPortals.GetInstanceCount();
}
inline void GameCore::Map::Route::Manager::Uninitialize() {
}
inline void GameCore::Map::Route::Manager::Reset() {
}
namespace GameCore::Map {
inline GameCore::Map::Route::Manager & Route::Manager::Edit(GameCore::Map::IInstance * pkParent) {
    return *static_cast<Route::Manager*>(pkParent->EditComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::Map {
inline GameCore::Map::Route::Manager & Route::Manager::Edit(GameCore::Map::IInstance & kParent) {
    return *static_cast<Route::Manager*>(kParent.EditComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::Map {
inline Route::Manager::Manager(GameCore::Map::IInstance * pkParent)
    : GameCore::Map::Component::IInstance(pkParent) {}
}
namespace GameCore::Map {
inline Data::TypedVariantManager * Route::Manager::GetPropertyValueManager() {
    return Map::GetInstance().GetPropertyValueManager();
}
}
namespace GameCore::Map {
inline const GameCore::Map::Route::Manager & Route::Manager::Get(const GameCore::Map::IInstance * pkParent) {
    return *static_cast<const Route::Manager*>(pkParent->GetComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::Map {
inline const GameCore::Map::Route::Portal::Instance * Route::Manager::GetPortalAtPlot(int iPlotIndex) const {
    return m_kMapAreaPortals.GetAt(iPlotIndex);
}
}
