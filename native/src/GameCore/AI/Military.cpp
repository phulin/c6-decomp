#include "FAutoVariableAccess.inl"
#include "GameCore/IndexList.inl"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Message/Signal.inl"
#include "GameCore/AI/Operation/TeamDefinition.hpp"
#include "GameCore/AI/Operation/TeamRequirement.hpp"
#include "GameCore/AI/Operation/OperationTeam.hpp"
#include "FixedPointT.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "Types/Vector.inl"
#include "FAutoVariableDestructor.inl"
#include "FAutoArchiveClassContainer.inl"
#include "RecycledIDContainer.inl"
#include "GameCore/AI/Military.hpp"
#include "FAutoArchive.hpp"
#include "FAutoArchiveHeader.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/MilitaryDefense.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/AI/Operation/OperationDef.hpp"
#include "GameCore/AI/Operation/OperationEvaluator.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Agenda.hpp"
#include "GameCore/Definition/AiScoutUse.hpp"
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Game/NameManager.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Player/Signals.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "Serialization/IStream.hpp"

// Linux XP2 RVA 0x206da10
bool GameCore::AI::Military::HasAnalyzedForces() const {
    return m_doneOffTurn;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x1fe2650
bool Military::CanConstructUnits() const {
    return m_allowUnitConstruction.get();
}

// Linux XP2 RVA 0x21143c0
::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >& Military::GetAllowedOperationTypes() {
    return m_allowedOperationTypes.edit();
}

// Linux XP2 RVA 0x208e930
bool Military::IsPreparingForWarWith(GameCore::PlayerTypes player) const {
    return m_prepareForWarWith.get()[static_cast<unsigned long>(player)];
}

// Linux XP2 RVA 0x210f9d0
::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> >& Military::GetScoutUses() {
    return m_scoutUsePreferences.edit().edit();
}

// Linux XP2 RVA 0x2c9ff00
void Military::AllowUnitConstruction(bool allow) {
    m_allowUnitConstruction = allow;
}

// Linux XP2 RVA 0x214c940
void Military::SetRival(GameCore::PlayerTypes rival) {
    if (rival == GameCore::PlayerTypes{-1}) return;
    m_playerRivals.edit()[static_cast<unsigned long>(rival)] = true;
}

// Linux XP2 RVA 0x214c710
void Military::PrepareForWarWith(GameCore::PlayerTypes player, bool prepare) {
    if (prepare && !m_prepareForWarWith.get().at(static_cast<unsigned long>(player)))
        Context::Globals::GetGame()->GetSignals().OnAiBeginWarPreparation.Dispatch(*m_player, player);
    m_prepareForWarWith.edit()[static_cast<unsigned long>(player)] = prepare;
}

// Linux XP2 RVA 0x214d200
bool Military::DestroyOperation(FAutoArchiveHeader& destroyArchive) {
    const GameCore::Player::ComponentID operationId{destroyArchive.GetID()};
    GameCore::Player::Instance& player = Context::Globals::GetPlayer(operationId.GetPlayer());
    GameCore::AI::Military& military = player.GetMilitaryAI();
    GameCore::AI::Operation::Operation* op =
        military.m_activeOperations.Find(operationId.GetID());
    if (!op) return false;
    military.m_activeOperations.Remove(operationId.GetID());
    return true;
}

// Linux XP2 RVA 0x214d170
FAutoArchive* Military::CreateOperation(FAutoArchiveHeader& archiveHeader,
                                        Serialization::IStream& archiveData) {
    const GameCore::Player::ComponentID operationId{archiveHeader.GetID()};
    GameCore::Player::Instance& player = Context::Globals::GetPlayer(operationId.GetPlayer());
    GameCore::AI::Military& military = player.GetMilitaryAI();
    GameCore::AI::Operation::Operation* op =
        military.m_activeOperations.AddAt(operationId.GetID());
    if (op) {
        op->GetAutoArchive().load(archiveData);
        op->InitializeTeamDefs();
        return &op->GetAutoArchive();
    }
    return nullptr;
}

// Linux XP2 RVA 0x21486f0
void Military::EndOperation(unsigned int id) {
    GameCore::AI::Operation::Operation* op = m_activeOperations.Find(id);
    if (op && op->GetControlId() == id) {
        const int opType = op->GetOpDef().OpType;
        if (opType >= 0) --m_currentOperationTypes.edit()[opType];
        m_activeOperations.Remove(id);
    }
}

// Linux XP2 RVA 0x2148540
void Military::EndOperationsAgainst(GameCore::PlayerTypes player) {
    for (auto& operation : m_activeOperations) {
        if (operation.IsActive() && operation.GetEnemyPlayer() == player)
            operation.Uninitialize();
    }
    m_prepareForWarWith.edit()[static_cast<unsigned long>(player)] = false;
}

// Linux XP2 RVA 0x2148600
void Military::EndNonwarOperations() {
    for (auto& operation : m_activeOperations) {
        if (!operation.IsActive()) continue;
        if (operation.GetEnemyPlayer() == GameCore::PlayerTypes{-1}) continue;
        if (operation.IsReady()) continue;
        if (m_player->GetDiplomacy().IsAtWarWith(operation.GetEnemyPlayer())) continue;
        if (static_cast<int>(operation.GetOpDef().Priority) > 3) continue;
        operation.Uninitialize();
    }
}

// Linux XP2 RVA 0x2148ff0
void Military::OnPlayerConnectionChanged(GameCore::PlayerTypes player) {
    if (m_player->GetID() != player) return;
    if (!m_player->IsHuman()) return;
    for (auto& operation : m_activeOperations) operation.Uninitialize();
    m_activeOperations.Clear();
}

// Linux XP2 RVA 0x1fe4a80
bool Military::IsOnWarFooting() const {
    return m_onWarFooting.get();
}

// Linux XP2 RVA 0x2148990
bool Military::NeedsMoreMilitary() const {
    if (!m_player) return false;
    const int own = m_regionalCombatStrength.get();
    return own + 20 < m_regionalEnemyStrength.get() || own + 60 < m_regionalOtherStrength.get();
}

// Linux XP2 RVA 0x21490f0
void Military::WarUpdateOps() {
    for (auto& operation : m_activeOperations) {
        if (!operation.IsActive()) continue;
        operation.UpdateEnemyInfo();
        operation.UpdateUnits(false, true);
    }
}

// Linux XP2 RVA 0x214c670
GameCore::AI::Operation::Operation * Military::GetOperationForTree(GameCore::IDType treeId) {
    if (treeId != UINT32_MAX)
        for (auto& operation : m_activeOperations)
            if (operation.GetTreeControlId() == treeId) return &operation;
    return nullptr;
}

// Linux XP2 RVA 0x21d6320
GameCore::TechTypes Military::GetDesiredTech() const {
    return m_mostDesiredTech.get();
}

// Linux XP2 RVA 0x208e970
const Military::OperationContainer& Military::GetAllOperations() const {
    return m_activeOperations;
}

// Linux XP2 RVA 0x206df40
int Military::GetRegionalStrengthOf(GameCore::PlayerTypes player) const {
    return m_regionalMilitaryStrength.get()[static_cast<size_t>(player)];
}

// Linux XP2 RVA 0x2127f10
GameCore::FixedPoint Military::PseudoYieldBonus(GameCore::PseudoYieldTypes yield) const {
    return m_pseudoYieldPreferences.get()[static_cast<size_t>(yield)];
}

// Linux XP2 RVA 0x2148450
GameCore::AI::Operation::Operation* Military::EditOperation(GameCore::IDType id) {
    GameCore::AI::Operation::Operation* op = m_activeOperations.Find(id);
    if (op && op->GetControlId() != id) return nullptr;
    return op;
}

// Linux XP2 RVA 0x2148410
const GameCore::AI::Operation::Operation* Military::GetOperation(GameCore::IDType id) const {
    const GameCore::AI::Operation::Operation* op = m_activeOperations.Find(id);
    if (op && op->GetControlId() != id) return nullptr;
    return op;
}

// Linux XP2 RVA 0x2148490
bool Military::IsActivelyTargeting(const GameCore::PlotCoord& location) const {
    for (const auto& op : m_activeOperations) {
        if (op.IsActive() && op.GetTargetPoint() == location) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2148880
GameCore::FixedPoint Military::GetUnitPreference(GameCore::UnitPromotionClassTypes unitClass) const {
    GameCore::FixedPoint unitPreference(1);
    if (unitClass != static_cast<GameCore::UnitPromotionClassTypes>(-1) &&
        m_defaultUnitPreferences.get().size() > static_cast<unsigned int>(unitClass)) {
        if (m_defaultUnitPreferences.get().at(static_cast<unsigned int>(unitClass)) ==
            GameCore::FixedPoint(0)) return GameCore::FixedPoint(0);
        unitPreference = m_defaultUnitPreferences.get().at(static_cast<unsigned int>(unitClass)) +
            m_modifiedUnitPreferences.get().at(static_cast<unsigned int>(unitClass));
    }
    const GameCore::FixedPoint minimum(0.1f);
    return unitPreference < minimum ? minimum : unitPreference;
}

// Linux XP2 RVA 0x2148770
GameCore::FixedPoint Military::GetOperationAdvantage(
    GameCore::FixedPoint multiplier, const GameCore::Player::Instance* enemy,
    GameCore::FixedPoint enemyStrength) const {
    const int MAGIC_VALUE_NEGATIVE_STRENGTH = -5;
    if (multiplier <= GameCore::FixedPoint(MAGIC_VALUE_NEGATIVE_STRENGTH))
        return -enemyStrength;

    GameCore::FixedPoint highestMilitaryStrength(
        m_player->GetStats().GetMaxMeleeStrengthTrained());
    GameCore::FixedPoint highestEnemyStrength = enemy
        ? GameCore::FixedPoint(enemy->GetStats().GetMaxMeleeStrengthTrained())
        : highestMilitaryStrength;
    const GameCore::FixedPoint& highestStrength =
        highestEnemyStrength < highestMilitaryStrength ? highestEnemyStrength : highestMilitaryStrength;
    GameCore::FixedPoint baseStrength(highestStrength);
    const GameCore::FixedPoint zero(0);
    (void)(multiplier > zero);
    return multiplier * baseStrength;
}

// Linux XP2 RVA 0x2147a50
GameCore::AI::Operation::Operation* Military::StartMilitaryOperation(
    unsigned int opHash, GameCore::PlotCoord target, bool allowInvalidStart) {
    if (m_player->IsHuman()) return nullptr;

    const int numCurrentWars = m_player->GetDiplomacy().NumMajorCivWars();
    const GameCore::Map::Plot::Instance* targetPlot = Context::Globals::GetMap()->GetPlot(target);
    const GameCore::PlayerTypes presumedEnemy = targetPlot
        ? targetPlot->GetOwner()
        : GameCore::PlayerTypes{-1};

    for (auto& opEval : m_opEvaluators) {
        GameCore::AI::Operation::Operation* runningOperation =
            m_activeOperations.Find(opEval.GetRunningOperation());
        if (!runningOperation && opEval.GetRunningOperation() != UINT32_MAX) continue;
        if (!opEval.GetOp()) continue;
        if (static_cast<unsigned int>(opEval.GetOp()->NameHash) != opHash) continue;
        if (opEval.GetEnemy() == GameCore::PlayerTypes{-1}) {
            if (runningOperation) continue;
        } else {
            if (opEval.GetEnemy() != presumedEnemy) continue;
            if (runningOperation) continue;
        }
        if (!allowInvalidStart && !opEval.IsValid()) continue;

        const int opType = opEval.GetOp()->OpType;
        if (opType >= 0 && m_currentOperationTypes.get()[opType] >=
                m_allowedOperationTypes.get()[opType] +
                    numCurrentWars * m_perWarOperationTypes.get()[opType]) return nullptr;

        GameCore::AI::Operation::Operation* newOp = nullptr;
        const unsigned int id = m_activeOperations.Add(&newOp);
        if (!newOp || !newOp->Initialize(m_player, id, *opEval.GetOp(),
                GameCore::PlayerTypes{-1}, target.IsValid() ? target : opEval.GetTarget(),
                opEval.GetRally())) {
            m_activeOperations.Remove(id);
            return nullptr;
        }

        if (opType >= 0) ++m_currentOperationTypes.edit()[static_cast<unsigned long>(opType)];
        if (allowInvalidStart && !newOp->GetTargetPoint().IsValid()) {
            GameCore::AI::Operation::Operation& operation = *newOp;
            opEval.SetBackupTargetSearch(operation.GetTargetPoint(), operation.GetCombatStrength(), &operation);
            opEval.Execute(0);
            operation.SetBackupTarget(opEval);
            operation.SwitchToBackupTarget();
        }
        return newOp;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2147d40
GameCore::AI::Operation::Operation* Military::StartMilitaryOperation(
    const GameCore::AI::Operation::OperationDef& op, GameCore::PlayerTypes enemy,
    const GameCore::PlotCoord& target, const GameCore::PlotCoord& rally) {
    if (m_player->IsHuman()) return nullptr;

    const int numCurrentWars = m_player->GetDiplomacy().NumMajorCivWars();
    if (op.OpType >= 0 && m_currentOperationTypes.get()[op.OpType] >=
            m_allowedOperationTypes.get()[op.OpType] +
                numCurrentWars * m_perWarOperationTypes.get()[op.OpType]) return nullptr;

    GameCore::AI::Operation::Operation* newOp = nullptr;
    const unsigned int id = m_activeOperations.Add(&newOp);
    if (newOp) {
        newOp->Initialize(m_player, id, op, enemy, target, rally);
        if (op.OpType >= 0) ++m_currentOperationTypes.edit()[op.OpType];
    }
    return newOp;
}

// Linux XP2 RVA 0x2148300
bool Military::HasActiveOperationAgainst(GameCore::PlayerTypes player, bool mustBeReady,
                                         GameCore::PlotCoord location, int range) const {
    for (const auto& op : m_activeOperations) {
        if (op.IsActive() && op.GetEnemyPlayer() == player && (!mustBeReady || op.IsReady())) {
            if (!location.IsValid()) return true;
            if (Context::Globals::GetMap()->GetPlotDistance(location, op.GetTargetPoint()) <= range)
                return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x214c780
bool Military::HasOperationAgainst(GameCore::PlayerTypes player, bool mustBeReady,
                                   int unitRange,
                                   GameCore::AI::Operation::OPERATION_POINTS position) const {
    const GameCore::Map::Instance* const map = Context::Globals::GetMap();
    for (const auto& op : GetAllOperations()) {
        if (!op.IsActive() || op.GetEnemyPlayer() != player) continue;
        if (mustBeReady && (!op.IsReady() || !op.IsWarReady())) continue;
        if (position == -1) return true;
        for (const auto& team : op) {
            const GameCore::PlotCoord desiredLocation(team.GetOpPosition(position));
            for (const unsigned int& unitId : team) {
                GameCore::Unit::Instance* const unit = m_player->GetUnits().Find(unitId);
                if (!unit || unit->IsDelayedDeath()) continue;
                if (map->GetPlotDistance(desiredLocation, unit->GetLocation()) <= unitRange)
                    return true;
            }
        }
        return false;
    }
    return false;
}

// Linux XP2 RVA 0x2147540
Military::~Military() = default;

// Linux XP2 RVA 0x2147700
void Military::Initialize(GameCore::Player::Instance* player) {
    m_player = player;
    InitArchive();
    InitializeLists(m_player);
    m_activeOperations.Clear();
    m_opEvaluators.clear();
    m_regionalMilitaryStrength.edit().assign(64, 0);
    m_turnsCitiesTaken.edit().clear();
    m_regionalCombatStrength = 0;
    m_regionalEnemyStrength = 0;
    m_regionalOtherStrength = 0;
    m_onWarFooting = false;
    m_genericUnitPreference = FixedPoint{0};
    m_desiredNumExplorers = 0;
    m_desiredNumNavalExplorers = m_player->IsMajor();
    m_currentExplorers = 0;
    m_currentNavalExplorers = 0;
    m_allowUnitConstruction = true;
    m_mostDesiredTech = GameCore::TechTypes{-1};
}

// Linux XP2 RVA 0x2145be0
void Military::InitializeLists(const GameCore::Player::Instance* player) {
    m_doneOffTurn = false;
    if (GlobalAi::HasAiPersonality(player)) {
        const GameCore::LeaderTypes type = GlobalAi::GetLeaderType(player);
        auto& globalAi = Context::Globals::GetGame()->GetGlobalAi();
        const char* operationsList = "Default_List";
        if (type != GameCore::LeaderTypes{-1}) {
            const GameCore::Definition::Leader* leader =
                Definitions::GetLeaderDefinitions().At(static_cast<unsigned int>(type));
            const char* leaderName = leader->GetLeaderType();
            globalAi.GetOperationsHandler().ExecuteLeaderQuery(
                m_allowedOperationTypes.edit(), leaderName,
                player->GetCivilizationType(), player->GetHandicap());
            globalAi.GetPerWarOperationsHandler().ExecuteLeaderQuery(
                m_perWarOperationTypes.edit(), leaderName,
                player->GetCivilizationType(), player->GetHandicap());
            globalAi.GetUnitPreferenceHandler().ExecuteLeaderQuery(
                m_defaultUnitPreferences.edit(), leaderName,
                player->GetCivilizationType(), player->GetHandicap());
            globalAi.GetScoutUseHandler().ExecuteLeaderQuery(
                m_scoutUsePreferences.edit().edit(), leaderName,
                player->GetCivilizationType(), player->GetHandicap());

            while (leader && !leader->GetOperationList()) {
                leader = leader->GetInheritLeaderReference();
            }
            if (leader) operationsList = leader->GetOperationList();
        } else {
            m_allowedOperationTypes.edit().assign(
                Definitions::GetAiOperationTypeDefinitions().GetCount(), 0);
            m_perWarOperationTypes.edit().assign(
                Definitions::GetAiOperationTypeDefinitions().GetCount(), 0);
            m_defaultUnitPreferences.edit().assign(
                Definitions::GetUnitPromotionClassDefinitions().GetCount(), FixedPoint{0});
            m_scoutUsePreferences.edit().Reset(FixedPoint{0});
        }

        Operation::Operation::InitializeDefinitionList(operationsList, m_allowedOperations);
        m_currentOperationTypes.edit().assign(m_allowedOperationTypes.get().size(), 0);
        m_modifiedUnitPreferences.edit().assign(
            m_defaultUnitPreferences.get().size(), FixedPoint{0});
        m_pseudoYieldPreferences.edit().assign(
            Definitions::GetPseudoYieldDefinitions().GetCount(), FixedPoint{0});
        m_playerRivals.edit().assign(64, false);
        m_prepareForWarWith.edit().assign(64, false);
        m_levyMilitaryCost.edit().assign(64, FixedPoint{0});
        m_levyMilitaryValue.edit().assign(64, FixedPoint{0});
    }

    m_turnActivateSignal = m_player->GetSignals().OnTurnActivate.Subscribe(
        Message::Slot(this, &Military::DoTurnActivate));
    m_startNewTurnSignal = m_player->GetSignals().OnStartNewTurn.Subscribe(
        // Linux XP2 RVA 0x214d580
        [this](const GameCore::AI::Control::ControlPriority&) {
            m_doneOffTurn = false;
            return true;
        });
    m_offturnProcessingSignal = m_player->GetSignals().OnOffTurnProcessing.Subscribe(
        Message::Slot(this, &Military::UpdateOffTurn));

    m_playerDiedSignal = Context::Globals::GetGame()->GetSignals().OnPlayerDestroyed.Subscribe(
        // Linux XP2 RVA 0x214d660
        [this](const GameCore::Player::Instance* player) {
            EndOperationsAgainst(player->GetID());
        });
    m_cityConqueredSignal = Context::Globals::GetGame()->GetSignals().OnCityConquered.Subscribe(
        Message::Slot(this, &Military::OnCityConquered));
    m_connectionSignal = Context::Globals::GetGame()->GetSignals().OnPlayerConnected.Subscribe(
        Message::Slot(this, &Military::OnPlayerConnectionChanged));
    m_disconnectionSignal = Context::Globals::GetGame()->GetSignals().OnPlayerDisconnected.Subscribe(
        Message::Slot(this, &Military::OnPlayerConnectionChanged));
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x2702c10
const ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> > & GameCore::AI::Military::GetLevyCosts() const { return m_levyMilitaryCost.get(); }

// Linux XP2 RVA 0x2702c20
const ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> > & GameCore::AI::Military::GetLevyValues() const { return m_levyMilitaryValue.get(); }

namespace GameCore::AI {

// Linux XP2 RVA 0x214d2b0
void Military::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    auto& ai = Context::Globals::GetGame()->GetGlobalAi();
    ai.GetOperationsHandler().ExecuteAgendaQuery(m_allowedOperationTypes.edit(), agenda, m_player->GetHandicap());
    ai.GetPerWarOperationsHandler().ExecuteAgendaQuery(m_perWarOperationTypes.edit(), agenda, m_player->GetHandicap());
    ai.GetUnitPreferenceHandler().ExecuteAgendaQuery(m_defaultUnitPreferences.edit(), agenda, m_player->GetHandicap());
    ai.GetScoutUseHandler().ExecuteAgendaQuery(m_scoutUsePreferences.edit().edit(), agenda, m_player->GetHandicap());
    if (agenda == AgendaTypes{-1}) return;
    const auto* row = Definitions::GetAgendaDefinitions().At(static_cast<unsigned>(agenda));
    (void)row->GetAgendaType();
    if (const char* list = row->GetOperationList())
        Operation::Operation::ModifyDefinitionList(list, m_allowedOperations);
}

// Linux XP2 RVA 0x2146360
void Military::InitArchive() {
    m_syncArchive.SetID(m_player->IsParticipant()
        ? Player::ComponentID{m_player->GetID(), 0, Player::ComponentID::AI_MILITARY}.GetBits()
        : UINT32_MAX);
    m_syncArchive.getHeader().SetPriority(4);
    Context::Globals::GetLogging()->SetLogFileName(
        0xad8594ccu, L"AI_Military.csv", 0,
        "Game Turn, Player, Regional Strength, Enemy Strength, Other Strength, Current Explorers, Desired Explorers, Fav Tech, Combat Desire");
    Context::Globals::GetLogging()->SetTypeEnabled(
        0xad8594ccu, Context::Globals::GetLogging()->IsEnabled(0x10b39140u));
    Context::Globals::GetLogging()->SetLogFileName(
        0x54e4b54bu, L"AI_Operation_Eval.csv", 0,
        "Game Turn, Player, Enemy, Operation Name, Value");
    Context::Globals::GetLogging()->SetTypeEnabled(
        0x54e4b54bu, Context::Globals::GetLogging()->IsEnabled(0x54e4b54bu));
}

// Linux XP2 RVA 0x21490a0
void Military::OnCityConquered(GameCore::PlayerTypes previousOwner, const GameCore::City::Instance *) {
    if (previousOwner == m_player->GetID())
        m_turnsCitiesTaken.edit().push_back(Context::Globals::GetGame()->GetCurrentGameTurn());
}

} // namespace GameCore::AI
