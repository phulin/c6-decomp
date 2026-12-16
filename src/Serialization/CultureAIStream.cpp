#include "Serialization/CultureAIStream.hpp"
#include "Serialization/Stream.hpp"

#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Map/Plot/Yields.hpp"
#include "Serialization/BoostStream.hpp"
#include "Simulation/CityAIStream.hpp"

namespace Serialization {
namespace {
using namespace GameCore;

Player::Instance* readOwner(std::istream& in, unsigned version) {
    CityAI::version(in, version);
    int id;
    CityAI::get(in, id);
    if (unsigned(id) >= 64) throw std::runtime_error("invalid culture AI player");
    auto& player = Context::Globals::GetPlayer(PlayerTypes{id});
    if (!player.game || player.GetID() != id) throw std::runtime_error("unbound culture AI player");
    return &player;
}

void writeAnalysis(OStream& out, const auto& rows, const auto& defs) {
    if (rows.size() != defs.GetCount()) throw std::logic_error("culture AI catalog size mismatch");
    WriteIndexHashArray(out.bytes, rows.data(), defs,
        [&](std::ostream&, const auto& row) { out << row; });
}

void readAnalysis(IStream& in, auto& rows, const auto& defs) {
    if (rows.size() != defs.GetCount()) throw std::logic_error("missing culture AI rows");
    ReadIndexHashArray(in.bytes, rows.data(), defs,
        [&](std::istream&, auto& row) { in >> row; });
}
} // namespace

// Linux XP2 RVA 0x20280d0
OStream& operator<<(OStream& out, const GameCore::AI::CivicAnalysis& row) {
    const auto& civics = GameCore::Definitions::GetCivicDefinitions();
    if (!row.m_player) throw std::logic_error("unbound civic analysis");
    CityAI::put(out.bytes, 2u, row.m_player->GetID());
    WriteIndexToHash(out.bytes, unsigned(row.m_civic), civics);
    WriteIndexToHash(out.bytes, unsigned(row.m_nextCivicNeeded), civics);
    CityAI::put(out.bytes, row.m_isOwned, row.m_isFavored, row.m_hasBoost, row.m_isRepeatable,
                row.m_soloValue, row.m_fullValue, row.m_turnsToUnlock);
    return out;
}

// Linux XP2 RVA 0x20281a0
IStream& operator>>(IStream& in, GameCore::AI::CivicAnalysis& row) {
    auto* player = readOwner(in.bytes, 2);
    if (row.m_player && row.m_player != player) throw std::runtime_error("foreign civic analysis");
    const auto& civics = GameCore::Definitions::GetCivicDefinitions();
    const GameCore::CivicTypes civic{ReadHashToIndex(in.bytes, civics)};
    if (int(civic) < 0 || (row.m_player && row.m_civic != civic))
        throw std::runtime_error("mismatched civic analysis");
    row.m_nextCivicNeeded = GameCore::CivicTypes{ReadHashToIndex(in.bytes, civics)};
    CityAI::get(in.bytes, row.m_isOwned, row.m_isFavored, row.m_hasBoost, row.m_isRepeatable,
                row.m_soloValue, row.m_fullValue, row.m_turnsToUnlock);
    row.Initialize(civic, player);
    return in;
}

// Linux XP2 RVA 0x2028680
OStream& operator<<(OStream& out, const GameCore::AI::PolicyAnalysis& row) {
    using namespace GameCore::Definitions;
    if (!row.m_player) throw std::logic_error("unbound policy analysis");
    CityAI::put(out.bytes, 4u, row.m_player->GetID());
    WriteIndexToHash(out.bytes, unsigned(row.m_policy), GetPolicyDefinitions());
    WriteIndexToHash(out.bytes, unsigned(row.m_slotType), GetGovernmentSlotDefinitions());
    CityAI::put(out.bytes, row.m_darkAgePolicy, row.m_goldenAgePolicy, row.m_minEraChronology,
                row.m_maxEraChronology, row.m_value);
    return out;
}

// Linux XP2 RVA 0x2028730
IStream& operator>>(IStream& in, GameCore::AI::PolicyAnalysis& row) {
    using namespace GameCore::Definitions;
    auto* player = readOwner(in.bytes, 4);
    const GameCore::PolicyTypes policy{ReadHashToIndex(in.bytes, GetPolicyDefinitions())};
    if (row.m_player && (row.m_player != player || row.m_policy != policy))
        throw std::runtime_error("mismatched policy analysis");
    row.m_slotType = GameCore::GovernmentSlotTypes{ReadHashToIndex(in.bytes, GetGovernmentSlotDefinitions())};
    CityAI::get(in.bytes, row.m_darkAgePolicy, row.m_goldenAgePolicy, row.m_minEraChronology,
                row.m_maxEraChronology, row.m_value);
    row.Initialize(policy, player);
    return in;
}

// Linux XP2 RVA 0x2028950
OStream& operator<<(OStream& out, const GameCore::AI::ResolutionAnalysis& row) {
    if (!row.m_player) throw std::logic_error("unbound resolution analysis");
    CityAI::put(out.bytes, 2u, row.m_player->GetID());
    WriteIndexToHash(out.bytes, unsigned(row.m_resolution), GameCore::Definitions::GetResolutionDefinitions());
    CityAI::put(out.bytes, row.m_value, row.m_optionOneValue, row.m_optionTwoValue, row.m_bestOption);
    return out;
}

// Linux XP2 RVA 0x20289e0
IStream& operator>>(IStream& in, GameCore::AI::ResolutionAnalysis& row) {
    auto* player = readOwner(in.bytes, 2);
    const GameCore::ResolutionTypes id{ReadHashToIndex(in.bytes, GameCore::Definitions::GetResolutionDefinitions())};
    if (row.m_player && (row.m_player != player || row.m_resolution != id))
        throw std::runtime_error("mismatched resolution analysis");
    CityAI::get(in.bytes, row.m_value, row.m_optionOneValue, row.m_optionTwoValue, row.m_bestOption);
    row.Initialize(id, player);
    return in;
}

// Linux XP2 RVA 0x2028b50
OStream& operator<<(OStream& out, const GameCore::AI::RockBandAnalysis& row) {
    CityAI::put(out.bytes, 1u, row.m_player, row.m_baseValue, row.m_location);
    WriteIndexToHash(out.bytes, unsigned(row.m_district), GameCore::Definitions::GetDistrictDefinitions());
    WriteIndexToHash(out.bytes, unsigned(row.m_improvement), GameCore::Definitions::GetImprovementDefinitions());
    CityAI::put(out.bytes, row.m_nationalPark);
    return out;
}

// Linux XP2 RVA 0x2028be0
IStream& operator>>(IStream& in, GameCore::AI::RockBandAnalysis& row) {
    CityAI::version(in.bytes, 1);
    CityAI::get(in.bytes, row.m_player, row.m_baseValue, row.m_location);
    row.m_district = GameCore::DistrictTypes{ReadHashToIndex(in.bytes, GameCore::Definitions::GetDistrictDefinitions())};
    row.m_improvement = GameCore::ImprovementTypes{ReadHashToIndex(in.bytes, GameCore::Definitions::GetImprovementDefinitions())};
    CityAI::get(in.bytes, row.m_nationalPark);
    return in;
}

// Linux XP2 RVA 0x2053dc0
OStream& operator<<(OStream& out, const GameCore::AI::CultureAi_GreatWorks& works) {
    if (works.m_player.IsNULL()) throw std::logic_error("unbound Great Works AI");
    CityAI::put(out.bytes, 3, works.m_player->GetID());
    CityAI::writeValues(out.bytes, works.m_greatWorkValues);
    CityAI::writeValues(out.bytes, works.m_workingGreatWorkValues);
    return out;
}

// Linux XP2 RVA 0x2053e30
IStream& operator>>(IStream& in, GameCore::AI::CultureAi_GreatWorks& works) {
    auto* player = readOwner(in.bytes, 3);
    if (!works.m_player.IsNULL() && works.m_player.get() != player)
        throw std::runtime_error("foreign Great Works AI");
    works.m_player = player;
    CityAI::readValues(in.bytes, works.m_greatWorkValues);
    CityAI::readValues(in.bytes, works.m_workingGreatWorkValues);
    works.m_doneOffTurn = false;
    works.m_requests.clear();
    return in;
}

// Linux XP2 RVA 0x2028c60
OStream& operator<<(OStream& out, const GameCore::AI::CultureAi& ai) {
    ai.writeState(out);
    return out;
}

// Linux XP2 RVA 0x2028e20
IStream& operator>>(IStream& in, GameCore::AI::CultureAi& ai) {
    ai.readState(in);
    return in;
}

} // namespace Serialization

namespace GameCore::AI {

void CultureAi::writeState(Serialization::OStream& out) const {
    using namespace Serialization;
    using namespace GameCore::Definitions;
    CityAI::requireDefinitions();
    if (m_player.IsNULL()) throw std::logic_error("unbound culture AI");
    CityAI::put(out.bytes, 15u, m_player->GetID());
    CityAI::writeRows(out, m_managedContracts.m_value);
    out << m_boostManager.m_value;
    CityAI::put(out.bytes, m_doneOffTurn.m_value);
    CityAI::writeIndexed(out.bytes, m_congressPseudoYieldPreferences.m_value, GetPseudoYieldDefinitions());
    CityAI::writeIndexed(out.bytes, m_pseudoYieldPreferences.m_value, GetPseudoYieldDefinitions());
    CityAI::writeIndexed(out.bytes, m_bestSlotPolicyValues.m_value, GetGovernmentSlotDefinitions());
    writeAnalysis(out, m_civicAnalyzers.m_value, GetCivicDefinitions());
    writeAnalysis(out, m_policyAnalyzers.m_value, GetPolicyDefinitions());
    writeAnalysis(out, m_resolutionAnalyzers.m_value, GetResolutionDefinitions());
    CityAI::writeIndexed(out.bytes, m_govtValues.m_value, GetGovernmentDefinitions());
    CityAI::writeRows(out, m_rockbandAnalyzers.m_value);
    out << m_greatWorkManager.m_value;
    CityAI::writeValues(out.bytes, m_nationalParkSpots.m_value);
    CityAI::put(out.bytes, m_numNaturalists.m_value, m_mustChangePolicies.m_value);
}

void CultureAi::readState(Serialization::IStream& in) {
    using namespace Serialization;
    using namespace GameCore::Definitions;
    CityAI::requireDefinitions();
    auto* player = readOwner(in.bytes, 15);
    auto* game = Context::Globals::GetGame();
    if (!game || !game->HasGlobalAi()) throw std::logic_error("missing culture AI game");
    if (player->culture_ai != this || (!m_player.IsNULL() && !boundTo(*player)) ||
        (player->ai_control && player->ai_control->owner && player->ai_control->owner != player))
        throw std::runtime_error("foreign culture AI");
    Uninitialize();
    struct PendingLoad {
        GameCore::AI::CultureAi* receiver;
        ~PendingLoad() { if (receiver) receiver->Uninitialize(); }
    } pending{this};
    m_player = player;
    unsigned count;
    CityAI::get(in.bytes, count);
    for (unsigned i = 0; i < count; ++i)
        in >> m_managedContracts.m_value.emplace_back(*player->game);
    in >> m_boostManager.m_value;
    if (!m_boostManager.m_value.boundTo(*player)) throw std::runtime_error("foreign culture boosts");
    CityAI::get(in.bytes, m_doneOffTurn.m_value);
    InitArchive();
    InitializeLists();
    CityAI::readIndexed(in.bytes, m_congressPseudoYieldPreferences.m_value, GetPseudoYieldDefinitions());
    CityAI::readIndexed(in.bytes, m_pseudoYieldPreferences.m_value, GetPseudoYieldDefinitions());
    CityAI::readIndexed(in.bytes, m_bestSlotPolicyValues.m_value, GetGovernmentSlotDefinitions());
    readAnalysis(in, m_civicAnalyzers.m_value, GetCivicDefinitions());
    readAnalysis(in, m_policyAnalyzers.m_value, GetPolicyDefinitions());
    readAnalysis(in, m_resolutionAnalyzers.m_value, GetResolutionDefinitions());
    CityAI::readIndexed(in.bytes, m_govtValues.m_value, GetGovernmentDefinitions());
    CityAI::readRows(in, m_rockbandAnalyzers.m_value);
    m_greatWorkManager.m_value.Initialize(player);
    in >> m_greatWorkManager.m_value;
    CityAI::readValues(in.bytes, m_nationalParkSpots.m_value);
    CityAI::get(in.bytes, m_numNaturalists.m_value, m_mustChangePolicies.m_value);
    m_threadedCivicAnalyzer.ResetTurn();
    m_threadedPolicyAnalyzer.ResetTurn();
    m_threadedResolutionAnalyzer.ResetTurn();
    m_threadedRockbandAnalyzer.ResetTurn();
    pending.receiver = nullptr;
}

} // namespace GameCore::AI
