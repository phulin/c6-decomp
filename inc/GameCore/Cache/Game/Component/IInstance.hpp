#pragma once

#include "Libraries.hpp"

#include "GameCore/Game/Component/IInstance.hpp"

namespace GameCore::Cache::Game::Component {

class IInstance : public GameCore::Game::Component::IInstance {
public:
    // XP2 declaration 0x284a740
    IInstance() = default;
    virtual void InitializeCache(bool) = 0;
    virtual void UpdateCache(bool, bool) = 0;
};

} // namespace GameCore::Cache::Game::Component
