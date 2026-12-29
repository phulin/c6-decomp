#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map { class IInstance; }

#include "Civ6/Src/GameCore/Core/Common/Map_Component.h"

namespace GameCore::Cache::Map::Component {

class IInstance : public GameCore::Map::Component::IInstance {
public:
    // XP2 declaration 0x27bbce0
    IInstance(GameCore::Map::IInstance * pkParent);
    virtual void InitializeCache(bool) = 0;
    virtual void UpdateCache(bool, bool) = 0;
};

} // namespace GameCore::Cache::Map::Component
