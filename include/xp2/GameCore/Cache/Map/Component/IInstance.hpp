#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Map/Component/IInstance.hpp"

namespace xp2::GameCore::Cache::Map::Component {

class IInstance : public GameCore::Map::Component::IInstance {
protected:
    IInstance() = default;
public:
    // XP2 declaration 0x27bbce0
    IInstance(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x27bbd00
    virtual ~IInstance();
};

} // namespace xp2::GameCore::Cache::Map::Component
