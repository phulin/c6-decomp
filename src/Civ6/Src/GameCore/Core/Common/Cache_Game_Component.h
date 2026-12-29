#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Core/Common/Game_Component.h"

namespace GameCore::Cache::Game::Component {

class IInstance : public GameCore::Game::Component::IInstance {
public:
    // XP2 declaration 0x284a740
    IInstance();
    virtual void InitializeCache(bool) = 0;
    virtual void UpdateCache(bool, bool) = 0;
};

} // namespace GameCore::Cache::Game::Component
