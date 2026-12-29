#include "Civ6/Src/GameCore/Core/Common/Game_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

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

// Linux XP2 RVA 0x2976d70
void GameCore::Game::Component::IInstance::DoTurn() {}

// Linux XP2 RVA 0x2976d80
void GameCore::Game::Component::IInstance::Update() {}

// Linux XP2 RVA 0x2976db0
void GameCore::Game::Component::IInstance::InitializeNewGame() {}
