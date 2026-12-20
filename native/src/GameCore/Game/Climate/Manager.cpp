#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Game/Climate/AtmosphereModel.hpp"
#include "GameCore/Game/Climate/ClimateData.hpp"
#include "GameCore/Game/Climate/ClimateDataModel.hpp"
#include "GameCore/Game/Climate/Drought.hpp"
#include "GameCore/Game/Climate/DroughtModel.hpp"
#include "GameCore/Game/Climate/OneOff.hpp"
#include "GameCore/Game/Climate/ResourceModel.hpp"
#include "GameCore/Game/Climate/SeaLevelModel.hpp"
#include "GameCore/Game/Climate/Storm.hpp"
#include "GameCore/Game/Climate/StormModel.hpp"
#include "GameCore/Game/HistoricalEvent.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/PossibleEvent.hpp"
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

// Linux XP2 RVA 0x296b100
void GameCore::Game::Climate::Manager::Uninitialize() {
}

namespace GameCore::Game::Climate {

// Linux XP2 RVA 0x2730900
const GameCore::Game::Climate::ClimateDataModel & Manager::GetClimateModel() const { return m_kValues; }

// Linux XP2 RVA 0x2730cc0
const GameCore::Game::Climate::ClimateData & Manager::GetValues() const { return GetClimateModel().GetValues(); }

// Linux XP2 RVA 0x29735b0
GameCore::Game::Climate::ClimateData & Manager::EditValues() {
    return m_kValues.EditValues();
}

// Linux XP2 RVA 0x29746f0
float Manager::GetTemperatureChange() const {
    return GetAtmosphereModel().GetTemperatureChange();
}

// Linux XP2 RVA 0x2974ab0
bool Manager::HaltStormFertility() const {
    return GetAtmosphereModel().HaltStormFertility();
}

// Linux XP2 RVA 0x2a13520
const GameCore::Game::Climate::ResourceModel & Manager::GetResourceModel() const { return m_kValues; }

// Linux XP2 RVA 0x2c87b40
const GameCore::Game::Climate::SeaLevelModel & Manager::GetSeaLevelModel() const { return m_kValues; }

// Linux XP2 RVA 0x2c87b90
const GameCore::Game::Climate::AtmosphereModel & Manager::GetAtmosphereModel() const { return m_kValues; }

} // namespace GameCore::Game::Climate
