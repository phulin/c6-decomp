#include "GameCore/Player/ComponentID.inl"
#include "AutoVariableString.hpp"
#include "AutoVariable/Functions.hpp"
#include "FAutoVariableAccess.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "FAutoArchiveClassContainer.inl"
#include "FixedPointT.inl"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/AI/Planning/Manager.hpp"
#include "GameCore/AI/Planning/UnitPlanningJob.inl"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/TargetType.hpp"
#include "GameCore/Formation/Movement.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.inl"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Route/Manager.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Message/SignalBase/ProtoSignal.inl"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Signals.hpp"
#include "GameCore/Player/Units.inl"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "Platform/JobSet.hpp"
#include "RecycledIDContainer.inl"
#include "Types/Vector.inl"

#include <algorithm>
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Definition/Unit.hpp"

// XP2 sees these before their callers, which then need no unwind path.
namespace Types {
template ptr64<GameCore::AI::Planning::Instance::MoveInformation>::operator
    GameCore::AI::Planning::Instance::MoveInformation*() const;
template void Vector<GameCore::AI::Planning::Instance::MoveInformation, LinearAlloc::Default<1, 0>>::Destroy(
    GameCore::AI::Planning::Instance::MoveInformation*, unsigned);
template unsigned Vector<GameCore::AI::Planning::Instance::MoveInformation, LinearAlloc::Default<1, 0>>::size() const;
} // namespace Types

// Linux XP2 RVA 0x21a36f0
bool GameCore::AI::Planning::Instance::HasPotentialKill() const {
    return m_hasKill;
}

// Linux XP2 RVA 0x294a970
bool GameCore::AI::Planning::Instance::GetsCombatInfo() const {
    return true;
}

namespace GameCore::AI::Planning {

// Linux XP2 RVA 0x21b7a00
Instance::~Instance() {
    m_availablePlots.clear();
}

// Linux XP2 RVA 0x21b7c20
void Instance::Reinitialize(const GameCore::AI::Targets & targets, int) {
    // XP2 retains the original search horizon and allocation.
    m_availablePlots.clear();
    SetupTargets(targets);
}

// Linux XP2 RVA 0x21b9d80
const GameCore::Unit::Instance * Instance::GetUnit() const { return m_unit; }

// Linux XP2 RVA 0x21b9d90
size_t Instance::size() const { return m_availablePlots.size(); }

// Linux XP2 RVA 0x21b8910
bool Instance::CanReach(const GameCore::PlotCoord & location, uint numTurns, bool movesRemain,
                        uint distance, GameCore::PlotCoord * goodLocation) const {
    // Linux XP2 RVA 0x21b9530
    const auto exact = [&location, &numTurns, &movesRemain](const MoveInformation & move) {
        if (!(move.ReachablePosition == location)) return false;
        if (move.NumTurns > numTurns) return false;
        if (movesRemain) return move.MovesRemaining > GameCore::FixedPoint(0);
        return true;
    };
    if (!distance) {
        const auto move = std::find_if(m_availablePlots.begin(), m_availablePlots.end(), exact);
        if (move != m_availablePlots.end()) {
            if (goodLocation) *goodLocation = move->ReachablePosition;
            return true;
        }
    } else {
        const auto * map = GameCore::Context::Globals::GetMap();
        // Linux XP2 RVA 0x21b9590
        const auto atDistance = [&](const MoveInformation & move) {
            return static_cast<uint>(map->GetPlotDistance(move.ReachablePosition, location)) == distance &&
                   move.NumTurns <= numTurns &&
                   (!movesRemain || move.MovesRemaining > GameCore::FixedPoint(0)) &&
                   (Unit::Placement::GetFriendlyUnitsOfTypeCount(
                        m_unit->GetFormation(),
                        map->GetUnits().GetUnits(move.ReachablePosition, m_unit->GetLocationLayer()),
                        false) == 0 ||
                    move.ReachablePosition == m_unit->GetLocation());
        };
        const auto move = std::find_if(m_availablePlots.begin(), m_availablePlots.end(), atDistance);
        if (move != m_availablePlots.end()) {
            if (goodLocation) *goodLocation = move->ReachablePosition;
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x21b8a70
bool Instance::TurnsTo(const GameCore::PlotCoord & location, uint & numTurns,
                       GameCore::FixedPoint & movesLeft) const {
    // Linux XP2 RVA 0x21b9680
    const auto matches = [&location](const MoveInformation & move) {
        return move.ReachablePosition == location;
    };
    const auto move = std::find_if(m_availablePlots.begin(), m_availablePlots.end(), matches);
    if (move == m_availablePlots.end()) return false;
    numTurns = move->NumTurns;
    movesLeft = move->MovesRemaining;
    return true;
}

// Linux XP2 RVA 0x21b8b00
const GameCore::AI::Planning::Instance::TargetInformation * Instance::TargetInfo(GameCore::Player::ComponentID id, GameCore::AI::AiTargetType targetType) const {
    // Linux XP2 RVA 0x21b9690
    const auto matches = [&id, targetType](const TargetInformation & target) {
        return target.TargetId == id && (targetType == AiTargetType{-1} || target.TargetType == targetType);
    };
    const auto target = std::find_if(m_availableTargets.begin(), m_availableTargets.end(), matches);
    return target == m_availableTargets.end() ? nullptr : &*target;
}

} // namespace GameCore::AI::Planning

namespace GameCore::AI::Planning {

// Linux XP2 RVA 0x21b88f0
bool Instance::IsUnit(GameCore::IDType id) const {
    return m_unit->GetID() == id;
}

} // namespace GameCore::AI::Planning

// Linux XP2 RVA 0x21b8d50
bool GameCore::AI::Planning::Manager::IsInitialized() const {
    return m_Initialized;
}

// Linux XP2 RVA 0x21b8d60
void GameCore::AI::Planning::Manager::Uninitialize() {
    if (!m_Initialized) return;
    m_Initialized = false;
    m_syncArchive.SetID(UINT32_MAX);
    if (m_player) {
        m_player->GetSignals().OnTurnActivate.Unsubscribe(m_turnActivatedSignal);
        m_player->GetSignals().OnDoTurnDeactivate.Unsubscribe(m_turnDeactivatedSignal);
    }
    m_unitPlanners.edit().clear();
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

// Linux XP2 RVA 0x21b8b80
Manager::Manager()
    : m_syncArchive(*this, AutoVariableString("AI::Planning::Manager"),
                    AutoVariable::GetSyncManager()),
      m_Initialized(false),
      m_player(nullptr),
      m_priority("m_priority", m_syncArchive, Control::ControlPriority{3}, false),
      m_unitPlanners("m_unitPlanners", m_syncArchive) {}

// Linux XP2 RVA 0x21b8ce0
Manager::~Manager() = default;

// Linux XP2 RVA 0x21b7600
void Manager::InitializeSignals() {
    m_turnActivatedSignal = m_player->GetSignals().OnTurnActivate.Subscribe(
        Message::Slot(this, &Manager::DoTurnActivate));
    m_turnDeactivatedSignal = m_player->GetSignals().OnDoTurnDeactivate.Subscribe(
        Message::Slot(this, &Manager::DoTurnDeactivate));
}

// Linux XP2 RVA 0x21b9040
void Manager::LogPlanningOutput() const {
    Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(0x5a8a30ceu);
    if (!log || !log->IsEnabled()) return;
    Context::Globals::GetMap();
    const int gameTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    for (const Instance& planner : m_unitPlanners.get()) {
        const Unit::Instance* unit = planner.GetUnit();
        if (!unit) continue;
        ::String::Basic plots;
        ::String::Basic text;
        for (const auto& plan : planner) {
            text.Format(", %d:%d(%d/%d)", plan.ReachablePosition.x, plan.ReachablePosition.y, plan.NumTurns, plan.MovesRemaining.AsInt());
            plots.Append(text.c_str());
        }
        ::String::Basic line;
        line.Format("%d, %d, %s, %d", gameTurn, m_player->GetID(), unit->GetDefinition()->GetUnitType(),
                    planner.size());
        line.Append(plots);
        log->Message(line.c_str());
    }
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

// Linux XP2 RVA 0x21b9280
void Manager::DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool) {
    if (!(m_priority == priority) || !m_player) return;

    {
        auto& planners = m_unitPlanners.edit();
        const Instance empty;
        planners.push_back_copy(empty, m_player->GetUnits().GetList().Size());
    }

    auto planner = m_unitPlanners.edit().begin();
    auto& units = m_player->EditUnits();
    for (auto unit = units.Begin(); unit != units.End(); ++planner, ++unit) {
        unit->SetAiPlanner(planner);
        planner->Initialize(&*unit, m_player->GetTargets(), 2);
    }
    RunPlanningJobs();
}

// Linux XP2 RVA 0x21b9400
void Manager::DoTurnDeactivate(GameCore::AI::Control::ControlPriority) {
    m_unitPlanners.edit().clear();
    auto& units = m_player->EditUnits();
    for (auto unit = units.Begin(); unit != units.End(); ++unit)
        unit->SetAiPlanner(nullptr);
}

// Linux XP2 RVA 0x21b8de0
void Manager::RunPlanningJobs() {
    uint uiWorkSize = m_unitPlanners.get().size();
    if (!uiWorkSize) return;

    Game::Instance::Edit().IncrementGameStateLock();
    uint uiThreadCount = std::min(
        uiWorkSize, Formation::Movement::GetInstance().GetMaxPathFinders());
    if (uiThreadCount <= 1) {
        for (auto& job : m_unitPlanners.edit()) job.Execute();
    } else {
        PlannerInUseVector aPlannersInUse;
        aPlannersInUse.resize(m_unitPlanners.get().size(), 0);
        ::Types::Vector<UnitPlanningJob, ::Types::LinearAlloc::Default<1, 0> > kPlanningJobs;
        kPlanningJobs.resize(uiThreadCount);

        auto* pPlanners = &m_unitPlanners.edit();
        for (auto& kJob : kPlanningJobs) kJob.Intialize(pPlanners, &aPlannersInUse);

        auto& globalAi = Game::GetInstance().GetGlobalAi();
        for (uint uiJobInstance = 1; uiJobInstance < kPlanningJobs.size(); ++uiJobInstance)
            globalAi.SubmitJob(kPlanningJobs[uiJobInstance], "AI Unit Planning");
        globalAi.RunJobs();
        kPlanningJobs[0].Execute(0);
        globalAi.WaitForJobs();
    }

    for (auto& planner : m_unitPlanners.edit()) planner.DoCombatSimulations();
    Game::Instance::Edit().DecrementGameStateLock();
    LogPlanningOutput();
}

} // namespace GameCore::AI::Planning
