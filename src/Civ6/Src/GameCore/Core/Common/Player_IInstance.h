#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::AI { class PlayerComponent; }
namespace GameCore::Player::Component { class IInstance; }
namespace GameCore::Player { class Manager; }

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Player {

class IInstance {
    friend class Manager;
    using ComponentArray = std::vector<std::unique_ptr<GameCore::Player::Component::IInstance, std::default_delete<GameCore::Player::Component::IInstance> >, std::allocator<std::unique_ptr<GameCore::Player::Component::IInstance, std::default_delete<GameCore::Player::Component::IInstance> > > >;
    using AIComponentArray = std::vector<std::unique_ptr<GameCore::AI::PlayerComponent, std::default_delete<GameCore::AI::PlayerComponent> >, std::allocator<std::unique_ptr<GameCore::AI::PlayerComponent, std::default_delete<GameCore::AI::PlayerComponent> > > >;
protected:
    GameCore::Player::IInstance::ComponentArray m_kComponents;
    GameCore::Player::IInstance::AIComponentArray m_kAIComponents;
public:
    // XP2 declaration 0x2b1c5e0
    IInstance();
    // XP2 declaration 0x2b1c600
    // XP2 declaration 0x2b1c630
    virtual ~IInstance();
    // XP2 declaration 0x2b1c650
    const GameCore::Player::Component::IInstance * GetComponentByIndex(uint uiIndex) const;
    // XP2 declaration 0x2b1c670
    GameCore::Player::Component::IInstance * EditComponentByIndex(uint uiIndex);
    // XP2 declaration 0x2b1c690
    uint GetComponentCount() const;
    // XP2 declaration 0x2b1c720
    const GameCore::AI::PlayerComponent * GetAIComponentByIndex(uint uiIndex) const;
    // XP2 declaration 0x2b1c740
    GameCore::AI::PlayerComponent * EditAIComponentByIndex(uint uiIndex);
    // XP2 declaration 0x2b1c760
    uint GetAIComponentCount() const;
protected:
    // XP2 declaration 0x2b1c6a0
    void AddComponent(GameCore::Player::Component::IInstance * pkComponent);
    // XP2 declaration 0x2b1c770
    void AddComponent(GameCore::AI::PlayerComponent * pkComponent);
};

} // namespace GameCore::Player
