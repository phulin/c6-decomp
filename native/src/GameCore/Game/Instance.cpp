#include "GameCore/Game/Instance.hpp"
#include "FAutoVariable.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/Analysis/Manager.hpp"
#include "GameCore/Combat/Manager.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Game/VictoryManager.hpp"
#include "GameCore/GameSummary/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameCore/Game/Component/IInstance.hpp"

namespace GameCore::Game {

// Linux XP2 RVA 0x2660bf0
// Linux XP2 RVA 0x2660a70
Instance::~Instance() {
    while (!m_kComponentRegistry.empty()) m_kComponentRegistry.pop_back();
}

// Linux XP2 RVA 0x26614e0
void Instance::InitializeComponents() {
    for (unsigned int i = 0; i < GetComponentCount(); ++i)
        EditComponentByIndex(i)->Initialize(this);
}

// Linux XP2 RVA 0x2661540
void Instance::UninitializeComponents() {
    for (auto count = GetComponentCount(); count > 0; --count)
        EditComponentByIndex(count - 1)->Uninitialize();
}

// Linux XP2 RVA 0x2667800
GameCore::GameSummary::Instance & Instance::EditGameSummary() {
    return *m_pkGameSummary;
}

// Linux XP2 RVA 0x2667a40
bool Instance::IsKindOf(uint uiType) const { return uiType == 0; }

// Linux XP2 RVA 0x2667a50
bool Instance::IsFinalKindOf(uint uiType) const { return uiType == 0; }

// Linux XP2 RVA 0x290d950
GameCore::GameSummary::Instance & Instance::GetGameSummary() {
    return *m_pkGameSummary;
}

// Linux XP2 RVA 0x2d7b500
const GameCore::GameSummary::Instance & Instance::GetGameSummary() const {
    return *m_pkGameSummary;
}

} // namespace GameCore::Game

// Linux XP2 RVA 0x1fe2220
GameCore::Map::Instance& GameCore::Game::Instance::GetMap() {
    return *m_pkMap;
}
