#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Map::Component::IInstance
namespace GameCore::Cache::Map::Component {
class IInstance : public GameCore::Map::Component::IInstance {
public:
    // XP2 declaration 0x27bbd00
    virtual ~IInstance();  // virtual slot 0
    // XP2 declaration 0x27bbce0
    IInstance(GameCore::Map::IInstance * pkParent);
    // No separate body
    virtual void InitializeCache(bool) = 0;  // virtual slot 11
    // No separate body
    virtual void UpdateCache(bool, bool) = 0;  // virtual slot 12
};
}
#endif // XP2 scaffold
