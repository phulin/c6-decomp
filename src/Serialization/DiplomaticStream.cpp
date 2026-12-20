#include "Serialization/AIRecordStream.hpp"
#include "Serialization/DiplomaticStream.hpp"
#include "Serialization/Stream.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/DiplomaticState.hpp"
#include "GameCore/Game/Instance.hpp"
#include "Serialization/GameStream.hpp"
#include "Serialization/StringStream.hpp"
#include "Simulation/CityAIStream.hpp"

namespace Serialization {
namespace {
using namespace GameCore;
using namespace GameCore::AI;
using CityAI::put;
using CityAI::get;
using CityAI::readRows;
using CityAI::writeRows;

void expect(std::istream& in, unsigned expected) {
    unsigned value;
    get(in, value);
    if (value != expected) throw std::runtime_error("unexpected diplomatic record version or dimension");
}

void readName(std::istream& in, String::Basic& name) {
    std::string text;
    Simulation::MessageStream::ReadString(in, text);
    name.Assign(text.data(), text.size());
}

void writeName(std::ostream& out, const String::Basic& name) {
    Simulation::MessageStream::WriteString(out, std::string(name.c_str(), name.GetLength()));
}

Player::Instance& participant(PlayerTypes owner) {
    if (unsigned(owner) >= 64) throw std::runtime_error("invalid diplomatic owner");
    auto& player = Context::Globals::GetPlayer(owner);
    if (!player.game || player.GetID() != int(owner) || !player.m_pkDiplomaticAi)
        throw std::runtime_error("missing diplomatic player binding");
    return player;
}

void requireGlobalAi() {
    auto* game = Context::Globals::GetGame();
    if (!game || !game->HasGlobalAi()) throw std::logic_error("missing global diplomatic AI");
}

void readSlots(std::istream& in, auto& slots, unsigned count = 64) {
    expect(in, count);
    slots.clear();
    slots.resize(count);
}

void readScores(std::istream& in, auto& scores) {
    readSlots(in, scores);
    for (auto& score : scores) get(in, score);
}

void writePartners(std::ostream& out, const auto& partners) {
    put(out, partners.size());
    for (const auto& row : partners)
        CityAI::writeIndexed(out, row.get(), Definitions::GetDiplomaticActionDefinitions());
}

void readPartners(std::istream& in, auto& partners) {
    readSlots(in, partners);
    for (auto& row : partners) {
        row.Reset({});
        CityAI::readIndexed(in, row.edit(), Definitions::GetDiplomaticActionDefinitions());
    }
}
} // namespace

// Linux XP2 RVA 0x205b750
OStream& operator<<(OStream& out, const TradeItem& item) {
    put(out.bytes, 1u, item.GameTurn, item.OtherPlayer, item.ItemType, item.ItemSubType, item.ItemValue);
    return out;
}

// Linux XP2 RVA 0x205b7c0
IStream& operator>>(IStream& in, TradeItem& item) {
    expect(in.bytes, 1);
    get(in.bytes, item.GameTurn, item.OtherPlayer, item.ItemType, item.ItemSubType, item.ItemValue);
    return in;
}

// Linux XP2 RVA 0x20948c0
OStream& operator<<(OStream& out, const DiplomaticTransition& row) {
    const auto owner = row.m_playerDiplomacy ? row.m_playerDiplomacy->GetPlayerId() : PlayerTypes{-1};
    put(out.bytes, 2u, owner, row.m_opponentPlayer, row.m_currentScore, row.m_transitionIndex);
    writeName(out.bytes, row.m_nextState);
    put(out.bytes, row.m_nextStateIndex, row.m_hasRequiredMin, row.m_requiredMin, row.m_hasRequiredMax,
        row.m_requiredMax, row.m_hasAllowedMin, row.m_allowedMin, row.m_hasAllowedMax, row.m_allowedMax,
        row.m_mustTransition, row.m_transitionScore, row.m_throttleTurns, row.m_conditionHash, row.m_transitionHash);
    writeRows(out, row.m_transitionActions);
    writeRows(out, row.m_actionsGained);
    writeRows(out, row.m_actionsLost);
    return out;
}

// Linux XP2 RVA 0x2094a10
IStream& operator>>(IStream& in, DiplomaticTransition& row) {
    expect(in.bytes, 2);
    PlayerTypes owner;
    get(in.bytes, owner);
    row.m_playerDiplomacy = owner == PlayerTypes{-1} ? nullptr : &participant(owner).GetDiplomaticAI();
    get(in.bytes, row.m_opponentPlayer, row.m_currentScore, row.m_transitionIndex);
    if (row.m_playerDiplomacy && unsigned(row.m_opponentPlayer) >= 64)
        throw std::runtime_error("invalid diplomatic transition opponent");
    readName(in.bytes, row.m_nextState);
    get(in.bytes, row.m_nextStateIndex, row.m_hasRequiredMin, row.m_requiredMin, row.m_hasRequiredMax,
        row.m_requiredMax, row.m_hasAllowedMin, row.m_allowedMin, row.m_hasAllowedMax, row.m_allowedMax,
        row.m_mustTransition, row.m_transitionScore, row.m_throttleTurns, row.m_conditionHash, row.m_transitionHash);
    requireGlobalAi();
    Context::Globals::GetGame()->GetGlobalAi().GetDiplomaticSupport().SetupFunctions(row);
    readRows(in, row.m_transitionActions);
    readRows(in, row.m_actionsGained);
    readRows(in, row.m_actionsLost);
    return in;
}

// Linux XP2 RVA 0x2094ba0
OStream& operator<<(OStream& out, const TriggeredTransition& row) {
    put(out.bytes, 1u);
    writeName(out.bytes, row.m_nextStateName);
    put(out.bytes, row.m_nextStateIndex, row.m_trigger);
    return out;
}

// Linux XP2 RVA 0x2094bf0
IStream& operator>>(IStream& in, TriggeredTransition& row) {
    expect(in.bytes, 1);
    readName(in.bytes, row.m_nextStateName);
    get(in.bytes, row.m_nextStateIndex, row.m_trigger);
    return in;
}

// Linux XP2 RVA 0x2094c40
OStream& operator<<(OStream& out, const DiplomaticState& row) {
    put(out.bytes, 5u, row.m_owner, row.m_opponent);
    writeName(out.bytes, row.m_stateName);
    put(out.bytes, row.m_isUpdating, row.m_isActive, row.m_hasChangedState, row.m_diplomaticBonus);
    WriteIndexToHash(out.bytes, row.m_stateIndex, Definitions::GetDiplomaticStateDefinitions());
    writeRows(out, row.m_allowedActions);
    writeRows(out, row.m_responseActions);
    writeRows(out, row.m_desiredActions);
    writeRows(out, row.m_transitions);
    writeRows(out, row.m_triggers);
    return out;
}

// Linux XP2 RVA 0x2094d20
IStream& operator>>(IStream& in, DiplomaticState& row) {
    expect(in.bytes, 5);
    get(in.bytes, row.m_owner, row.m_opponent);
    readName(in.bytes, row.m_stateName);
    get(in.bytes, row.m_isUpdating, row.m_isActive, row.m_hasChangedState, row.m_diplomaticBonus);
    row.m_stateIndex = ReadHashToIndex(in.bytes, Definitions::GetDiplomaticStateDefinitions());
    readRows(in, row.m_allowedActions);
    readRows(in, row.m_responseActions);
    readRows(in, row.m_desiredActions);
    readRows(in, row.m_transitions);
    readRows(in, row.m_triggers);
    return in;
}

// Linux XP2 RVA 0x2094810
OStream& operator<<(OStream& out, const StateVector& states) {
    put(out.bytes, 2u);
    writeRows(out, states.m_states);
    put(out.bytes, states.m_isUpdated);
    return out;
}

// Linux XP2 RVA 0x2094860
IStream& operator>>(IStream& in, StateVector& states) {
    expect(in.bytes, 2);
    readSlots(in.bytes, states.m_states);
    for (auto& row : states.m_states) in >> row;
    get(in.bytes, states.m_isUpdated);
    return in;
}

// Linux XP2 RVA 0x2083de0
OStream& operator<<(OStream& out, const DiplomaticActionHandler& row) {
    put(out.bytes, 5, row.m_owner, row.m_opponent);
    if (row.IsInitialized()) {
        const auto& actions = Definitions::GetDiplomaticActionDefinitions();
        CityAI::writeIndexed(out.bytes, row.m_desirability, actions);
        CityAI::writeIndexed(out.bytes, row.m_cost, actions);
    }
    put(out.bytes, row.m_allianceValue, row.m_warValue, row.m_warValuePenalties, row.m_isInitialized);
    return out;
}

// Linux XP2 RVA 0x2083eb0
IStream& operator>>(IStream& in, DiplomaticActionHandler& row) {
    expect(in.bytes, 5);
    row.m_isInitialized = false;
    get(in.bytes, row.m_owner, row.m_opponent);
    if (row.IsInitialized()) {
        requireGlobalAi();
        row.Initialize(row.m_owner, row.m_opponent);
        const auto& actions = Definitions::GetDiplomaticActionDefinitions();
        CityAI::readIndexed(in.bytes, row.m_desirability, actions);
        CityAI::readIndexed(in.bytes, row.m_cost, actions);
    }
    get(in.bytes, row.m_allianceValue, row.m_warValue, row.m_warValuePenalties, row.m_isInitialized);
    return in;
}

// Linux XP2 RVA 0x20841f0
OStream& operator<<(OStream& out, const ActionEvalVector& actions) {
    put(out.bytes, 2);
    writeRows(out, actions.m_actions);
    put(out.bytes, actions.m_isUpdated);
    return out;
}

// Linux XP2 RVA 0x2084240
IStream& operator>>(IStream& in, ActionEvalVector& actions) {
    expect(in.bytes, 2);
    readSlots(in.bytes, actions.m_actions);
    for (auto& row : actions.m_actions) in >> row;
    get(in.bytes, actions.m_isUpdated);
    return in;
}

// Linux XP2 RVA 0x205b820
OStream& operator<<(OStream& out, const Diplomatic& ai) {
    ai.Write(out);
    return out;
}

// Linux XP2 RVA 0x205ba90
IStream& operator>>(IStream& in, Diplomatic& ai) {
    ai.Read(in);
    return in;
}
} // namespace Serialization

namespace GameCore::AI {
void Diplomatic::Write(Serialization::OStream& stream) const {
    using namespace Serialization;
    CityAI::requireDefinitions();
    if (!m_pPlayer || m_pPlayer->m_pkDiplomaticAi != this) throw std::logic_error("unbound diplomatic AI");
    auto& out = stream.bytes;
    put(out, 18u, m_pPlayer->GetID(), m_minForceToNotice.m_value, m_minTroublingForce.m_value);
    CityAI::writeValues(out, m_diplomaticScores.m_value);
    CityAI::writeValues(out, m_baseDiploScores.m_value);
    put(out, m_visibleScores.m_value.size());
    for (const auto& scores : m_visibleScores.m_value) CityAI::writeValues(out, scores);
    stream << m_diplomaticStates.m_value << m_diploActionEvaluator.m_value;
    put(out, m_numMajorsMet.m_value);
    CityAI::writeValues(out, m_playerThreats.m_value);
    CityAI::writeValues(out, m_playerMajorThreats.m_value);
    CityAI::writeValues(out, m_playerTrusts.m_value);
    writeRows(stream, Research::contracts(m_managedContracts));
    put(out, m_bestPotentialFriend.m_value);
    writePartners(out, m_partnerActionPreference.m_value);
    writePartners(out, m_partnerActionWorth.m_value);
    writePartners(out, m_closedPartnerAction.m_value);
    writeRows(stream, m_requestedItems.m_value);
    writeRows(stream, m_excludedItems.m_value);
    put(out, m_favorTradedThisTurn.m_value, m_doneOffTurn.m_value);
}

void Diplomatic::Read(Serialization::IStream& stream) {
    using namespace Serialization;
    CityAI::requireDefinitions();
    auto& in = stream.bytes;
    expect(in, 18);
    PlayerTypes owner;
    get(in, owner);
    auto& player = participant(owner);
    if (player.m_pkDiplomaticAi != this || (m_pPlayer && m_pPlayer != &player))
        throw std::runtime_error("foreign diplomatic AI");
    // A failed reload must disconnect listeners before any incomplete job can run.
    struct PendingLoad {
        Diplomatic* ai;
        ~PendingLoad() { if (ai) ai->Uninitialize(); }
    } pending{this};
    m_pPlayer = &player;
    m_influenceModifiers.clear();
    InitializeLists(m_pPlayer);
    get(in, m_minForceToNotice.edit(), m_minTroublingForce.edit());
    readScores(in, m_diplomaticScores.edit());
    readScores(in, m_baseDiploScores.edit());
    auto& visible = m_visibleScores.edit();
    readSlots(in, visible, 5);
    for (auto& scores : visible) readScores(in, scores);
    auto& states = m_diplomaticStates.edit();
    auto& actions = m_diploActionEvaluator.edit();
    stream >> states >> actions;
    for (int i = 0; i < 64; ++i) {
        if (states[i].m_owner != owner || states[i].GetOpponent() != PlayerTypes{i} ||
            (actions[i].IsInitialized() && (actions[i].m_owner != owner || actions[i].GetOpponent() != PlayerTypes{i})))
            throw std::runtime_error("foreign diplomatic relationship");
    }
    get(in, m_numMajorsMet.edit());
    readScores(in, m_playerThreats.edit());
    readScores(in, m_playerMajorThreats.edit());
    readScores(in, m_playerTrusts.edit());
    auto& contracts = Research::contracts(m_managedContracts);
    CityAI::readContracts(stream, contracts, *player.game);
    get(in, m_bestPotentialFriend.edit());
    readPartners(in, m_partnerActionPreference.edit());
    readPartners(in, m_partnerActionWorth.edit());
    readPartners(in, m_closedPartnerAction.edit());
    readRows(stream, m_requestedItems.edit());
    readRows(stream, m_excludedItems.edit());
    get(in, m_favorTradedThisTurn.edit(), m_doneOffTurn.edit());
    for (auto& state : states) state.InitializeSignals(this);
    InitArchive();
    pending.ai = nullptr;
}
} // namespace GameCore::AI

namespace Serialization {

// Linux XP2 RVA 0x2083d80
OStream& operator<<(OStream& out, const GameCore::AI::DiplomaticPreference& preference) {
    return out << int(preference);
}

// Linux XP2 RVA 0x2083db0
IStream& operator>>(IStream& in, GameCore::AI::DiplomaticPreference& preference) {
    int value;
    in >> value;
    if (!in.service && !in.bytes) throw std::runtime_error("short diplomatic preference");
    preference = GameCore::AI::DiplomaticPreference{value};
    return in;
}

} // namespace Serialization
