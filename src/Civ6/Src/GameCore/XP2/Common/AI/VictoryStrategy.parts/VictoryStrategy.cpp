#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.parts/ParentPtr.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/VictoryStrategy.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiList.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StrategyCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy_Priority.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy_YieldPriority.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Victory.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"

#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "au/GameCore/AI/VictoryStrategy.cpp.h"
#include <cstring>

namespace GameCore::AI {

// Linux XP2 RVA 0x21d87b0
VictoryStrategy::VictoryStrategy()
    : m_player(nullptr) {
    // XP2 leaves m_isDone for BeginTurn.
}

// Linux XP2 RVA 0x21d89a0
void VictoryStrategy::Initialize(GameCore::Player::Instance * player) {
    m_player = player;
    InitializeLists(m_player.edit());
}

// Linux XP2 RVA 0x21d8f90
void VictoryStrategy::Uninitialize() {
    m_pursuingStrategies.clear();
    m_forbiddenStrategies.clear();
    m_nextTurnChangeAllowed.clear();
    m_pseudoYieldPriorities.clear();
    m_yieldPriorities.clear();
}

// Linux XP2 RVA 0x21d9740
void VictoryStrategy::LogVictories(bool startedExclusive) const {
    Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(0x1dc59580u);
    if (!log || !log->IsEnabled()) return;
    const auto& definitions = Definitions::GetStrategyDefinitions();
    const int gameTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    for (size_t i = 0; i < definitions.GetCount(); ++i) {
        if (m_mustChangeState[i]) {
            log->Message("%d, %d, %s, %s", gameTurn, m_player->GetID(),
                         definitions.At(static_cast<uint>(i))->GetStrategyType(),
                         m_forbiddenStrategies[i] ? "Forbidden"
                         : !m_pursuingStrategies[i] ? "Stopped"
                         : m_meetsExclusiveCondition[i] ? "Exclusive" : "Following");
        } else if (startedExclusive && m_pursuingStrategies[i]
                   && definitions.At(static_cast<uint>(i))->GetVictoryReference()) {
            log->Message("%d, %d, %s, %s", gameTurn, m_player->GetID(),
                         definitions.At(static_cast<uint>(i))->GetStrategyType(), "Exclusive");
        }
    }
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x21d89f0
void VictoryStrategy::InitializePostLoad() {
    const auto& strategies = Definitions::GetStrategyDefinitions();
    for (unsigned i = 0; i < strategies.GetCount(); ++i)
        if (m_pursuingStrategies[i]) StartStrategy(*strategies.At(i), false);
}

// Linux XP2 RVA 0x21d8fd0
void VictoryStrategy::DoTurnActivate() {
    const auto& strategies = Definitions::GetStrategyDefinitions();
    bool hasExclusiveVictoryStrategy = false;
    unsigned exclusiveStrategy = 0;
    bool startedExclusive = false;
    for (unsigned i = 0, n_end = strategies.GetCount(); i < n_end; ++i) {
        if (!strategies.At(i)->GetVictoryReference() || !m_meetsExclusiveCondition[i] ||
            (!m_pursuingStrategies[i] && !m_mustChangeState[i])) continue;
        exclusiveStrategy = i;
        hasExclusiveVictoryStrategy = true;
        break;
    }
    if (hasExclusiveVictoryStrategy) {
        for (unsigned j = 0; j < strategies.GetCount(); ++j) {
            if (!strategies.At(j)->GetVictoryReference() || j == exclusiveStrategy) continue;
            const bool pursuing = m_pursuingStrategies[j];
            bool& mustChange = m_mustChangeState[j];
            if (pursuing == true) startedExclusive = true;
            mustChange = pursuing;
        }
    }
    for (unsigned i = 0; i < strategies.GetCount(); ++i) {
        if (!m_mustChangeState[i]) continue;
        if (m_pursuingStrategies[i]) {
            if (strategies.At(i)) EndStrategy(*strategies.At(i), true);
            m_pursuingStrategies[i] = false;
        } else if (!m_forbiddenStrategies[i]) {
            if (strategies.At(i)) StartStrategy(*strategies.At(i), true);
            m_pursuingStrategies[i] = true;
        }
    }
    LogVictories(startedExclusive);
}

// Linux XP2 RVA 0x21d9ea0
bool VictoryStrategy::IsPursuingStrategy(int iStrategyIndex) const {
    const auto& strategies = Definitions::GetStrategyDefinitions();
    return iStrategyIndex >= 0 && iStrategyIndex < static_cast<int>(strategies.GetCount()) &&
           m_pursuingStrategies[iStrategyIndex];
}

// Linux XP2 RVA 0x21d9e40
void VictoryStrategy::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    auto& handler = Context::Globals::GetGame()->GetGlobalAi().GetVictoryStrategyHandler();
    handler.ExecuteAgendaQuery(m_extraStrategyConditions, agenda, m_player->GetHandicap());
}

// Linux XP2 RVA 0x21d8390
void VictoryStrategy::InitializeLists(const GameCore::Player::Instance * player) {
    const auto& victoryStrategies = Definitions::GetStrategyDefinitions();
    if (GlobalAi::HasAiPersonality(player)) {
        const GameCore::LeaderTypes leaderType = GlobalAi::GetLeaderType(player);
        auto& strategyListReader =
            Context::Globals::GetGame()->GetGlobalAi().GetVictoryStrategyHandler();
        if (leaderType != static_cast<GameCore::LeaderTypes>(-1)) {
            const auto* leader = Definitions::GetLeaderDefinitions().At(unsigned(leaderType));
            const char* leaderName = leader->GetLeaderType();
            strategyListReader.ExecuteLeaderQuery(m_extraStrategyConditions, leaderName,
                player->GetCivilizationType(), player->GetHandicap());
        } else {
            m_extraStrategyConditions.assign(Definitions::GetStrategyDefinitions().GetCount(), 0);
        }
    }

    m_pursuingStrategies.assign(victoryStrategies.GetCount(), false);
    m_forbiddenStrategies.assign(victoryStrategies.GetCount(), false);
    m_mustChangeState.assign(victoryStrategies.GetCount(), false);
    m_meetsExclusiveCondition.assign(victoryStrategies.GetCount(), false);
    m_nextTurnChangeAllowed.assign(victoryStrategies.GetCount(), -1);
    m_pseudoYieldPriorities.assign(Definitions::GetPseudoYieldDefinitions().GetCount(),
        FixedPointT<8>(0));
    m_yieldPriorities.assign(Definitions::GetYieldDefinitions().GetCount(), FixedPointT<8>(0));

    auto* logging = Context::Globals::GetLogging();
    logging->SetLogFileName(0x1dc59580u, L"AI_Victories.csv", 0,
        "Game Turn, Player, Strategy, Status");
    Context::Globals::GetLogging()->SetTypeEnabled(0x1dc59580u,
        Context::Globals::GetLogging()->IsEnabled(0x10b39140u));
}

// Linux XP2 RVA 0x21d9960
void VictoryStrategy::Execute(const uint32 nThreadID) {
    const auto& victoryStrategies = Definitions::GetStrategyDefinitions();
    std::fill(m_mustChangeState.begin(), m_mustChangeState.end(), false);
    std::fill(m_meetsExclusiveCondition.begin(), m_meetsExclusiveCondition.end(), false);
    GameCore::AI::VictorySupportFunctions& supportFcns =
        Context::Globals::GetGame()->GetGlobalAi().GetVictorySupport();
    const GameCore::Game::VictoryManager& victoryManager =
        Context::Globals::GetGame()->GetVictoryManager();
    const int currentTurn = Context::Globals::GetGame()->GetCurrentGameTurn();

    for (unsigned i = 0; i < victoryStrategies.GetCount(); ++i) {
        if (m_forbiddenStrategies[i]) continue;

        const GameCore::Definition::Strategy * const & strategy = victoryStrategies.At(i);
        if (strategy->GetVictoryReference() && !victoryManager.IsVictoryEnabled(
                static_cast<GameCore::VictoryTypes>(
                    strategy->GetVictoryReference()->GetCollectionIndex()))) {
            m_forbiddenStrategies[i] = true;
            m_mustChangeState[i] = true;
            continue;
        }

        if (static_cast<int>(unsigned(strategy->GetNumConditionsNeeded()) +
                m_extraStrategyConditions[i]) >
                static_cast<int>(strategy->GetConditionCollection().GetCount())) {
            m_forbiddenStrategies[i] = true;
            m_mustChangeState[i] = true;
            continue;
        }

        bool hasExclusionCondition = false;
        int numConditionsMet = 0;
        for (const GameCore::Definition::StrategyCondition * const & cond :
                strategy->GetConditionCollection()) {
            if (cond && supportFcns.MeetsCondition(cond->GetConditionFunctionHash(), *m_player,
                    cond->GetThresholdValue(), cond->GetStringValue())) {
                if (!cond->IsExclusive()) {
                    ++numConditionsMet;
                } else {
                    m_meetsExclusiveCondition[i] = true;
                }
                if (cond->IsDisqualifier()) {
                    m_forbiddenStrategies[i] = true;
                    m_mustChangeState[i] = true;
                    numConditionsMet = -1;
                    break;
                }
                if (cond->IsForbidden()) hasExclusionCondition = true;
            }
        }
        if (hasExclusionCondition) {
            m_mustChangeState[i] = m_pursuingStrategies[i];
        } else if (numConditionsMet >= 0 && currentTurn >= m_nextTurnChangeAllowed[i]) {
            const int numConditionsNeeded = static_cast<int>(
                unsigned(strategy->GetNumConditionsNeeded()) + m_extraStrategyConditions[i]);
            if (numConditionsMet < numConditionsNeeded)
                m_mustChangeState[i] = m_pursuingStrategies[i];
            else
                m_mustChangeState[i] = !m_pursuingStrategies[i];
        }
    }
    m_isDone = true;
}

// Linux XP2 RVA 0x21d8a70
void VictoryStrategy::StartStrategy(const GameCore::Definition::Strategy & strategy,
                                    bool signalStart) {
    for (const GameCore::Definition::Strategy_YieldPriority * const & yieldChangeRef :
            strategy.GetYieldCollection()) {
        if (yieldChangeRef) {
            if (yieldChangeRef->GetYieldReference()) {
                m_yieldPriorities[yieldChangeRef->GetYieldReference()->GetCollectionIndex()] +=
                    FixedPointT<8>(static_cast<float>(yieldChangeRef->GetPercentageDelta()) * 0.01f);
            }
            if (yieldChangeRef->GetPseudoYieldReference()) {
                m_pseudoYieldPriorities[yieldChangeRef->GetPseudoYieldReference()->GetCollectionIndex()] +=
                    FixedPointT<8>(static_cast<float>(yieldChangeRef->GetPercentageDelta()) * 0.01f);
            }
        }
    }

    const GameCore::Definition::DefinitionCollection<GameCore::Definition::AiList>&
        aiListDefinitions = Definitions::GetAiListDefinitions();
    GameCore::AI::GlobalAi& globalAi = Context::Globals::GetGame()->GetGlobalAi();
    for (const GameCore::Definition::Strategy_Priority * const & listRef :
            strategy.GetPriorityCollection()) {
        if (listRef) {
            const char* szListType = listRef->GetListType();
            for (GameCore::Definition::AiList * const & aiList : aiListDefinitions) {
                if (std::strcmp(szListType, aiList->GetListType()) == 0) {
                    const unsigned int listHash = Utilities::MakeHash(aiList->GetSystem());
                    switch (listHash) {
                    case 0x7436a90fu:
                        globalAi.GetYieldBonusHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), false);
                        break;
                    case 0xd1258a11u:
                        globalAi.GetYieldSensitivityHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), false);
                        break;
                    case 0x413f7bdeu:
                        globalAi.GetPseudoYieldBonusHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), false);
                        break;
                    case 0xd83be4e8u:
                        globalAi.GetCitySiteHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), false);
                        break;
                    case 0xab05df1fu:
                        globalAi.GetTechsHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), false);
                        break;
                    case 0x14310ae1u:
                        globalAi.GetTriggeredTreesHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), false);
                        break;
                    case 0x51650becu:
                        globalAi.GetOperationsHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), false);
                        break;
                    case 0xe9d065dcu:
                        globalAi.GetCitySettlementHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), false);
                        break;
                    case 0x15ed6580u:
                        globalAi.GetDistrictsHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), false);
                        break;
                    case 0x5a1a2e0du:
                        globalAi.GetProjectsHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), false);
                        break;
                    case 0xea560de1u:
                        globalAi.GetScoutUseHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), false);
                        break;
                    case 0x54ab82b5u:
                        globalAi.GetDiploActionHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), false);
                        break;
                    case 0xe501003fu:
                        globalAi.GetAgendaHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), false);
                        break;
                    case 0x6ffd0612u:
                        globalAi.GetAgendaHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), false);
                        break;
                    case 0x0751ffb9u:
                        globalAi.GetCommemorationsHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), false);
                        break;
                    default:
                        break;
                    }
                }
            }
        }
    }

    if (signalStart == true) {
        m_nextTurnChangeAllowed[strategy.GetCollectionIndex()] = static_cast<int>(
            unsigned(Context::Globals::GetGame()->GetCurrentGameTurn()) + MIN_TIME_IN_STRATEGY);
        Context::Globals::GetGame()->GetSignals().OnAiStrategyChange.Dispatch(
            *m_player, strategy.GetCollectionIndex(), true);
    }
}

// Linux XP2 RVA 0x21d9210
void VictoryStrategy::EndStrategy(const GameCore::Definition::Strategy & strategy,
                                  bool signalEnd) {
    m_nextTurnChangeAllowed[strategy.GetCollectionIndex()] = static_cast<int>(
        unsigned(Context::Globals::GetGame()->GetCurrentGameTurn()) + MIN_TIME_IN_STRATEGY);

    for (const GameCore::Definition::Strategy_YieldPriority * const & yieldChangeRef :
            strategy.GetYieldCollection()) {
        if (yieldChangeRef) {
            if (yieldChangeRef->GetYieldReference()) {
                m_yieldPriorities[yieldChangeRef->GetYieldReference()->GetCollectionIndex()] -=
                    FixedPointT<8>(static_cast<float>(yieldChangeRef->GetPercentageDelta()) * 0.01f);
            }
            if (yieldChangeRef->GetPseudoYieldReference()) {
                m_pseudoYieldPriorities[yieldChangeRef->GetPseudoYieldReference()->GetCollectionIndex()] -=
                    FixedPointT<8>(static_cast<float>(yieldChangeRef->GetPercentageDelta()) * 0.01f);
            }
        }
    }

    const GameCore::Definition::DefinitionCollection<GameCore::Definition::AiList>&
        aiListDefinitions = Definitions::GetAiListDefinitions();
    GameCore::AI::GlobalAi& globalAi = Context::Globals::GetGame()->GetGlobalAi();
    for (const GameCore::Definition::Strategy_Priority * const & listRef :
            strategy.GetPriorityCollection()) {
        if (listRef) {
            const char* szListType = listRef->GetListType();
            for (GameCore::Definition::AiList * const & aiList : aiListDefinitions) {
                if (std::strcmp(szListType, aiList->GetListType()) == 0) {
                    const unsigned int listHash = Utilities::MakeHash(aiList->GetSystem());
                    switch (listHash) {
                    case 0x7436a90fu:
                        globalAi.GetYieldBonusHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), true);
                        break;
                    case 0xd1258a11u:
                        globalAi.GetYieldSensitivityHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), true);
                        break;
                    case 0x413f7bdeu:
                        globalAi.GetPseudoYieldBonusHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), true);
                        break;
                    case 0xd83be4e8u:
                        globalAi.GetCitySiteHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), true);
                        break;
                    case 0xab05df1fu:
                        globalAi.GetTechsHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), true);
                        break;
                    case 0x14310ae1u:
                        globalAi.GetTriggeredTreesHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), true);
                        break;
                    case 0x51650becu:
                        globalAi.GetOperationsHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), true);
                        break;
                    case 0xe9d065dcu:
                        globalAi.GetCitySettlementHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), true);
                        break;
                    case 0x15ed6580u:
                        globalAi.GetDistrictsHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), true);
                        break;
                    case 0x5a1a2e0du:
                        globalAi.GetProjectsHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), true);
                        break;
                    case 0xea560de1u:
                        globalAi.GetScoutUseHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), true);
                        break;
                    case 0x54ab82b5u:
                        globalAi.GetDiploActionHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), true);
                        break;
                    case 0xe501003fu:
                        globalAi.GetAgendaHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), true);
                        break;
                    case 0x6ffd0612u:
                        globalAi.GetAgendaHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), true);
                        break;
                    case 0x0751ffb9u:
                        globalAi.GetCommemorationsHandler().AddListDirectly(
                            szListType, *m_player, m_player->GetHandicap(), true);
                        break;
                    default:
                        break;
                    }
                }
            }
        }
    }

    if (signalEnd == true)
        Context::Globals::GetGame()->GetSignals().OnAiStrategyChange.Dispatch(
            *m_player, strategy.GetCollectionIndex(), false);
}

// Linux XP2 RVA 0x21d8620
AutoVariableString VictoryStrategy::toString() const {
    AutoVariableString text;
    text.reserve(0x80);
    text.sprintf("Player: ");
    text << (m_player != nullptr ? m_player->GetID() : PlayerTypes::NO_PLAYER);
    text.append(", Strategies: ");
    text << m_pursuingStrategies;
    text.append(", Forbidden: ");
    text << m_forbiddenStrategies;
    text.append(", MustChangeState: ");
    text << m_mustChangeState;
    text.append(", Next change: ");
    text << m_nextTurnChangeAllowed;
    text.append(", Yields: ");
    text << m_yieldPriorities;
    text.append(", PseudoYields: ");
    text << m_pseudoYieldPriorities;
    text.append(", Deltas: ");
    text << m_extraStrategyConditions;
    return text;
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x21d85d0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::VictoryStrategy & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::AI {
VictoryStrategy::~VictoryStrategy() = default;
}
