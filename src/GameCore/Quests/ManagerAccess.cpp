#include "GameCore/Quests/Manager.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Quests/ManagerAccess.cpp.h"

namespace GameCore::Quests {

uint Manager::ms_uiComponentIndex = ~0u;
uint Manager::ms_uiComponentID;

// Linux XP2 RVA 0x26a6e50
const Manager & Manager::Get() {
    return *static_cast<const Manager*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x26a6e70
Manager & Manager::Edit() {
    return *static_cast<Manager*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x26a6e90
void Manager::RegisterComponent(const char * pszComponentID, Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

} // namespace GameCore::Quests
