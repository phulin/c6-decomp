#pragma once
#include "GameCore/Cache/Map/River/Manager.hpp"
#include "GameCore/Map/IInstance.inl"
#include "GameCore/Map/River/Manager.hpp"
namespace GameCore::Cache::Map::River {
inline const Manager& Manager::Get(const GameCore::Map::IInstance* pkParent) {
    return *static_cast<const Manager*>(pkParent->GetComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::Cache::Map::River {
inline const Manager& Manager::Get(const GameCore::Map::IInstance& kParent) {
    return *static_cast<const Manager*>(kParent.GetComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::Cache::Map::River {
inline Manager& Manager::Edit(GameCore::Map::IInstance* pkParent) {
    return *static_cast<Manager*>(pkParent->EditComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::Cache::Map::River {
inline Manager& Manager::Edit(GameCore::Map::IInstance& kParent) {
    return *static_cast<Manager*>(kParent.EditComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::Cache::Map::River {
inline Manager::Manager(ParentType* pkParent) : GameCore::Cache::Map::Component::IInstance(pkParent) {}
}
namespace GameCore::Cache::Map::River {
inline void Manager::Uninitialize() {}
}
namespace GameCore::Cache::Map::River {
inline void Manager::Reset() {}
}
namespace GameCore::Cache::Map::River {
inline void Manager::UpdateCache(bool, bool) {}
}
