#include "GameCore/City/Commands/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/Commands/BaseHandler.hpp"
#include "GameCore/City/Commands/Command.hpp"
#include "GameCore/City/Commands/Destroy.hpp"
#include "GameCore/City/Commands/NameCity.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Commands/Request.hpp"
#include "GameCore/City/Commands/WMDStrike.hpp"
#include "GameCore/City/Commands/XP2/Purchase.hpp"
#include "GameCore/City/Gold.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Messages/CityCommand.hpp"
#include "GameCore/Player/Processor.hpp"

// Linux XP2 RVA 0x281afb0
void GameCore::City::Commands::Manager::Reset() {
}

// Linux XP2 RVA 0x281afc0
void GameCore::City::Commands::Manager::RegisterCommands() {
}

namespace GameCore::City::Commands {

// Linux XP2 RVA 0x281afa0
void Manager::Uninitialize() { UnregisterCommands(); }

} // namespace GameCore::City::Commands
