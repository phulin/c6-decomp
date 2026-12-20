#include "GameCore/Game/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Game/Stats.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Combat/Results.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"

// Linux XP2 RVA 0x2a1c010
void GameCore::Game::Stats::DoTurn() {
}

namespace GameCore::Game {

uint Stats::ms_uiComponentIndex = ~0u;
uint Stats::ms_uiComponentID = 0;

// Linux XP2 RVA 0x2a1b730
const GameCore::Game::Stats & Stats::Get() {
    return *static_cast<const Stats*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a1b750
GameCore::Game::Stats & Stats::Edit() {
    return *static_cast<Stats*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a1b770
void Stats::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x2a1c4d0
GameCore::Game::Instance & Stats::EditParent() {
    return *static_cast<Game::Instance*>(m_pkParent);
}

} // namespace GameCore::Game
