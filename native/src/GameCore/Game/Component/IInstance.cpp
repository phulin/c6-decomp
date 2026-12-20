#include "GameCore/Game/Component/IInstance.hpp"
#include "GameCore/Game/IInstance.hpp"

namespace GameCore::Game::Component {

// Linux XP2 RVA 0x2976d30
IInstance::IInstance() = default;

// Linux XP2 RVA 0x2976d50
// Linux XP2 RVA 0x2976d60
IInstance::~IInstance() = default;

} // namespace GameCore::Game::Component

// Linux XP2 RVA 0x2976d70
void GameCore::Game::Component::IInstance::DoTurn() {}

// Linux XP2 RVA 0x2976d80
void GameCore::Game::Component::IInstance::Update() {}

// Linux XP2 RVA 0x2976db0
void GameCore::Game::Component::IInstance::InitializeNewGame() {}
