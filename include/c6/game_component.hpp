#pragma once

#if 0 // XP2 scaffold
// GameCore::Game::Component::IInstance
namespace GameCore::Game::Component {
class IInstance : public CoreComponent<GameCore::Game::IInstance> {
public:
    // XP2 declaration 0x2976d30
    IInstance();
    // XP2 declaration 0x2976d50
    // XP2 declaration 0x2976d60
    virtual ~IInstance();  // virtual slot 0
    // XP2 declaration 0x2976d70
    virtual void DoTurn();  // virtual slot 5
    // XP2 declaration 0x2976d80
    virtual void Update();  // virtual slot 6
    // XP2 declaration 0x2976d90
    virtual bool RestoreVisualState(GameCore::Game::Component::VisualStateSequence eSequence);  // virtual slot 7
    // XP2 declaration 0x2976da0
    virtual bool InitializeVisualState(GameCore::Game::Component::VisualStateSequence eSequence);  // virtual slot 8
    // XP2 declaration 0x2976db0  stock other-body
    virtual void InitializeNewGame();  // virtual slot 9
};
}
#endif // XP2 scaffold
