#include "GameCore/DroughtID.hpp"
#include "GameCore/OneOffID.hpp"
#include "GameCore/StormID.hpp"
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

// Linux XP2 RVA 0x2c87bc0
GameCore::FixedPoint AtmosphereModel::GetCurrentAverageTemperature() const {
    return ClimateData::GetCurrentAverageTemperature();
}

// Linux XP2 RVA 0x2a13b60
int AtmosphereModel::GetTotalCO2Footprint() const {
    return ClimateData::GetTotalCO2Footprint();
}

// Linux XP2 RVA 0x243d090
int AtmosphereModel::GetPlayerCO2Footprint(GameCore::PlayerTypes ePlayer, bool bLastTurn) const {
    return ClimateData::GetPlayerCO2Footprint(ePlayer, bLastTurn);
}

// Linux XP2 RVA 0x2939640
int AtmosphereModel::GetPlayerThisTurnCO2(GameCore::PlayerTypes ePlayer) const {
    return ClimateData::GetPlayerThisTurnCO2(ePlayer);
}

// Linux XP2 RVA 0x2939670
int AtmosphereModel::GetPlayerLastTurnCO2(GameCore::PlayerTypes ePlayer) const {
    return ClimateData::GetPlayerLastTurnCO2(ePlayer);
}

// Linux XP2 RVA 0x29396a0
int AtmosphereModel::GetLastTurnWorstCO2() const {
    return ClimateData::GetLastTurnWorstCO2();
}

// Linux XP2 RVA 0x29396c0
int AtmosphereModel::GetLastTurnAverageCO2() const {
    return ClimateData::GetLastTurnAverageCO2();
}

// Linux XP2 RVA 0x2c87be0
int AtmosphereModel::GetTotalForestedTiles() const {
    return ClimateData::GetTotalForestedTiles();
}

// Linux XP2 RVA 0x29743a0
int AtmosphereModel::GetTurnFirstResourceConsumed() const {
    return ClimateData::GetTurnFirstResourceConsumed();
}

// Linux XP2 RVA 0x2c87bf0
int AtmosphereModel::GetCumulativeDeforestationPoints() const {
    return ClimateData::GetCumulativeDeforestationPoints();
}

// Linux XP2 RVA 0x29752d0
int AtmosphereModel::GetCO2FootprintModifier() const {
    return ClimateData::GetCO2FootprintModifier();
}

// Linux XP2 RVA 0x2c87c00
GameCore::DeforestationTypes AtmosphereModel::GetDeforestationType() const {
    return ClimateData::GetDeforestationType();
}

// Linux XP2 RVA 0x2c87c10
int AtmosphereModel::GetNextIceLossTurns() const {
    return ClimateData::GetNextIceLossTurns();
}

// Linux XP2 RVA 0x2c87c20
int AtmosphereModel::GetNextSeaLevelRiseTurns() const {
    return ClimateData::GetNextSeaLevelRiseTurns();
}

// Linux XP2 RVA 0x29753b0
int AtmosphereModel::GetFertilityRemovalChance() const {
    return ClimateData::GetFertilityRemovalChance();
}

} // namespace GameCore::Game::Climate

namespace GameCore::Game::Climate {

// Linux XP2 RVA 0x2730ce0
AtmosphereModel::AtmosphereModel() = default;

} // namespace GameCore::Game::Climate
