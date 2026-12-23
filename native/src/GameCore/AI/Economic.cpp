#include "FAutoVariableAccess.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoArchiveClassContainer.inl"
#include "FAutoVariableDestructor.inl"
#include "AutoVariable/Functions.hpp"
#include "FixedPointT.inl"
#include "Serialization/Array.inl"
#include "Serialization/FieldStreams.inl"
#include "Types/Vector.inl"
#include "Data/TypedVariantVectorMap.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/AI/Economic.hpp"
#include "GameCore/AI/Control/Contract.inl"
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
#include "GameCore/Barbarian/Instance.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "GameCore/City/Commands/Purchase.hpp"
#include "GameCore/City/Commands/Request.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Operations/Operation.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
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
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/GreatPeoplePoints.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Operations/Manager.hpp"
#include "GameCore/Player/Operations/Request.hpp"
#include "GameCore/Player/Operations/Types/TypeHash.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Signals.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/GreatPerson.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Commands/Delete.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Commands/Upgrade.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

#include <algorithm>

namespace GameCore { extern YieldTypes YIELD_GOLD; }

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

// Linux XP2 RVA 0x20a7440
GameCore::AI::OffTurnProcessingStatus Economic::DoOffTurn(
    GameCore::AI::ShouldContinueFunction shouldContinue) {
    if (m_doneOffTurn) return OffTurnProcessingStatus::NOT_PROCESSED;
    m_doneOffTurn = true;
    AnalyzeIncome();
    return shouldContinue();
}

// Linux XP2 RVA 0x20a5850
bool Economic::CanAfford(GameCore::FixedPoint cost, SAVINGS_TYPE savings,
                         GameCore::FixedPoint maxSlushFundPercentage) const {
    const FixedPoint & savingsAccount = m_savings.get()[static_cast<int>(savings)];
    const FixedPoint minimum = (FixedPoint{1} - maxSlushFundPercentage) * cost;
    if (savingsAccount >= minimum) {
        return m_savings.get()[static_cast<int>(savings)] +
               m_savings.get()[static_cast<int>(SAVINGS_TYPE::SLUSH_FUND)] >= cost;
    }
    return false;
}

// Linux XP2 RVA 0x20a5770
bool Economic::CanPurchasePlot(const GameCore::PlotCoord & location) const {
    if (!location.IsValid()) return false;
    for (const GameCore::City::Instance & city : m_player->GetCities().GetList()) {
        if (city.GetGold().GetPlotPurchaseCost(location, false) > 0) return true;
    }
    return false;
}

// Linux XP2 RVA 0x20a4390
void Economic::Uninitialize() {
    if (!m_Initialized) return;
    m_Initialized = false;
    m_syncArchive.SetID(UINT32_MAX);
    m_managedContracts.edit().clear();
    if (m_player) {
        m_player->GetSignals().OnTurnActivate.Unsubscribe(m_turnActivatedSignal);
        m_player->GetSignals().OnStartNewTurn.Unsubscribe(m_startTurnSignal);
        m_player->GetSignals().OnOffTurnProcessing.Unsubscribe(m_offTurnSignal);
        m_player->GetSignals().OnReceivedNewContract.Unsubscribe(m_receivedContractSignal);
        m_player->GetSignals().OnUnitCreated.Unsubscribe(m_newUnitCallback);
    }
    m_savingWeights.edit().clear();
    m_yieldPriorityBoost.edit().clear();
    m_tradeManager.edit().Uninitialize();
}

// Linux XP2 RVA 0x20a3110
void Economic::Write(Serialization::OStream & stream) const {
    unsigned version = 4;
    stream << version;
    GameCore::PlayerTypes owner = m_player->GetID();
    stream << owner;
    stream << m_currentBalance;
    stream << m_cityIncome;
    stream << m_religiousIncome;
    stream << m_diplomaticIncome;
    stream << m_percentageBonusesIncome;
    stream << m_cityExpenses;
    stream << m_turnsWithNegativeIncome;
    stream << m_totalSavingWeight;
    stream << m_savingWeights;
    stream << m_savings;
    Serialization::WriteIndexHashArray(stream, m_yieldPriorityBoost.get().data(),
                                       GameCore::Definitions::GetYieldDefinitions());
    stream << m_managedContracts;
    stream << m_tradeManager;
}

// Linux XP2 RVA 0x20a3260
void Economic::Read(Serialization::IStream & stream) {
    unsigned version;
    int owner;
    stream >> version;
    stream >> owner;
    stream >> m_currentBalance;
    stream >> m_cityIncome;
    Serialization::ReadVersioned(stream, m_religiousIncome.edit(), static_cast<int>(version),
                                 2, FixedPoint{0});
    Serialization::ReadVersioned(stream, m_diplomaticIncome.edit(), static_cast<int>(version),
                                 2, FixedPoint{0});
    Serialization::ReadVersioned(stream, m_percentageBonusesIncome.edit(), static_cast<int>(version),
                                 3, FixedPoint{0});
    stream >> m_cityExpenses;
    m_player = &Context::Globals::GetPlayer(static_cast<GameCore::PlayerTypes>(owner));
    if (!m_player->IsBarbarian()) InitializeSignals();
    InitArchive();
    stream >> m_turnsWithNegativeIncome;
    stream >> m_totalSavingWeight;
    stream >> m_savingWeights;
    stream >> m_savings;
    m_yieldPriorityBoost.edit().assign(
        GameCore::Definitions::GetYieldDefinitions().GetCount(), FixedPoint{0});
    Serialization::ReadIndexHashArrayVersioned(
        stream, m_yieldPriorityBoost.edit().data(), GameCore::Definitions::GetYieldDefinitions(),
        static_cast<int>(version), 4, FixedPoint{0});
    stream >> m_managedContracts;
    stream >> m_tradeManager;
    m_Initialized = true;
}

// Linux XP2 RVA 0x20a44b0
void Economic::AnalyzeIncome() {
    m_cityIncome = FixedPoint{0};
    m_religiousIncome = FixedPoint{0};
    m_diplomaticIncome = FixedPoint{0};
    m_percentageBonusesIncome = FixedPoint{0};
    m_cityExpenses = m_player->GetTreasury().GetTotalMaintenance();

    const GameCore::Player::Cities & cities = m_player->GetCities();
    for (auto it = cities.Begin(); it != cities.End(); ++it) {
        const GameCore::City::Instance & kCity = *it;
        m_cityIncome = m_cityIncome.get() + kCity.GetYield(GameCore::YIELD_GOLD);
    }

    m_religiousIncome = m_player->GetReligion().GetYieldFromBeliefs(GameCore::YIELD_GOLD);
    m_diplomaticIncome = m_player->GetInfluence().GetYieldFromGivenTokens(GameCore::YIELD_GOLD) +
                         m_player->GetInfluence().GetYieldFromTributaries(GameCore::YIELD_GOLD);

    FixedPoint unmodifiedIncome =
        m_cityIncome.get() + m_religiousIncome.get() + m_diplomaticIncome.get();
    FixedPoint percentBonusModifier =
        m_player->GetInfluence().GetYieldModifierFromTributaries(GameCore::YIELD_GOLD);
    percentBonusModifier += m_player->GetGreatPeoplePoints().GetYieldModifierFromEarnedGreatPeople(
        GameCore::YIELD_GOLD);
    m_percentageBonusesIncome = unmodifiedIncome * percentBonusModifier / FixedPoint{100};
}

// Linux XP2 RVA 0x20a47a0
bool Economic::TryPurchasePlot(const GameCore::PlotCoord & location) {
    FixedPoint & savedForPlots = m_savings.edit()[static_cast<int>(SAVINGS_TYPE::EXPANSION_SAVING)];
    FixedPoint & slushFund = m_savings.edit()[static_cast<int>(SAVINGS_TYPE::SLUSH_FUND)];
    FixedPoint oneQuarter{0.25f};

    GameCore::City::Instance * bestPurchaseCity = nullptr;
    int bestPurchasePrice = -1;
    for (GameCore::City::Instance & city : m_player->EditCities()) {
        const int price = city.GetGold().GetPlotPurchaseCost(location, false);
        if (price > 0 && (bestPurchaseCity == nullptr || price < bestPurchasePrice)) {
            bestPurchasePrice = price;
            bestPurchaseCity = &city;
        }
    }

    if (bestPurchaseCity != nullptr) {
        if (savedForPlots >= oneQuarter * FixedPoint{bestPurchasePrice}) {
            if ((savedForPlots + slushFund).AsInt() >= bestPurchasePrice) {
                GameCore::City::Commands::Request purchaseRequest;
                if (GameCore::City::Commands::Purchase::MakeRequest(location, &purchaseRequest)) {
                    if (GameCore::City::Commands::Manager::Edit().CanStart(
                            bestPurchaseCity, nullptr, purchaseRequest, false, nullptr)) {
                        GameCore::City::Commands::Manager::Edit().Start(
                            bestPurchaseCity, nullptr, purchaseRequest);

                        const FixedPoint cost{bestPurchasePrice};
                        slushFund -= cost - savedForPlots > FixedPoint{0}
                            ? cost - savedForPlots
                            : FixedPoint{0};
                        savedForPlots = savedForPlots - cost > FixedPoint{0}
                            ? savedForPlots - cost
                            : FixedPoint{0};
                        m_currentBalance = m_currentBalance.get() - cost;
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x20a69f0
void Economic::PurchasePlots() {
    FixedPoint & savedForPlots = m_savings.edit()[static_cast<int>(SAVINGS_TYPE::EXPANSION_SAVING)];
    FixedPoint & slushFund = m_savings.edit()[static_cast<int>(SAVINGS_TYPE::SLUSH_FUND)];
    FixedPoint oneHalf{0.5f};

    GameCore::Player::Cities & kPlayerCities = m_player->EditCities();
    for (auto it = kPlayerCities.Begin(); it != kPlayerCities.End(); ++it) {
        const GameCore::PlotCoord & plotToBuy = it->GetCityBuildAI().GetBestPlotToBuy();
        if (plotToBuy.IsValid()) {
            const FixedPoint cost{it->GetGold().GetPlotPurchaseCost(plotToBuy, false)};
            if (cost >= FixedPoint{0}) {
                if (savedForPlots + slushFund > cost) {
                    if (savedForPlots > oneHalf * cost) {
                        GameCore::City::Commands::Request purchaseRequest;
                        if (GameCore::City::Commands::Purchase::MakeRequest(
                                plotToBuy, &purchaseRequest)) {
                            if (GameCore::City::Commands::Manager::Edit().CanStart(
                                    &*it, nullptr, purchaseRequest, false, nullptr)) {
                                GameCore::City::Commands::Manager::Edit().Start(
                                    &*it, nullptr, purchaseRequest);
                                slushFund -= cost - savedForPlots > FixedPoint{0}
                                    ? cost - savedForPlots
                                    : FixedPoint{0};
                                savedForPlots = savedForPlots - cost > FixedPoint{0}
                                    ? savedForPlots - cost
                                    : FixedPoint{0};
                                m_currentBalance = m_currentBalance.get() - cost;
                            }
                        }
                    }
                }
            }
        }
    }
}

// Linux XP2 RVA 0x20a6d80
void Economic::PayOffTribes() {
    bool hasCityUnderThreat = false;
    for (const GameCore::City::Instance & city : m_player->GetCities()) {
        if (city.GetCityBuildAI().IsUnderThreat()) {
            hasCityUnderThreat = true;
            break;
        }
    }
    if (!hasCityUnderThreat) return;

    const GameCore::Map::Instance * const map = Context::Globals::GetMap();
    const GameCore::Barbarian::Manager & barbManager = GameCore::Barbarian::Manager::Get();
    const GameCore::Barbarian::Instance * const attackingTribe =
        barbManager.GetAttackingTribe(m_player->GetID());
    if (attackingTribe) {
        const int tribePlotIndex = map->GetPlotIndex(attackingTribe->GetCampLocation());
        GameCore::Player::Operations::Request bribeRequest;
        GameCore::Player::Operations::ParameterMap tribeData;
        tribeData.SetVariant(0xd893a64u, tribePlotIndex);
        GameCore::Player::Operations::Manager::MakeRequest(
            m_player->GetID(), GameCore::Player::Operations::Types::BRIBE_CLAN,
            tribeData, &bribeRequest);
        if (GameCore::Player::Operations::Manager::CanStart(
                m_player->GetID(), bribeRequest, false, nullptr)) {
            GameCore::Messages::PlayerOperation bribeOp(m_player->GetID(), bribeRequest);
            bribeOp.Execute();
            return;
        }
    }

    const GameCore::Barbarian::Instance * const raidingTribe =
        barbManager.GetRaidingTribe(m_player->GetID());
    if (raidingTribe) {
        const int tribePlotIndex = map->GetPlotIndex(raidingTribe->GetCampLocation());
        GameCore::Player::Operations::Request bribeRequest;
        GameCore::Player::Operations::ParameterMap tribeData;
        tribeData.SetVariant(0xd893a64u, tribePlotIndex);
        GameCore::Player::Operations::Manager::MakeRequest(
            m_player->GetID(), GameCore::Player::Operations::Types::BRIBE_CLAN,
            tribeData, &bribeRequest);
        if (GameCore::Player::Operations::Manager::CanStart(
                m_player->GetID(), bribeRequest, false, nullptr)) {
            GameCore::Messages::PlayerOperation bribeOp(m_player->GetID(), bribeRequest);
            bribeOp.Execute();
        }
    }
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x20a5a90
void Economic::DoTurnActivate(GameCore::AI::Control::ControlPriority priority,
                              bool firstActivation) {
    if (priority != m_priority.get()) return;
    if (m_player->IsBarbarian()) return;
    if (m_player->IsFreeCities()) return;
    if (!firstActivation) return;

    FixedPoint netIncome = m_player->GetTreasury().GetGoldBalance() - m_currentBalance.get();
    FixedPoint grossIncome = m_player->GetTreasury().GetLastIncome();

    if (netIncome < FixedPoint{0}) {
        m_turnsWithNegativeIncome = m_turnsWithNegativeIncome.get() + 1;
    } else {
        m_turnsWithNegativeIncome = 0;
    }

    FixedPoint amountSaved{0};
    for (int i = 0; i < 4; ++i) {
        FixedPoint ratio{static_cast<float>(m_savingWeights.get()[i]) /
                         static_cast<float>(m_totalSavingWeight.get())};
        m_savings.edit()[i] += ratio * netIncome;
        amountSaved += ratio * netIncome;
        if (m_savings.get()[i] < FixedPoint{0}) {
            amountSaved -= m_savings.get()[i];
            m_savings.edit()[i] = 0;
        }
    }

    m_yieldPriorityBoost.edit()[static_cast<int>(GameCore::YIELD_GOLD)] = 0;
    if (grossIncome < FixedPoint{0}) {
        m_yieldPriorityBoost.edit()[static_cast<int>(GameCore::YIELD_GOLD)] =
            netIncome * FixedPoint{0.1f};
    }

    const int MAX_SAVINGS_FOR_PLOTS = 150;
    if (m_savings.get()[static_cast<int>(SAVINGS_TYPE::EXPANSION_SAVING)] >
        FixedPoint{MAX_SAVINGS_FOR_PLOTS}) {
        FixedPoint excess =
            m_savings.get()[static_cast<int>(SAVINGS_TYPE::EXPANSION_SAVING)] -
            FixedPoint{MAX_SAVINGS_FOR_PLOTS};
        m_savings.edit()[static_cast<int>(SAVINGS_TYPE::SLUSH_FUND)] += excess;
        m_savings.edit()[static_cast<int>(SAVINGS_TYPE::EXPANSION_SAVING)] =
            MAX_SAVINGS_FOR_PLOTS;
    }

    const GameCore::Game::GreatPeople & greatPeople = GameCore::Game::GreatPeople::Get();
    bool greatPeopleLeft = false;
    const GameCore::Definition::DefinitionCollectionWithTypeIndex<
        GameCore::Definition::GreatPersonClass> & greatPeopleClasses =
            GameCore::Definitions::GetGreatPersonClassDefinitions();
    for (auto classIt = greatPeopleClasses.begin(); classIt != greatPeopleClasses.end(); ++classIt) {
        const GameCore::Definition::GreatPersonClass * greatPersonClass = *classIt;
        const GameCore::GreatPersonClassTypes greatPersonClassType =
            static_cast<GameCore::GreatPersonClassTypes>(greatPersonClass->GetCollectionIndex());
        if (greatPeople.IsClassAvailable(greatPersonClassType)) {
            greatPeopleLeft = true;
            break;
        }
    }
    if (!greatPeopleLeft) {
        m_savings.edit()[static_cast<int>(SAVINGS_TYPE::SLUSH_FUND)] +=
            m_savings.get()[static_cast<int>(SAVINGS_TYPE::GREAT_PERSON_SAVING)];
        m_savings.edit()[static_cast<int>(SAVINGS_TYPE::GREAT_PERSON_SAVING)] = 0;
    }

    FixedPoint excess = netIncome - amountSaved;
    m_savings.edit()[static_cast<int>(SAVINGS_TYPE::SLUSH_FUND)] += excess;
    if (m_savings.get()[static_cast<int>(SAVINGS_TYPE::SLUSH_FUND)] < FixedPoint{0}) {
        if (m_player->GetTreasury().GetGoldBalance() <= 0) {
            for (FixedPoint & account : m_savings.edit()) account = 0;
        } else {
            excess = -m_savings.get()[static_cast<int>(SAVINGS_TYPE::SLUSH_FUND)];
            m_savings.edit()[static_cast<int>(SAVINGS_TYPE::SLUSH_FUND)] = 0;
            for (FixedPoint & account : m_savings.edit()) {
                FixedPoint deduction = excess < account ? excess : account;
                account -= deduction;
                excess -= deduction;
            }
        }
    }

    FixedPoint totalSaved{0};
    for (int i = 0; i < 4; ++i) totalSaved += m_savings.get()[i];
    m_currentBalance = m_player->GetTreasury().GetGoldBalance();

    auto & contracts = m_managedContracts.edit();
    auto newEnd = std::remove_if(contracts.begin(), contracts.end(), [this](const Control::Handle & contract) {
        if (contract == nullptr) return true;
        if (contract->GetProgress() != Control::Contract::ContractProgress::CP_ACCEPTED) return true;
        return !contract->Validate(*this);
    });
    contracts.erase(newEnd, contracts.end());
    std::stable_sort(contracts.begin(), contracts.end(), [](const Control::Handle & left,
                                                            const Control::Handle & right) {
        return left->GetPriority() > right->GetPriority();
    });

    if (!m_player->IsHuman()) {
        for (Control::Handle & contract : contracts) {
            if (contract != nullptr && contract->Validate(*this)) contract->Execute(*this);
        }
    }

    PurchaseGreatPeople();
    PurchasePlots();
    PayOffTribes();

    if (netIncome < FixedPoint{0}) {
        FixedPoint unitMaintenanceNeeded{0};
        FixedPoint minimumGoldBalance = netIncome * FixedPoint{-3};
        if (FixedPoint{m_player->GetTreasury().GetGoldBalance()} < minimumGoldBalance) {
            unitMaintenanceNeeded = netIncome * FixedPoint{-1};
        } else if (m_turnsWithNegativeIncome.get() >= 11) {
            FixedPoint one{1};
            FixedPoint scaledIncome = netIncome * FixedPoint{-20};
            FixedPoint scaledMaintenance =
                scaledIncome / FixedPoint{m_player->GetTreasury().GetGoldBalance()};
            unitMaintenanceNeeded = one < scaledMaintenance ? scaledMaintenance : one;
        }
        DestroyUnitsForMaintenance(unitMaintenanceNeeded);
        m_turnsWithNegativeIncome = 0;
    }

    m_tradeManager.edit().ManageTradeRoutes(this);
}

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


namespace GameCore::AI {

// Linux XP2 RVA 0x20a34b0
Economic::Economic()
    : m_syncArchive(*this, "AI::Economic", AutoVariable::GetSyncManager()),
      m_Initialized(false),
      m_player(nullptr),
      m_priority("m_priority", m_syncArchive, Control::ControlPriority{3}, false),
      m_doneOffTurn(false),
      m_currentBalance("m_currentBalance", m_syncArchive, FixedPoint{0}, false),
      m_cityIncome("m_cityIncome", m_syncArchive, FixedPoint{0}, false),
      m_religiousIncome("m_religiousIncome", m_syncArchive, FixedPoint{0}, false),
      m_diplomaticIncome("m_diplomaticIncome", m_syncArchive, FixedPoint{0}, false),
      m_percentageBonusesIncome("m_percentageBonusesIncome", m_syncArchive, FixedPoint{0}, false),
      m_cityExpenses("m_cityExpenses", m_syncArchive, FixedPoint{0}, false),
      m_turnsWithNegativeIncome("m_turnsWithNegativeIncome", m_syncArchive, 0, false),
      m_totalSavingWeight("m_totalSavingWeight", m_syncArchive, 0, false),
      m_savingWeights("m_savingWeights", m_syncArchive),
      m_yieldPriorityBoost("m_yieldPriorityBoost", m_syncArchive),
      m_savings("m_savings", m_syncArchive),
      m_managedContracts("m_managedContracts", m_syncArchive),
      m_tradeManager("m_tradeManager", m_syncArchive) {}

// Linux XP2 RVA 0x20a5050
bool Economic::TryPurchaseBuilding(GameCore::City::Instance * city,
                                   GameCore::BuildingTypes building) {
    if (city == nullptr || building == GameCore::BuildingTypes{-1}) return false;

    const GameCore::Definition::Building * buildingDefinition =
        GameCore::Definitions::GetBuildingDefinitions().At(static_cast<unsigned>(building));
    if (buildingDefinition->IsRequiresPlacement()) return false;

    FixedPoint & savedForUnits =
        m_savings.edit()[static_cast<int>(SAVINGS_TYPE::PURCHASE_SAVING)];
    FixedPoint & slushFund = m_savings.edit()[static_cast<int>(SAVINGS_TYPE::SLUSH_FUND)];
    FixedPoint oneHalf{0.5f};
    bool purchasedBuilding = false;

    if (!city->GetBuildQueue().CanConstruct(building, false, GameCore::PlotCoord{}, nullptr,
                                             false, false, false, false, false)) {
        return purchasedBuilding;
    }

    FixedPoint cost{city->GetGold().GetBuildingPurchaseCost(GameCore::YIELD_GOLD, building)};
    if (city->GetCityBuildAI().PresentValueOf(building, nullptr) <
        ValueManager::NormalizeYields(cost, GameCore::YIELD_GOLD, m_player) *
            FixedPoint{0.25f}) {
        return purchasedBuilding;
    }

    if (!(cost >= FixedPoint{0})) return purchasedBuilding;
    if (!(savedForUnits + slushFund > cost)) return purchasedBuilding;
    if (!(savedForUnits > oneHalf * cost) &&
        !(slushFund > FixedPoint{2} * cost)) return purchasedBuilding;

    GameCore::City::Commands::Request purchaseRequest;
    if (!GameCore::City::Commands::Purchase::MakeRequest(
            building, city->GetLocation(), GameCore::YIELD_GOLD, &purchaseRequest)) {
        return purchasedBuilding;
    }
    if (!GameCore::City::Commands::Manager::Edit().CanStart(
            city, nullptr, purchaseRequest, false, nullptr)) {
        return purchasedBuilding;
    }
    GameCore::City::Commands::Manager::Edit().Start(city, nullptr, purchaseRequest);

    slushFund -= cost - savedForUnits > FixedPoint{0}
        ? cost - savedForUnits
        : FixedPoint{0};
    savedForUnits = savedForUnits - cost > FixedPoint{0}
        ? savedForUnits - cost
        : FixedPoint{0};
    m_currentBalance = m_currentBalance.get() - cost;
    purchasedBuilding = true;
    return purchasedBuilding;
}

// Linux XP2 RVA 0x20a4af0
bool Economic::TryPurchaseUnit(GameCore::City::Instance * city,
                               GameCore::UnitTypes unit,
                               GameCore::MilitaryFormationTypes eMilitaryFormation) {
    FixedPoint & savedForUnits =
        m_savings.edit()[static_cast<int>(SAVINGS_TYPE::PURCHASE_SAVING)];
    FixedPoint & slushFund = m_savings.edit()[static_cast<int>(SAVINGS_TYPE::SLUSH_FUND)];
    FixedPoint oneHalf{0.5f};
    bool purchasedUnit = false;

    GameCore::Player::Cities & kPlayerCities = m_player->EditCities();
    for (auto tryCity = kPlayerCities.Begin(); tryCity != kPlayerCities.End(); ++tryCity) {
        if (city != nullptr && &*tryCity != city) continue;

        FixedPoint cost{tryCity->GetGold().GetUnitPurchaseCost(
            GameCore::YIELD_GOLD, unit, eMilitaryFormation)};
        const bool isCityUnderThreat = tryCity->GetCityBuildAI().IsUnderThreat();
        if (!(cost >= FixedPoint{0})) continue;

        if (!(savedForUnits + slushFund > cost)) continue;
        if (!(savedForUnits > oneHalf * cost) &&
            !(slushFund > FixedPoint{2} * cost) &&
            !(isCityUnderThreat && m_currentBalance.get() >= cost)) {
            continue;
        }

        GameCore::City::Commands::Request purchaseRequest;
        if (!GameCore::City::Commands::Purchase::MakeRequest(
                unit, eMilitaryFormation, tryCity->GetLocation(), GameCore::YIELD_GOLD,
                &purchaseRequest)) {
            continue;
        }
        if (!GameCore::City::Commands::Manager::Edit().CanStart(
                &*tryCity, nullptr, purchaseRequest, false, nullptr)) {
            continue;
        }
        GameCore::City::Commands::Manager::Edit().Start(&*tryCity, nullptr, purchaseRequest);

        if (isCityUnderThreat) {
            for (FixedPoint & account : m_savings.edit()) {
                FixedPoint deduction = cost < account ? cost : account;
                cost -= deduction;
                account -= deduction;
                m_currentBalance = m_currentBalance.get() - deduction;
                if (cost <= FixedPoint{0}) break;
            }
            m_currentBalance = m_currentBalance.get() - cost;
        } else {
            slushFund -= cost - savedForUnits > FixedPoint{0}
                ? cost - savedForUnits
                : FixedPoint{0};
            savedForUnits = savedForUnits - cost > FixedPoint{0}
                ? savedForUnits - cost
                : FixedPoint{0};
            m_currentBalance = m_currentBalance.get() - cost;
        }
        purchasedUnit = true;
        return purchasedUnit;
    }
    return purchasedUnit;
}

// Linux XP2 RVA 0x20a6470
void Economic::PurchaseGreatPeople() {
    FixedPoint & savedForGreatPeople =
        m_savings.edit()[static_cast<int>(SAVINGS_TYPE::GREAT_PERSON_SAVING)];
    FixedPoint & slushFund = m_savings.edit()[static_cast<int>(SAVINGS_TYPE::SLUSH_FUND)];
    FixedPoint oneHalf{0.5f};

    const GameCore::Definition::DefinitionCollectionWithTypeIndex<
        GameCore::Definition::GreatPersonClass> & greatPeople =
            GameCore::Definitions::GetGreatPersonClassDefinitions();
    const GameCore::Game::GreatPeople & timeline = GameCore::Game::GreatPeople::Get();
    FixedPoint bestCostPerson{-1};
    GameCore::GreatPersonIndividualTypes bestGreatPerson{-1};
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > possibleUseSpots;

    auto classIt = greatPeople.begin();
    auto classEnd = greatPeople.end();
    for (; classIt != classEnd; ++classIt) {
        GameCore::Definition::GreatPersonClass * const & greatPersonClass = *classIt;
        const GameCore::GreatPersonClassTypes gpClass =
            static_cast<GameCore::GreatPersonClassTypes>(greatPersonClass->GetCollectionIndex());
        const GameCore::GreatPersonIndividualTypes gpIndividual =
            timeline.GetAvailablePersonByClass(gpClass);
        if (gpIndividual == GameCore::GreatPersonIndividualTypes{-1}) continue;

        if (timeline.CanRecruitPerson(m_player->GetID(), gpIndividual)) {
            GameCore::Player::Operations::Request recruitRequest;
            GameCore::Player::Operations::ParameterMap gpData;
            gpData.SetVariant(0x385fc342u, static_cast<int>(gpIndividual));
            GameCore::Player::Operations::Manager::MakeRequest(
                m_player->GetID(), GameCore::Player::Operations::Types::RECRUIT_GREAT_PERSON,
                gpData, &recruitRequest);
            if (GameCore::Player::Operations::Manager::CanStart(
                    m_player->GetID(), recruitRequest, false, nullptr)) {
                GameCore::Messages::PlayerOperation recruitOperation(
                    m_player->GetID(), recruitRequest);
                recruitOperation.Execute();
                continue;
            }
        }

        if (!timeline.CanPatronizePerson(m_player->GetID(), gpIndividual,
                                         GameCore::YIELD_GOLD)) continue;
        FixedPoint patronCost{timeline.GetPatronizeCost(
            m_player->GetID(), gpIndividual, GameCore::YIELD_GOLD)};
        if (bestCostPerson >= FixedPoint{0} && patronCost >= bestCostPerson) continue;
        if (!(savedForGreatPeople + slushFund > patronCost)) continue;
        if (!(savedForGreatPeople > oneHalf * patronCost)) continue;

        possibleUseSpots.clear();
        GameCore::Unit::GreatPerson::GetActivationPlots(
            gpIndividual, m_player->GetID(), possibleUseSpots);
        if (possibleUseSpots.size() == 0) continue;

        bestCostPerson = patronCost;
        bestGreatPerson = gpIndividual;
    }

    if (bestGreatPerson == GameCore::GreatPersonIndividualTypes{-1}) return;

    GameCore::Player::Operations::Request patronizeRequest;
    GameCore::Player::Operations::ParameterMap greatPersonData;
    greatPersonData.SetVariant(0x385fc342u, static_cast<int>(bestGreatPerson));
    greatPersonData.SetVariant(0x2b8aba02u, static_cast<int>(GameCore::YIELD_GOLD));
    GameCore::Player::Operations::Manager::MakeRequest(
        m_player->GetID(), GameCore::Player::Operations::Types::PATRONIZE_GREAT_PERSON,
        greatPersonData, &patronizeRequest);
    if (!GameCore::Player::Operations::Manager::CanStart(
            m_player->GetID(), patronizeRequest, false, nullptr)) {
        return;
    }

    GameCore::Messages::PlayerOperation patronizeOperation(m_player->GetID(), patronizeRequest);
    patronizeOperation.Execute();
    slushFund -= bestCostPerson - savedForGreatPeople > FixedPoint{0}
        ? bestCostPerson - savedForGreatPeople
        : FixedPoint{0};
    savedForGreatPeople = savedForGreatPeople - bestCostPerson > FixedPoint{0}
        ? savedForGreatPeople - bestCostPerson
        : FixedPoint{0};
    m_currentBalance = m_currentBalance.get() - bestCostPerson;
}

// Linux XP2 RVA 0x20a7050
void Economic::DestroyUnitsForMaintenance(GameCore::FixedPoint maintenanceNeeded) {
    int curMaintenanceDiscount = m_player->GetTreasury().GetMaintDiscountPerUnit();
    FixedPoint zero{0};
    while (maintenanceNeeded > zero) {
        bool foundUnitToDelete = false;
        GameCore::Unit::Instance * bestUnit = nullptr;
        unsigned bestUnitNumPromotions = 0;
        bool bestUnitInOwnTerritory = false;
        bool bestUnitUnclaimed = false;
        bool bestUnitIsObsolete = false;
        int bestUnitCombatStrength = 0;

        for (GameCore::Unit::Instance & unit : m_player->EditUnits()) {
            if (unit.IsDelayedDeath()) continue;
            if (unit.IsDead()) continue;
            if (!unit.GetLocation().IsValid()) continue;

            const GameCore::IDType aiController = unit.GetAiController();
            const bool curUnitUnclaimed = aiController == GameCore::IDType{0xffffffffu};
            unsigned curUnitNumPromotions;
            {
                ::Types::Vector<GameCore::UnitPromotionTypes,
                                ::Types::LinearAlloc::Default<1, 0> > promotions =
                    unit.GetExperience().GetPromotions();
                curUnitNumPromotions = static_cast<unsigned>(promotions.size());
            }

            const bool hasPlot = unit.GetPlot() != nullptr;
            bool curUnitInOwnTerritory = false;
            if (hasPlot) {
                curUnitInOwnTerritory = unit.GetPlot()->GetOwner() == m_player->GetID();
            }
            int curUnitCombatStrength = unit.GetCombat(false);
            if (!curUnitUnclaimed) continue;
            const bool curUnitIsObsolete =
                unit.GetDefinition()->GetMaintenance() > curMaintenanceDiscount;
            if (!curUnitIsObsolete) continue;
            foundUnitToDelete = true;

            if (bestUnit == nullptr ||
                curUnitNumPromotions < bestUnitNumPromotions) {
                bestUnit = &unit;
                bestUnitNumPromotions = curUnitNumPromotions;
                bestUnitUnclaimed = curUnitUnclaimed;
                bestUnitInOwnTerritory = curUnitInOwnTerritory;
                bestUnitIsObsolete = curUnitIsObsolete;
                bestUnitCombatStrength = curUnitCombatStrength;
            } else if (curUnitNumPromotions == bestUnitNumPromotions) {
                if (curUnitUnclaimed != bestUnitUnclaimed) {
                    if (curUnitUnclaimed) {
                        bestUnit = &unit;
                        bestUnitNumPromotions = curUnitNumPromotions;
                        bestUnitUnclaimed = curUnitUnclaimed;
                        bestUnitInOwnTerritory = curUnitInOwnTerritory;
                        bestUnitIsObsolete = curUnitIsObsolete;
                        bestUnitCombatStrength = curUnitCombatStrength;
                    }
                } else if (curUnitInOwnTerritory != bestUnitInOwnTerritory) {
                    if (curUnitInOwnTerritory) {
                        bestUnit = &unit;
                        bestUnitNumPromotions = curUnitNumPromotions;
                        bestUnitUnclaimed = curUnitUnclaimed;
                        bestUnitInOwnTerritory = curUnitInOwnTerritory;
                        bestUnitIsObsolete = curUnitIsObsolete;
                        bestUnitCombatStrength = curUnitCombatStrength;
                    }
                } else if (curUnitIsObsolete != bestUnitIsObsolete) {
                    if (curUnitIsObsolete) {
                        bestUnit = &unit;
                        bestUnitNumPromotions = curUnitNumPromotions;
                        bestUnitUnclaimed = curUnitUnclaimed;
                        bestUnitInOwnTerritory = curUnitInOwnTerritory;
                        bestUnitIsObsolete = curUnitIsObsolete;
                        bestUnitCombatStrength = curUnitCombatStrength;
                    }
                } else if (curUnitCombatStrength < bestUnitCombatStrength) {
                    bestUnit = &unit;
                    bestUnitNumPromotions = curUnitNumPromotions;
                    bestUnitUnclaimed = curUnitUnclaimed;
                    bestUnitInOwnTerritory = curUnitInOwnTerritory;
                    bestUnitIsObsolete = curUnitIsObsolete;
                    bestUnitCombatStrength = curUnitCombatStrength;
                }
            }
        }

        if (!foundUnitToDelete) return;
        GameCore::Unit::Commands::Request request;
        request.eCommand = GameCore::Unit::Commands::Delete::GetCommandType();
        if (!GameCore::Unit::Commands::Manager::Edit().CanStart(
                bestUnit, request, false, nullptr)) {
            return;
        }
        FixedPoint savedMaintenance{
            bestUnit->GetDefinition()->GetMaintenance() - curMaintenanceDiscount};
        maintenanceNeeded -= savedMaintenance;
        GameCore::Unit::Commands::Manager::Edit().Start(bestUnit, request);
    }
}

} // namespace GameCore::AI
