#include "GameCore/Game/NameManager.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"

// Linux XP2 RVA 0x2a00560
bool GameCore::Game::NameManager::CanUseUnusedCivilizationCityNames() const {
    return true;
}
