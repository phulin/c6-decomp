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
