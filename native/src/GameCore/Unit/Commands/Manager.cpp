#include "GameCore/Unit/Commands/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Unit/Commands/BaseHandler.hpp"
#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Instance.hpp"

// Linux XP2 RVA 0x2d8b5d0
void GameCore::Unit::Commands::Manager::Reset() {
}

// Linux XP2 RVA 0x2d8b5e0
void GameCore::Unit::Commands::Manager::RegisterCommands() {
}

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d8b5c0
void Manager::Uninitialize() { UnregisterCommands(); }

} // namespace GameCore::Unit::Commands
