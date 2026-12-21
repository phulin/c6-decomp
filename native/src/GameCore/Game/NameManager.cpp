#include "FAutoVariableAccess.inl"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Game/NameManager.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"

// Linux XP2 RVA 0x2a00560
bool GameCore::Game::NameManager::CanUseUnusedCivilizationCityNames() const {
    return true;
}

namespace GameCore::Game {

uint NameManager::ms_uiComponentIndex = ~0u;
uint NameManager::ms_uiComponentID = 0;

// Linux XP2 RVA 0x29ff870
const GameCore::Game::NameManager & NameManager::Get() {
    return *static_cast<const NameManager*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x29ff890
GameCore::Game::NameManager & NameManager::Edit() {
    return *static_cast<NameManager*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x29ff8b0
void NameManager::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x29ffca0
void NameManager::Uninitialize() {
    m_UsedCityNames.edit().clear();
    m_UnitNameParts.clear();
    m_bSkipContinentSearches = false;
}

} // namespace GameCore::Game
