#pragma once
#include "GameCore/Game/Capabilities/Functions.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
namespace GameCore::Game::Capabilities {
inline bool HasInstance() {
    return Manager::HasInstance();
}
}
