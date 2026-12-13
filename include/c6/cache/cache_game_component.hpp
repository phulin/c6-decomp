#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Game::Component::IInstance
namespace GameCore::Cache::Game::Component {
class IInstance : public GameCore::Game::Component::IInstance {
public:
    // XP2 declaration 0x284a760
    virtual ~IInstance();  // virtual slot 0
    // XP2 declaration 0x284a740
    IInstance();
    // No separate body
    virtual void InitializeCache(bool) = 0;  // virtual slot 10
    // No separate body
    virtual void UpdateCache(bool, bool) = 0;  // virtual slot 11
};
}
#endif // XP2 scaffold
