#include "Types/VectorLifetime.inl"
#include "GameCore/AI/BoostManager.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/BoostSupport.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Boost.hpp"
#include "GameCore/Definition/BoostName.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x1fc98a0
BoostManager::BoostManager()
    : m_allowedActiveBoosts(0) {}

// Linux XP2 RVA 0x1fc9940
void BoostManager::Uninitialize() {
    m_managedBoosts.clear();
    m_supportFunctions.clear();
    m_allowedActiveBoosts = 0;
    m_player = nullptr;
}

// Linux XP2 RVA 0x1fc9970
void BoostManager::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    auto& handler = Context::Globals::GetGame()->GetGlobalAi().GetTechBoostHandler();
    handler.ExecuteAgendaQuery(m_supportFunctions, agenda, m_player->GetHandicap());
}

} // namespace GameCore::AI
