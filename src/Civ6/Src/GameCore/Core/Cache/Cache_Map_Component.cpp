#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Component.h"
#include "au/GameCore/Cache/Map/Component/IInstance.cpp.h"

namespace GameCore::Cache::Map::Component {

// Linux XP2 RVA 0x27bbce0
IInstance::IInstance(GameCore::Map::IInstance* pkParent) : GameCore::Map::Component::IInstance(pkParent) {}

} // namespace GameCore::Cache::Map::Component
