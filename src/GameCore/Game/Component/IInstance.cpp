#include "GameCore/Game/Component/IInstance.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "au/GameCore/Game/Component/IInstance.cpp.h"

namespace GameCore::Game::Component {



} // namespace GameCore::Game::Component

// Linux XP2 RVA 0x2976d70
void GameCore::Game::Component::IInstance::DoTurn() {}

// Linux XP2 RVA 0x2976d80
void GameCore::Game::Component::IInstance::Update() {}

// Linux XP2 RVA 0x2976db0
void GameCore::Game::Component::IInstance::InitializeNewGame() {}

// Linux XP2 RVA 0x2976d90
bool GameCore::Game::Component::IInstance::RestoreVisualState(VisualStateSequence) { return true; }

// Linux XP2 RVA 0x2976da0
bool GameCore::Game::Component::IInstance::InitializeVisualState(VisualStateSequence) { return true; }

namespace GameCore::Game::Component {
IInstance::IInstance() = default;
}

namespace GameCore::Game::Component {
IInstance::~IInstance() = default;
}
