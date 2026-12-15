#include "Serialization/EconomicAIStream.hpp"

#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/Governors.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Techs.hpp"
#include "Simulation/CityAIStream.hpp"

namespace Serialization {
namespace {
using namespace GameCore;
using namespace GameCore::Definitions;
using namespace CityAI;

Player::Instance* owner(std::istream& in, bool nullable = false) {
    int id;
    get(in, id);
    if (nullable && id == -1) return nullptr;
    if (unsigned(id) >= 64) throw std::runtime_error("invalid AI player");
    auto& player = Context::Globals::GetPlayer(PlayerTypes{id});
    if (player.GetID() != id || !player.game) throw std::runtime_error("unbound AI player");
    return &player;
}

void writeAnalyses(OStream& stream, const auto& rows, const auto& definitions) {
    if (rows.size() != definitions.GetCount()) throw std::logic_error("missing AI analysis rows");
    WriteIndexHashArray(stream.bytes, rows.data(), definitions,
        [&](std::ostream&, const auto& row) { stream << row; });
}

void readAnalyses(IStream& stream, auto& rows, const auto& definitions, const Player::Instance* player,
                  auto getPlayer) {
    if (rows.size() != definitions.GetCount()) throw std::logic_error("missing AI analysis storage");
    ReadIndexHashArray(stream.bytes, rows.data(), definitions, [&](std::istream&, auto& row) {
        stream >> row;
        if (getPlayer(row) && getPlayer(row) != player) throw std::runtime_error("foreign AI analysis");
    });
}

void readContracts(IStream& stream, auto& rows, Player::Instance& player) {
    unsigned count;
    get(stream.bytes, count);
    rows.clear();
    for (unsigned i = 0; i < count; ++i) stream >> rows.emplace_back(*player.game);
}
} // namespace

// Linux XP2 RVA 0x21b4770
OStream& operator<<(OStream& stream, const GameCore::AI::Trade::Player& trade) {
    if (!trade.m_player) throw std::logic_error("unbound economic trade AI");
    CityAI::put(stream.bytes, 3, trade.m_player->GetID(), trade.m_controlId);
    WriteIndexToHash(stream.bytes, unsigned(trade.m_bestTechDrivenRoad), GameCore::Definitions::GetRouteDefinitions());
    CityAI::put(stream.bytes, trade.m_turnsSinceRailroadTree);
    return stream;
}

// Linux XP2 RVA 0x21b47e0
IStream& operator>>(IStream& stream, GameCore::AI::Trade::Player& trade) {
    CityAI::version(stream.bytes, 3);
    trade.m_player = owner(stream.bytes);
    CityAI::get(stream.bytes, trade.m_controlId);
    trade.m_bestTechDrivenRoad = GameCore::RouteTypes{ReadHashToIndex(stream.bytes, GameCore::Definitions::GetRouteDefinitions())};
    CityAI::get(stream.bytes, trade.m_turnsSinceRailroadTree);
    trade.m_Initialized = true;
    return stream;
}

// Linux XP2 RVA 0x20a30f0
OStream& operator<<(OStream& stream, const GameCore::AI::Economic& ai) {
    ai.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x20a3240
IStream& operator>>(IStream& stream, GameCore::AI::Economic& ai) {
    ai.Read(stream);
    return stream;
}

// Linux XP2 RVA 0x2115780
OStream& operator<<(OStream& stream, const GameCore::AI::GovernorAnalysis& row) {
    CityAI::put(stream.bytes, 4, row.m_player ? row.m_player->GetID() : -1);
    WriteIndexToHash(stream.bytes, unsigned(row.m_governor), GameCore::Definitions::GetGovernorDefinitions());
    CityAI::writeValues(stream.bytes, row.m_cityIds);
    CityAI::writeValues(stream.bytes, row.m_values);
    return stream;
}

// Linux XP2 RVA 0x2115810
IStream& operator>>(IStream& stream, GameCore::AI::GovernorAnalysis& row) {
    CityAI::version(stream.bytes, 4);
    row.m_player = owner(stream.bytes, true);
    row.m_governor = GameCore::GovernorTypes{ReadHashToIndex(stream.bytes, GameCore::Definitions::GetGovernorDefinitions())};
    CityAI::readValues(stream.bytes, row.m_cityIds);
    CityAI::readValues(stream.bytes, row.m_values);
    if (row.m_cityIds.size() != row.m_values.size()) throw std::runtime_error("unequal governor city and value counts");
    return stream;
}

// Linux XP2 RVA 0x21159c0
OStream& operator<<(OStream& stream, const GameCore::AI::GovernorPromotionAnalysis& row) {
    CityAI::put(stream.bytes, 2, row.m_player ? row.m_player->GetID() : -1);
    WriteIndexToHash(stream.bytes, unsigned(row.m_promotion), GameCore::Definitions::GetGovernorPromotionDefinitions());
    CityAI::put(stream.bytes, unsigned(row.m_forGovernors.size()));
    for (auto id : row.m_forGovernors)
        WriteIndexToHash(stream.bytes, unsigned(id), GameCore::Definitions::GetGovernorDefinitions());
    CityAI::put(stream.bytes, row.m_value);
    return stream;
}

// Linux XP2 RVA 0x2115a50
IStream& operator>>(IStream& stream, GameCore::AI::GovernorPromotionAnalysis& row) {
    CityAI::version(stream.bytes, 2);
    row.m_player = owner(stream.bytes, true);
    row.m_promotion = GameCore::GovernorPromotionTypes{ReadHashToIndex(stream.bytes, GameCore::Definitions::GetGovernorPromotionDefinitions())};
    unsigned count;
    CityAI::get(stream.bytes, count);
    row.m_forGovernors.clear();
    for (unsigned i = 0; i < count; ++i)
        row.m_forGovernors.push_back(GameCore::GovernorTypes{ReadHashToIndex(stream.bytes, GameCore::Definitions::GetGovernorDefinitions())});
    CityAI::get(stream.bytes, row.m_value);
    return stream;
}

// Linux XP2 RVA 0x2115ba0
OStream& operator<<(OStream& stream, const GameCore::AI::Governors& ai) {
    CityAI::requireDefinitions();
    CityAI::put(stream.bytes, 3, ai.m_player.IsNULL() ? -1 : ai.m_player->GetID());
    ai.writeAnalyses(stream);
    return stream;
}

// Linux XP2 RVA 0x2115c40
IStream& operator>>(IStream& stream, GameCore::AI::Governors& ai) {
    CityAI::requireDefinitions();
    CityAI::version(stream.bytes, 3);
    auto* player = owner(stream.bytes, true);
    if (!player) player = ai.m_player.edit();
    if (!player || GameCore::AI::Governors::Find(*player) != &ai)
        throw std::runtime_error("foreign governor AI");
    try {
        ai.Bind(*player);
        ai.readAnalyses(stream);
    } catch (...) {
        ai.Uninitialize();
        throw;
    }
    return stream;
}

// Linux XP2 RVA 0x2183b10
OStream& operator<<(OStream& stream, const GameCore::AI::TechTreeAnalysis& row) {
    if (!row.m_player) throw std::logic_error("unbound technology analysis");
    const auto& techs = GameCore::Definitions::GetTechnologyDefinitions();
    CityAI::put(stream.bytes, 3);
    WriteIndexToHash(stream.bytes, unsigned(row.m_tech), techs);
    WriteIndexToHash(stream.bytes, unsigned(row.m_nextTech), techs);
    CityAI::put(stream.bytes, row.m_player->GetID(), row.m_turnsToResearch, row.m_value, row.m_fullValue,
                row.m_hasTech, row.m_isRepeatable, row.m_hasBoost, row.m_isLeaf);
    return stream;
}

// Linux XP2 RVA 0x2183be0
IStream& operator>>(IStream& stream, GameCore::AI::TechTreeAnalysis& row) {
    CityAI::version(stream.bytes, 3);
    const auto& techs = GameCore::Definitions::GetTechnologyDefinitions();
    row.m_tech = GameCore::TechTypes{ReadHashToIndex(stream.bytes, techs)};
    row.m_nextTech = GameCore::TechTypes{ReadHashToIndex(stream.bytes, techs)};
    row.m_player = owner(stream.bytes);
    CityAI::get(stream.bytes, row.m_turnsToResearch, row.m_value, row.m_fullValue,
                row.m_hasTech, row.m_isRepeatable, row.m_hasBoost, row.m_isLeaf);
    return stream;
}

// Linux XP2 RVA 0x1fc9580
OStream& operator<<(OStream& stream, const GameCore::AI::BoostManager& boosts) {
    if (!boosts.m_player) throw std::logic_error("unbound boost manager");
    CityAI::put(stream.bytes, 1, boosts.m_player->GetID(), boosts.m_allowedActiveBoosts, unsigned(boosts.m_managedBoosts.size()));
    for (const auto& row : boosts.m_managedBoosts)
        CityAI::put(stream.bytes, row.BehaviorTreeControlId, row.BoostUniquenessHash);
    return stream;
}

// Linux XP2 RVA 0x1fc9630
IStream& operator>>(IStream& stream, GameCore::AI::BoostManager& boosts) {
    CityAI::version(stream.bytes, 1);
    auto* player = owner(stream.bytes);
    if (boosts.m_player && boosts.m_player != player) throw std::runtime_error("foreign boost manager");
    unsigned allowed, count;
    CityAI::get(stream.bytes, allowed, count);
    if (allowed > 65536) throw std::runtime_error("invalid boost capacity");
    boosts.Uninitialize();
    for (unsigned i = 0; i < count; ++i) {
        auto& row = boosts.m_managedBoosts.emplace_back();
        CityAI::get(stream.bytes, row.BehaviorTreeControlId, row.BoostUniquenessHash);
    }
    boosts.Initialize(player, allowed);
    return stream;
}

// Linux XP2 RVA 0x2183d00
OStream& operator<<(OStream& stream, const GameCore::AI::Research& ai) {
    ai.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x2183e20
IStream& operator>>(IStream& stream, GameCore::AI::Research& ai) {
    ai.Read(stream);
    return stream;
}
} // namespace Serialization

namespace GameCore::AI {

// Linux XP2 RVA 0x20a3110
void Economic::Write(Serialization::OStream& stream) const {
    using namespace Serialization::CityAI;
    requireDefinitions();
    if (!m_player || m_tradeManager.m_value.m_player != m_player) throw std::logic_error("unbound economic AI");
    auto& out = stream.bytes;
    put(out, 4u, m_player->GetID(), m_currentBalance.m_value, m_cityIncome.m_value, m_religiousIncome.m_value,
        m_diplomaticIncome.m_value, m_percentageBonusesIncome.m_value, m_cityExpenses.m_value,
        m_turnsWithNegativeIncome.m_value, m_totalSavingWeight.m_value);
    writeValues(out, m_savingWeights.m_value);
    writeValues(out, m_savings.m_value);
    writeIndexed(out, m_yieldPriorityBoost.m_value, Definitions::GetYieldDefinitions());
    writeRows(stream, m_managedContracts.m_value);
    stream << m_tradeManager.m_value;
}

// Linux XP2 RVA 0x20a3260
void Economic::Read(Serialization::IStream& stream) {
    using namespace Serialization::CityAI;
    requireDefinitions();
    auto& in = stream.bytes;
    version(in, 4);
    auto* player = Serialization::owner(in);
    if (!player->GetCityManager() || &player->GetEconomicAI() != this || (m_player && m_player != player))
        throw std::runtime_error("foreign economic AI");
    auto* timeline = people;
    Uninitialize();
    try {
        get(in, m_currentBalance.edit(), m_cityIncome.edit(), m_religiousIncome.edit(), m_diplomaticIncome.edit(),
            m_percentageBonusesIncome.edit(), m_cityExpenses.edit());
        m_player = player;
        m_doneOffTurn = false;
        if (!player->game->IsBarbarian(player->GetID())) InitializeSignals();
        InitArchive();
        get(in, m_turnsWithNegativeIncome.edit(), m_totalSavingWeight.edit());
        readValues(in, m_savingWeights.edit());
        unsigned count;
        get(in, count);
        if (count > 4) throw std::runtime_error("too many savings accounts");
        m_savings.edit().resize(count);
        for (auto& amount : m_savings.edit()) get(in, amount);
        const auto accounts = unsigned(SAVINGS_TYPE::NUM_SAVINGS_ACCOUNTS);
        if (m_savingWeights.m_value.size() != m_savings.m_value.size() ||
            (!m_savings.m_value.empty() && m_savings.m_value.size() != accounts))
            throw std::runtime_error("invalid savings accounts");
        const auto& yields = Definitions::GetYieldDefinitions();
        m_yieldPriorityBoost.edit().assign(yields.GetCount(), FixedPoint{});
        readIndexed(in, m_yieldPriorityBoost.edit(), yields);
        Serialization::readContracts(stream, m_managedContracts.edit(), *player);
        stream >> m_tradeManager.edit();
        if (tradeManager().m_player != player) throw std::runtime_error("foreign economic trade AI");
        goldYield = YieldTypes{yields.FindIndex("YIELD_GOLD")};
        people = player->game->components ? Game::GreatPeople::Get(*player->game->components) : timeline;
        if (player->game->IsMinor(player->GetID()) && (m_savings.m_value.size() != accounts ||
            !m_totalSavingWeight.m_value || int(goldYield) < 0 || !people))
            throw std::runtime_error("missing city-state savings inputs");
        m_Initialized = true;
    } catch (...) {
        m_Initialized = true;
        Uninitialize();
        people = timeline;
        throw;
    }
}

// Linux XP2 RVA 0x20a3f70
void Economic::InitArchive() {
    m_syncArchive.SetID(m_player->IsParticipant()
        ? Player::ComponentID{PlayerTypes{m_player->GetID()}, 0, Player::ComponentID::AI_ECONOMIC}.GetBits()
        : UINT32_MAX);
}

// Linux XP2 RVA 0x20a4280
void Economic::InitializePostLoad() {
    for (auto& contract : m_managedContracts.edit()) contract.InitializePostLoad();
}

void Governors::writeAnalyses(Serialization::OStream& stream) const {
    Serialization::CityAI::put(stream.bytes, m_doneOffTurn.m_value);
    Serialization::writeAnalyses(stream, m_governorAnalyzers.m_value.get(), Definitions::GetGovernorDefinitions());
    Serialization::writeAnalyses(stream, m_governorPromotionAnalyzers.m_value.get(), Definitions::GetGovernorPromotionDefinitions());
}

void Governors::readAnalyses(Serialization::IStream& stream) {
    Serialization::CityAI::get(stream.bytes, m_doneOffTurn.edit());
    auto& governors = m_governorAnalyzers.edit();
    governors.Reset();
    Serialization::readAnalyses(stream, governors.edit(), Definitions::GetGovernorDefinitions(), m_player.get(),
        [](const auto& row) { return row.m_player; });
    auto& promotions = m_governorPromotionAnalyzers.edit();
    promotions.Reset();
    Serialization::readAnalyses(stream, promotions.edit(), Definitions::GetGovernorPromotionDefinitions(), m_player.get(),
        [](const auto& row) { return row.m_player; });
}

// Linux XP2 RVA 0x2183d20
void Research::Write(Serialization::OStream& stream) const {
    using namespace Serialization::CityAI;
    requireDefinitions();
    if (!m_pPlayer) throw std::logic_error("unbound research AI");
    auto& out = stream.bytes;
    const auto& techs = Definitions::GetTechnologyDefinitions();
    put(out, 4u, m_pPlayer->GetID());
    Serialization::WriteIndexToHash(out, unsigned(m_researchTarget.m_value), techs);
    writeIndexed(out, m_turnsToResearchUnit.m_value, Definitions::GetUnitDefinitions());
    writeIndexed(out, m_favoredTechs.m_value.get(), techs);
    Serialization::writeAnalyses(stream, m_treeAnalysis.m_value, techs);
    put(out, m_doneOffTurn.m_value);
    writeRows(stream, m_managedContracts.m_value);
    stream << m_boostManager.m_value;
    put(out, m_turnsRemainingOnCurrentResearch.m_value);
}

// Linux XP2 RVA 0x2183e40
void Research::Read(Serialization::IStream& stream) {
    using namespace Serialization::CityAI;
    requireDefinitions();
    auto& in = stream.bytes;
    version(in, 4);
    auto* player = Serialization::owner(in);
    if (player->research_ai != this || (m_pPlayer && m_pPlayer != player))
        throw std::runtime_error("foreign research AI");
    Uninitialize();
    m_treeAnalysis.edit().clear();
    m_techModifiers.clear();
    m_pPlayer = player;
    try {
        InitializeLists(player);
        const auto& techs = Definitions::GetTechnologyDefinitions();
        m_researchTarget.edit() = TechTypes{Serialization::ReadHashToIndex(in, techs)};
        readIndexed(in, m_turnsToResearchUnit.edit(), Definitions::GetUnitDefinitions());
        auto& favored = m_favoredTechs.edit();
        favored.Reset();
        readIndexed(in, favored.edit(), techs);
        Serialization::readAnalyses(stream, m_treeAnalysis.edit(), techs, player,
            [](const auto& row) { return row.m_player; });
        m_treeAnalyzer.SetUpdated();
        get(in, m_doneOffTurn.edit());
        Serialization::readContracts(stream, m_managedContracts.edit(), *player);
        stream >> m_boostManager.edit();
        get(in, m_turnsRemainingOnCurrentResearch.edit());
        InitArchive();
        m_Initialized = true;
    } catch (...) {
        m_Initialized = true;
        Uninitialize();
        throw;
    }
}

// Linux XP2 RVA 0x21871b0
void Research::InitializePostLoad() {
    for (auto& contract : m_managedContracts.edit()) contract.InitializePostLoad();
}
} // namespace GameCore::AI
