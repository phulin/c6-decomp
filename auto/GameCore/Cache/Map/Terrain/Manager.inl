#pragma once
#include "GameCore/Cache/Map/Terrain/Manager.hpp"
#include "GameCore/Map/IInstance.inl"
#include "GameCore/Cache/Map/Terrain/Manager.inl"
#include "GameCore/Cache/City/Manager.hpp"
#include "GameCore/Map/Terrain/Manager.hpp"
namespace GameCore::Cache::Map::Terrain {
inline const Manager& Manager::Get(const GameCore::Map::IInstance* pkParent) {
    return *static_cast<const Manager*>(pkParent->GetComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::Cache::Map::Terrain {
inline const Manager& Manager::Get(const GameCore::Map::IInstance& kParent) {
    return *static_cast<const Manager*>(kParent.GetComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::Cache::Map::Terrain {
inline Manager& Manager::Edit(GameCore::Map::IInstance* pkParent) {
    return *static_cast<Manager*>(pkParent->EditComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::Cache::Map::Terrain {
inline Manager& Manager::Edit(GameCore::Map::IInstance& kParent) {
    return *static_cast<Manager*>(kParent.EditComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::Cache::Map::Terrain {
inline Manager::Manager(ParentType* pkParent)
    : GameCore::Cache::Map::Component::IInstance(pkParent), m_kCoastalLowlandData(pkParent) {}
}
namespace GameCore::Cache::Map::Terrain {
inline void Manager::Uninitialize() {}
}
namespace GameCore::Cache::Map::Terrain {
inline void Manager::Reset() {}
}
#include "GameCore/Cache/Map/Terrain/CoastalLowlandDataHandler.hpp"
namespace GameCore::Cache::Map::Terrain {
inline void Manager::FillCacheFromSource(CoastalLowlandDataHandler* pkBuffer) const {
    if (pkBuffer) pkBuffer->Update(GameCore::Map::Terrain::Manager::Get().GetCoastalLowlands());
}
}
