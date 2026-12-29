#pragma once
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Map_Terrain_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Map_Terrain_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Manager.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.h"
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
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Map_Terrain_Manager.h"
namespace GameCore::Cache::Map::Terrain {
inline void Manager::FillCacheFromSource(CoastalLowlandDataHandler* pkBuffer) const {
    if (pkBuffer) pkBuffer->Update(GameCore::Map::Terrain::Manager::Get().GetCoastalLowlands());
}
}
