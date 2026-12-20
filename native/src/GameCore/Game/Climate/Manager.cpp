#include "GameCore/Game/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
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

uint Manager::ms_uiComponentIndex = ~0u;
uint Manager::ms_uiComponentID = 0;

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

// Linux XP2 RVA 0x296ae80
const GameCore::Game::Climate::Manager & Manager::Get() {
    return *static_cast<const Manager*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x296aea0
GameCore::Game::Climate::Manager & Manager::Edit() {
    return *static_cast<Manager*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x296aec0
void Manager::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x296b0e0
void Manager::Initialize(GameCore::Game::IInstance * pkParent) {
    m_pkParent = pkParent;
    m_kValues.EditValues().Initialize();
}

// Linux XP2 RVA 0x296b110
void Manager::Reset() {
    Initialize(m_pkParent);
}

// Linux XP2 RVA 0x213d1c0
const GameCore::Game::Climate::StormModel & Manager::GetStormModel() const {
    return m_kValues;
}

// Linux XP2 RVA 0x21d5d20
const GameCore::Game::Climate::DroughtModel & Manager::GetDroughtModel() const {
    return m_kValues;
}

// Linux XP2 RVA 0x2430380
int Manager::GetClimateChangeLevel() const {
    return GetClimateModel().GetClimateChangeLevel();
}

// Linux XP2 RVA 0x2974490
int Manager::GetClimateChangeFromRealism() const {
    return GetClimateModel().GetClimateChangeFromRealism();
}

// Linux XP2 RVA 0x2974420
int Manager::GetClimateChangeForLastSeaLevelEvent() const {
    return GetSeaLevelModel().GetClimateChangeForLastSeaLevelEvent();
}

// Linux XP2 RVA 0x2974580
void Manager::SetClimateChangeForLastSeaLevelEvent(int iLevel) {
    m_kValues.SetClimateChangeForLastSeaLevelEvent(iLevel);
}

// Linux XP2 RVA 0x2974520
int Manager::GetSeverityForLastSeaLevelEvent() const {
    return GetSeaLevelModel().GetSeverityForLastSeaLevelEvent();
}

// Linux XP2 RVA 0x2974590
void Manager::SetSeverityForLastSeaLevelEvent(int iLevel) {
    m_kValues.SetSeverityForLastSeaLevelEvent(iLevel);
}

// Linux XP2 RVA 0x2a13500
int Manager::GetTotalCO2Footprint() const {
    return GetAtmosphereModel().GetTotalCO2Footprint();
}

// Linux XP2 RVA 0x242d2e0
int Manager::GetPlayerCO2Footprint(GameCore::PlayerTypes ePlayer, bool bLastTurn) const {
    return GetAtmosphereModel().GetPlayerCO2Footprint(ePlayer, bLastTurn);
}

// Linux XP2 RVA 0x2939330
int Manager::GetPlayerThisTurnCO2(GameCore::PlayerTypes ePlayer) const {
    return GetAtmosphereModel().GetPlayerThisTurnCO2(ePlayer);
}

// Linux XP2 RVA 0x2939350
int Manager::GetPlayerLastTurnCO2(GameCore::PlayerTypes ePlayer) const {
    return GetAtmosphereModel().GetPlayerLastTurnCO2(ePlayer);
}

// Linux XP2 RVA 0x2939390
int Manager::GetLastTurnAverageCO2() const {
    return GetAtmosphereModel().GetLastTurnAverageCO2();
}

// Linux XP2 RVA 0x2939370
int Manager::GetLastTurnWorstCO2() const {
    return GetAtmosphereModel().GetLastTurnWorstCO2();
}

// Linux XP2 RVA 0x2df1f60
void Manager::ChangeTilesFlooded(int iDelta) {
    m_kValues.ChangeTilesFlooded(iDelta);
}

// Linux XP2 RVA 0x2df1f80
void Manager::ChangeTilesSubmerged(int iDelta) {
    m_kValues.ChangeTilesSubmerged(iDelta);
}

// Linux XP2 RVA 0x29743f0
int Manager::GetCO2FootprintModifier() const {
    return GetAtmosphereModel().GetCO2FootprintModifier();
}

// Linux XP2 RVA 0x2974b30
int Manager::GetFertilityRemovalChance() const {
    return GetAtmosphereModel().GetFertilityRemovalChance();
}

// Linux XP2 RVA 0x2967930
void Manager::PostUnserialize() {
    InitializeLists();
}

} // namespace GameCore::Game::Climate
