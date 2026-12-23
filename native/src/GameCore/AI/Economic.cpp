#include "FAutoVariableAccess.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "FixedPointT.inl"
#include "Types/Vector.inl"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/AI/Economic.hpp"
#include "GameCore/AI/Control/Contract.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/AI/Control/UnitRequestContract.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/Governors.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/UnitProduction.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Barbarian/ClansManager.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Operations/Operation.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/MutuallyExclusiveBuilding.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Message/ISignal.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Messages/PlayerOperation.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Signals.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Commands/Upgrade.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

#include <algorithm>

// Linux XP2 RVA 0x20a4380
bool GameCore::AI::Economic::IsInitialized() const {
    return m_Initialized;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20a3c80
bool Economic::Initialize(GameCore::Player::Instance * player) {
    if (!m_Initialized) {
        m_player = player;
        InitArchive();
        if (GlobalAi::HasAiPersonality(player) && !player->IsBarbarian()) {
            const GameCore::LeaderTypes leader = GlobalAi::GetLeaderType(player);
            auto& savingListReader = Context::Globals::GetGame()->GetGlobalAi().GetSavingsHandler();
            if (leader != GameCore::LeaderTypes{-1}) {
                const auto* leaderDefinition = Definitions::GetLeaderDefinitions().At(
                    static_cast<unsigned>(leader));
                const char* leaderName = leaderDefinition->GetLeaderType();
                savingListReader.ExecuteLeaderQuery(m_savingWeights.edit(), leaderName,
                    player->GetCivilizationType(), player->GetHandicap());
            }
        }

        unsigned totalSavingWeight = 0;
        for (int weight : m_savingWeights.get())
            totalSavingWeight += static_cast<unsigned>(weight);
        m_totalSavingWeight = static_cast<int>(totalSavingWeight);
        m_savings.edit().assign(static_cast<unsigned>(m_savingWeights.get().size()), FixedPoint{0});
        std::fill(m_savings.edit().begin(), m_savings.edit().end(), 0);
        m_tradeManager.edit().Initialize(player, 0);
        m_currentBalance = 0;
        m_cityIncome = 0;
        m_religiousIncome = 0;
        m_diplomaticIncome = 0;
        m_percentageBonusesIncome = 0;
        m_cityExpenses = 0;
        m_turnsWithNegativeIncome = 0;
        m_yieldPriorityBoost.edit().assign(
            Definitions::GetYieldDefinitions().GetCount(), FixedPoint{0});
        if (!m_player->IsBarbarian()) InitializeSignals();
        m_Initialized = true;
    }
    return true;
}

// Linux XP2 RVA 0x20a4280
void Economic::InitializePostLoad() {
    for (auto& contract : m_managedContracts.edit()) contract.InitializePostLoad();
}

// Linux XP2 RVA 0x20a7470
bool Economic::ReceiveContract(GameCore::AI::Control::Handle & contract) {
    if (!contract->Validate(*this)) return false;
    m_managedContracts.edit().push_back(contract);
    contract->LogContract<Economic>(Context::Globals::GetLogging()->GetLogFile(0xcbf885acu), *this);
    return true;
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x20a3fe0
void Economic::InitializeSignals() {
    m_doneOffTurn = false;
    m_turnActivatedSignal = m_player->GetSignals().OnTurnActivate.Subscribe(
        Message::Slot(this, &Economic::DoTurnActivate));
    m_startTurnSignal = m_player->GetSignals().OnStartNewTurn.Subscribe(
        // Linux XP2 RVA 0x20a8440
        [this](const Control::ControlPriority&) {
            m_doneOffTurn = false;
            return true;
        });
    m_offTurnSignal = m_player->GetSignals().OnOffTurnProcessing.Subscribe(
        Message::Slot(this, &Economic::DoOffTurn));
    m_receivedContractSignal = m_player->GetSignals().OnReceivedNewContract.Subscribe(
        Message::Slot(this, &Economic::ReceiveContract));
    m_newUnitCallback = m_player->GetSignals().OnUnitCreated.Subscribe(
        // Linux XP2 RVA 0x20a8520
        [this](GameCore::Unit::Instance* unit) {
            m_tradeManager.edit().AddNewTradeUnit(unit);
        });
}

// Linux XP2 RVA 0x20a3b80
Economic::~Economic() = default;

// Linux XP2 RVA 0x20a42d0
void Economic::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    auto& handler = Context::Globals::GetGame()->GetGlobalAi().GetSavingsHandler();
    handler.ExecuteAgendaQuery(m_savingWeights.edit(), agenda, m_player->GetHandicap());
    unsigned total = 0;
    for (int weight : m_savingWeights.get()) total += static_cast<unsigned>(weight);
    m_totalSavingWeight = static_cast<int>(total);
}

// Linux XP2 RVA 0x20a5a60
GameCore::PlayerTypes Economic::GetOwner() const {
    return m_player->GetID();
}

// Linux XP2 RVA 0x20a3f70
void Economic::InitArchive() {
    m_syncArchive.SetID(m_player->IsParticipant()
        ? Player::ComponentID{m_player->GetID(), 0, Player::ComponentID::AI_ECONOMIC}.GetBits()
        : UINT32_MAX);
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x20a5a70
void Economic::UnlockNewTradeRoute(GameCore::RouteTypes route) {
    m_tradeManager.edit().UnlockNewRoute(route);
}

// Linux XP2 RVA 0x2127f70
GameCore::FixedPoint Economic::YieldBonus(GameCore::YieldTypes yield) const {
    return m_yieldPriorityBoost.get()[static_cast<int>(yield)];
}

// Linux XP2 RVA 0x20a5920
void Economic::Spend(GameCore::FixedPoint cost, SAVINGS_TYPE savings) {
    FixedPoint & savedForUnits = m_savings.edit()[static_cast<int>(savings)];
    FixedPoint & slushFund = m_savings.edit()[static_cast<int>(SAVINGS_TYPE::SLUSH_FUND)];
    slushFund -= cost - savedForUnits > FixedPoint(0)
        ? cost - savedForUnits
        : FixedPoint(0);
    savedForUnits = savedForUnits - cost > FixedPoint(0)
        ? savedForUnits - cost
        : FixedPoint(0);
    m_currentBalance = m_currentBalance.get() - cost;
}

// Linux XP2 RVA 0x20a5450
bool Economic::TryUpgradeUnit(GameCore::Unit::Instance * unit) {
    FixedPoint & savedForUnits = m_savings.edit()[static_cast<int>(SAVINGS_TYPE::PURCHASE_SAVING)];
    FixedPoint & slushFund = m_savings.edit()[static_cast<int>(SAVINGS_TYPE::SLUSH_FUND)];
    GameCore::Unit::Commands::Request request;
    request.eCommand = GameCore::Unit::Commands::Upgrade::GetCommandType();
    FixedPoint upgradeCost = GameCore::Unit::Upgrade::Manager::Get().GetUpgradeCost(unit);

    if (slushFund + savedForUnits >= upgradeCost) {
        slushFund -= upgradeCost - savedForUnits > FixedPoint(0)
            ? upgradeCost - savedForUnits
            : FixedPoint(0);
        savedForUnits = savedForUnits - upgradeCost > FixedPoint(0)
            ? savedForUnits - upgradeCost
            : FixedPoint(0);
        m_currentBalance = m_currentBalance.get() - upgradeCost;
        if (GameCore::Unit::Commands::Manager::Edit().CanStart(unit, request, false, nullptr)) {
            GameCore::Unit::Commands::Manager::Edit().Start(unit, request);
            return true;
        }
        return false;
    }

    if (!(m_currentBalance.get() > upgradeCost)) return false;
    for (FixedPoint & account : m_savings.edit()) {
        FixedPoint deduction = upgradeCost < account ? upgradeCost : account;
        upgradeCost -= deduction;
        account -= deduction;
        m_currentBalance = m_currentBalance.get() - deduction;
        if (upgradeCost <= FixedPoint(0)) break;
    }
    if (GameCore::Unit::Commands::Manager::Edit().CanStart(unit, request, false, nullptr)) {
        GameCore::Unit::Commands::Manager::Edit().Start(unit, request);
        return true;
    }
    return false;
}

} // namespace GameCore::AI
