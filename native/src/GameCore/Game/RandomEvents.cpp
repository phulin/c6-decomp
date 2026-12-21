#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/HistoricalEvent.hpp"
#include "String/BasicT.inl"
#include "FixedPointT.inl"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Game/PlayerRandomDamageArray.hpp"
#include "GameCore/Player/CityID.hpp"

// Linux XP2 RVA 0x2a0f450
void GameCore::Game::RandomEvents::Uninitialize() {
}

namespace GameCore::Game {

uint RandomEvents::ms_uiComponentIndex = ~0u;
uint RandomEvents::ms_uiComponentID = 0;

// Linux XP2 RVA 0x2a0ef80
const GameCore::Game::RandomEvents & RandomEvents::Get() {
    return *static_cast<const RandomEvents*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a0efa0
GameCore::Game::RandomEvents & RandomEvents::Edit() {
    return *static_cast<RandomEvents*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a0efc0
void RandomEvents::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

} // namespace GameCore::Game

namespace GameCore::Game {

// Linux XP2 RVA 0x2a125c0
int RandomEvents::PillageImprovement(int plot) {
    PlayerTypes owner;
    return PillageImprovement(plot, owner);
}

// Linux XP2 RVA 0x2a125d0
int RandomEvents::DestroyImprovement(int plot) {
    PlayerTypes owner;
    return DestroyImprovement(plot, owner);
}

// Linux XP2 RVA 0x2a125e0
int RandomEvents::PillageDistrict(int plot) {
    PlayerTypes owner;
    return PillageDistrict(plot, owner);
}

} // namespace GameCore::Game

namespace GameCore::Game {

// Linux XP2 RVA 0x2a0f300
void RandomEvents::Initialize(Game::IInstance* parent) {
    m_pkParent = parent;
    ::String::Basic header("Game Turn, Realism, Total CO2, CO2 Bldgs, CO2 Projects, CO2 Routes, CO2 Units, "
                           "Deforestation, ClimateChange, Volcanoes (Total), NW Volcanoes, Volcanoes (Active), "
                           "Eruptions, Floodable Rivers, Floods, NaturalWonderEruptions");
    Context::Globals::GetLogging()->SetLogFileName(0x139cb572u, L"Game_RandomEvents.csv", 0, header.c_str());
    Context::Globals::GetLogging()->SetTypeEnabled(0x139cb572u, true);
    m_xEruptionPercentChance = 0;
    m_xFloodPercentChance = 0;
    m_xStormPercentChance = 0;
    m_xDroughtPercentChance = 0;
    m_xFirePercentChance = 0;
    m_xOneOffPercentChance = 0;
    m_xEruptionClimateIncreasedChance = 0;
    m_xFloodClimateIncreasedChance = 0;
    m_xStormClimateIncreasedChance = 0;
    m_xDroughtClimateIncreasedChance = 0;
    m_xFireClimateIncreasedChance = 0;
    m_xOneOffClimateIncreasedChance = 0;
    m_eRealismOverride = RealismSettingTypes::NO_REALISM_SETTING;
    m_aHistoricalEvents.clear();
}

} // namespace GameCore::Game
