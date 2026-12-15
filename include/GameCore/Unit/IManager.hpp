#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Game/Component/IInstance.hpp"

namespace GameCore::Unit {

class IManager : public GameCore::Game::Component::IInstance {
public:
    IManager();
    ~IManager() override = 0;
};

} // namespace GameCore::Unit
