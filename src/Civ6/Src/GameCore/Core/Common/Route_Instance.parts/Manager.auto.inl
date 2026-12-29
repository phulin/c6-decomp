#pragma once
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.parts/Instance.inl"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_SparseAttributeTable.parts/SparseAttributeTable.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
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
