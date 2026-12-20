#include "GameCore/Game/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Game/NationalParks.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/NationalParkID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Localization/String.hpp"

// Linux XP2 RVA 0x2a04e90
void GameCore::Game::NationalParks::DoTurn() {
}

namespace GameCore::Game {

uint NationalParks::ms_uiComponentIndex = ~0u;
uint NationalParks::ms_uiComponentID = 0;

// Linux XP2 RVA 0x2a04bb0
const GameCore::Game::NationalParks & NationalParks::Get() {
    return *static_cast<const NationalParks*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a04bd0
GameCore::Game::NationalParks & NationalParks::Edit() {
    return *static_cast<NationalParks*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a04bf0
void NationalParks::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

} // namespace GameCore::Game
