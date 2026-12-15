#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Game/WorldTurn.hpp"

namespace GameCore::Cache::Map::Component {

class IInstance : public GameCore::Map::Component::IInstance {
protected:
    IInstance() : GameCore::Map::Component::IInstance(nullptr) {}
public:
    virtual void UpdateCache(bool bUpdateChildObjects, bool bSyncCheck) = 0;

    // XP2 declaration 0x27bbce0
    IInstance(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x27bbd00
    virtual ~IInstance();
};

} // namespace GameCore::Cache::Map::Component
