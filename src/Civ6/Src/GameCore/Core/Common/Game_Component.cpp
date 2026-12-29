#include "Civ6/Src/GameCore/Core/Common/Game_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "au/GameCore/Game/Component/IInstance.cpp.h"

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
