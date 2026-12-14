#pragma once

#include "xp2/types.hpp"
#include "c6/components/world_turn.hpp"

namespace GameCore::Cache::Map::Component {

class IInstance : public GameCore::Map::Component::IInstance {
protected:
    IInstance() = default;
public:
    virtual void UpdateCache(bool bUpdateChildObjects, bool bSyncCheck) = 0;

    // XP2 declaration 0x27bbce0
    IInstance(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x27bbd00
    virtual ~IInstance();
};

} // namespace GameCore::Cache::Map::Component
