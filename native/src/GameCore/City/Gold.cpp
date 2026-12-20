#include "GameCore/City/Commands/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Messages/CityCommand.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/City/Gold.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/HashID.hpp"
#include "GameCore/PlotCoord.hpp"

// Linux XP2 RVA 0x2887bb0
void GameCore::City::Gold::DoFoundCity() {
}

namespace GameCore::City {

// Linux XP2 RVA 0x2887a00
Gold::~Gold() = default;

} // namespace GameCore::City
