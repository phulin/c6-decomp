#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Capabilities/Instance.hpp"
#include "GameCore/Game/Capabilities/PlayerAllowances.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Utilities/Functions.hpp"

namespace GameCore::Game::Capabilities {

// Linux XP2 RVA 0x29656e0
bool Manager::HasCapability(const char * name) const {
    return name && HasCapability(GameCore::Utilities::MakeHash(name));
}

} // namespace GameCore::Game::Capabilities
