#include "GameCore/Game/Climate/AtmosphereModel.hpp"
#include "FAutoArchive.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Game/Climate/ClimateData.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"

namespace GameCore::Game::Climate {

// Linux XP2 RVA 0x29744a0
float AtmosphereModel::GetTemperatureChange() const { return ClimateData::GetTemperatureChange(); }

// Linux XP2 RVA 0x2975390
bool AtmosphereModel::HaltStormFertility() const { return ClimateData::HaltStormFertility(); }

// Linux XP2 RVA 0x2dea090
bool AtmosphereModel::HaltFloodFertility() const { return ClimateData::HaltFloodFertility(); }

} // namespace GameCore::Game::Climate

namespace GameCore::Game::Climate {

// Linux XP2 RVA 0x2730ce0
AtmosphereModel::AtmosphereModel() = default;

} // namespace GameCore::Game::Climate
