#include "FAutoVariableAccess.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "Types/VectorLifetime.inl"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Message/SignalBase/ProtoSignal.inl"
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
#include "GameCore/Player/Signals.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "Platform/JobSet.hpp"

// Linux XP2 RVA 0x21b8d50
bool GameCore::AI::Planning::Manager::IsInitialized() const {
    return m_Initialized;
}

namespace GameCore::AI::Planning {

// Linux XP2 RVA 0x21b8d20
bool Manager::Initialize(GameCore::Player::Instance * player) {
    if (!m_Initialized) {
        m_player = player;
        InitArchive();
        InitializeSignals();
        m_Initialized = true;
    }
    return true;
}

// Linux XP2 RVA 0x21b8ce0
Manager::~Manager() = default;

// Linux XP2 RVA 0x21b7600
void Manager::InitializeSignals() {
    m_turnActivatedSignal = m_player->GetSignals().OnTurnActivate.Subscribe(
        Message::Slot(this, &Manager::DoTurnActivate));
    m_turnDeactivatedSignal = m_player->GetSignals().OnDoTurnDeactivate.Subscribe(
        Message::Slot(this, &Manager::DoTurnDeactivate));
}

// Linux XP2 RVA 0x21b94b0
void Manager::OnWarDeclared() {
    const auto& targets = m_player->GetTargets();
    for (auto& planner : m_unitPlanners.edit()) planner.Reinitialize(targets, 2);
    RunPlanningJobs();
}

// Linux XP2 RVA 0x21b7720
void Manager::InitArchive() {
    if (m_player->IsParticipant()) {
        m_syncArchive.SetID(Player::ComponentID{m_player->GetID(), 0,
                                                Player::ComponentID::AI_UNIT_PLANNING_MANAGER}.GetBits());
    } else {
        m_syncArchive.SetID(UINT32_MAX);
    }
    Context::Globals::GetLogging()->SetLogFileName(
        AI_PLANNING_LOG, L"AI_Planning.csv", 0,
        "Game Turn, Player, Unit, Num Spots, Locations");
    GameCore::Interfaces::ILoggingManager1 * logging = Context::Globals::GetLogging();
    logging->SetTypeEnabled(AI_PLANNING_LOG,
                            Context::Globals::GetLogging()->IsEnabled(0x10b39140u));
}

} // namespace GameCore::AI::Planning
