#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/AI/Planning/Manager.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/AI/Planning/UnitPlanningJob.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Formation/Movement.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Platform/JobSet.hpp"

// Linux XP2 RVA 0x21b8d50
bool GameCore::AI::Planning::Manager::IsInitialized() const {
    return m_Initialized;
}

namespace GameCore::AI::Planning {

// Linux XP2 RVA 0x21b8ce0
Manager::~Manager() {
    // Hosts may release the receiver before the player.
    Uninitialize();
}

// Linux XP2 RVA 0x21b94b0
void Manager::OnWarDeclared() {
    const auto& targets = m_player->GetTargets();
    for (auto& planner : m_unitPlanners.edit()) planner.Reinitialize(targets, 2);
    RunPlanningJobs();
}

// Linux XP2 RVA 0x21b7720
void Manager::InitArchive() {
    m_syncArchive.SetID(m_player->IsParticipant()
        ? Player::ComponentID{m_player->GetID(), 0, Player::ComponentID::AI_UNIT_PLANNING_MANAGER}.GetBits()
        : UINT32_MAX);
}

} // namespace GameCore::AI::Planning
