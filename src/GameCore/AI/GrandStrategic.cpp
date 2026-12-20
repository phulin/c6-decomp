#include "Simulation/CityAIStream.hpp"
#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "Simulation/Diplomacy/DiplomacyState.hpp"
#include "GameCore/Definition/Agenda.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/CommemorationType.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Strategy.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/IndexSerializer/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Message/Functions.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/City/Instance.hpp"
#include "Simulation/FoundCity/CityHexspace.hpp"
#include "Simulation/YieldIndexList.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/Player/Signals/Collectors.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/SettlementPreference.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameEffects/Modifiers/DynamicModifier.hpp"
#include "GameCore/AI/Religious.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Game/GreatPeople/Grants.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Stats.hpp"
#include <algorithm>
#include <cmath>

namespace Serialization {
namespace CityAI {

GameCore::Player::Instance& strategicOwner(int id) {
    if (unsigned(id) >= 64) throw std::runtime_error("invalid strategic AI player");
    auto& player = GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes{id});
    if (player.GetID() != id || !player.game) throw std::runtime_error("unbound strategic AI player");
    return player;
}

// Supply the nested site and scratch operators to RegionEvaluator's stream template.
struct RegionOutput {
    OStream& stream;
    RegionOutput& operator<<(Simulation::MessageStream::Scalar auto value) {
        put(stream.bytes, value);
        return *this;
    }
    RegionOutput& operator<<(const std::vector<GameCore::AI::CitySettleSiteEvaluation>& sites) {
        writeRows(stream, sites);
        return *this;
    }
    RegionOutput& operator<<(const GameCore::AI::PlotEvaluation& plot) {
        stream << plot;
        return *this;
    }
};

struct RegionInput {
    IStream& stream;
    RegionInput& operator>>(Simulation::MessageStream::Scalar auto& value) {
        get(stream.bytes, value);
        return *this;
    }
    RegionInput& operator>>(std::vector<GameCore::AI::CitySettleSiteEvaluation>& sites) {
        readRows(stream, sites);
        return *this;
    }
    RegionInput& operator>>(GameCore::AI::PlotEvaluation& plot) {
        stream >> plot;
        return *this;
    }
};

} // namespace CityAI

// Linux XP2 RVA 0x211e160
OStream& operator<<(OStream& out, const GameCore::AI::GrandStrategic& ai) {
    ai.Write(out);
    return out;
}

// Linux XP2 RVA 0x211e290
IStream& operator>>(IStream& in, GameCore::AI::GrandStrategic& ai) {
    ai.Read(in);
    return in;
}

// Linux XP2 RVA 0x211e900
OStream& operator<<(OStream& out, const GameCore::AI::CitySettleSiteEvaluation& site) {
    CityAI::put(out.bytes, 1u, site.Location, site.Score);
    return out;
}

// Linux XP2 RVA 0x211e950
IStream& operator>>(IStream& in, GameCore::AI::CitySettleSiteEvaluation& site) {
    CityAI::version(in.bytes, 1);
    CityAI::get(in.bytes, site.Location, site.Score);
    return in;
}

// Linux XP2 RVA 0x211e990
OStream& operator<<(OStream& out, const GameCore::AI::CityPlanner& planner) {
    if (!planner.m_player) throw std::logic_error("unbound city planner");
    CityAI::put(out.bytes, 2u, planner.m_player->GetID(), planner.m_expansionScore, planner.m_turnsSinceCityFounding);
    return out;
}

// Linux XP2 RVA 0x211e9f0
IStream& operator>>(IStream& in, GameCore::AI::CityPlanner& planner) {
    CityAI::version(in.bytes, 2);
    int id;
    CityAI::get(in.bytes, id);
    planner.Initialize(&CityAI::strategicOwner(id));
    CityAI::get(in.bytes, planner.m_expansionScore, planner.m_turnsSinceCityFounding);
    return in;
}

// Linux XP2 RVA 0x2191b90
OStream& operator<<(OStream& out, const GameCore::AI::PlotEvaluation& plot) {
    using namespace GameCore::Definitions;
    CityAI::put(out.bytes, 5, plot.Location, plot.MyNearestCity, plot.NearestEnemyCity, plot.Danger,
                plot.CulturalPressure, plot.IsCoastal, plot.HasFreshWater, plot.IsValid,
                plot.NewResourcesInInnerRing, plot.PlotScore);
    CityAI::writeIndexed(out.bytes, plot.InnerRingYield.get(), GetYieldDefinitions());
    CityAI::writeIndexed(out.bytes, plot.FullCityYield.get(), GetYieldDefinitions());
    CityAI::writeIndexed(out.bytes, plot.NumTerrains.get(), GetTerrainDefinitions());
    CityAI::writeIndexed(out.bytes, plot.NumResourcesInnerRing, GetResourceDefinitions());
    CityAI::writeIndexed(out.bytes, plot.NumResources, GetResourceDefinitions());
    CityAI::writeIndexed(out.bytes, plot.NumFeatures, GetFeatureDefinitions());
    return out;
}

// Linux XP2 RVA 0x2191cd0
IStream& operator>>(IStream& in, GameCore::AI::PlotEvaluation& plot) {
    using namespace GameCore::Definitions;
    CityAI::version(in.bytes, 5);
    CityAI::get(in.bytes, plot.Location, plot.MyNearestCity, plot.NearestEnemyCity, plot.Danger,
                plot.CulturalPressure, plot.IsCoastal, plot.HasFreshWater, plot.IsValid,
                plot.NewResourcesInInnerRing, plot.PlotScore);
    GameCore::IndexSerializer::YieldTypes_ReadArray(in, plot.InnerRingYield, true);
    GameCore::IndexSerializer::YieldTypes_ReadArray(in, plot.FullCityYield, true);
    plot.NumTerrains.Reset();
    CityAI::readIndexed(in.bytes, plot.NumTerrains.edit(), GetTerrainDefinitions());
    plot.NumResourcesInnerRing.assign(GetResourceDefinitions().GetCount(), 0);
    plot.NumResources.assign(GetResourceDefinitions().GetCount(), 0);
    plot.NumFeatures.assign(GetFeatureDefinitions().GetCount(), 0);
    CityAI::readIndexed(in.bytes, plot.NumResourcesInnerRing, GetResourceDefinitions());
    CityAI::readIndexed(in.bytes, plot.NumResources, GetResourceDefinitions());
    CityAI::readIndexed(in.bytes, plot.NumFeatures, GetFeatureDefinitions());
    return in;
}

// Linux XP2 RVA 0x21bcce0
OStream& operator<<(OStream& out, const GameCore::AI::UnitProduction& units) {
    if (!units.m_player) throw std::logic_error("unbound unit production");
    CityAI::put(out.bytes, 1, units.m_player->GetID());
    CityAI::writeRows(out, units.m_offenseUnits);
    CityAI::put(out.bytes, units.m_hasTargets);
    return out;
}

// Linux XP2 RVA 0x21bcd40
IStream& operator>>(IStream& in, GameCore::AI::UnitProduction& units) {
    CityAI::version(in.bytes, 1);
    int id;
    CityAI::get(in.bytes, id);
    units.m_player = &CityAI::strategicOwner(id);
    CityAI::readRows(in, units.m_offenseUnits);
    CityAI::get(in.bytes, units.m_hasTargets);
    units.incomplete = false;
    return in;
}

// Linux XP2 RVA 0x21d7fe0
OStream& operator<<(OStream& out, const GameCore::AI::VictoryStrategy& victory) {
    using namespace GameCore::Definitions;
    CityAI::put(out.bytes, 4u, victory.m_player.IsNULL() ? -1 : victory.m_player->GetID());
    const auto& strategies = GetStrategyDefinitions();
    CityAI::writeIndexed(out.bytes, victory.m_pursuingStrategies, strategies);
    CityAI::writeIndexed(out.bytes, victory.m_forbiddenStrategies, strategies);
    CityAI::writeIndexed(out.bytes, victory.m_mustChangeState, strategies);
    CityAI::writeIndexed(out.bytes, victory.m_meetsExclusiveCondition, strategies);
    CityAI::writeIndexed(out.bytes, victory.m_nextTurnChangeAllowed, strategies);
    CityAI::writeIndexed(out.bytes, victory.m_yieldPriorities, GetYieldDefinitions());
    // XP2 keys both priority arrays with the normal yield catalog.
    CityAI::writeIndexed(out.bytes, victory.m_pseudoYieldPriorities, GetYieldDefinitions());
    return out;
}

// Linux XP2 RVA 0x21d8170
IStream& operator>>(IStream& in, GameCore::AI::VictoryStrategy& victory) {
    using namespace GameCore::Definitions;
    CityAI::version(in.bytes, 4);
    int id;
    CityAI::get(in.bytes, id);
    if (id != -1) {
        victory.m_player = &CityAI::strategicOwner(id);
        victory.InitializeLists(victory.m_player.edit());
    }
    const auto& strategies = GetStrategyDefinitions();
    CityAI::readIndexed(in.bytes, victory.m_pursuingStrategies, strategies);
    CityAI::readIndexed(in.bytes, victory.m_forbiddenStrategies, strategies);
    CityAI::readIndexed(in.bytes, victory.m_mustChangeState, strategies);
    CityAI::readIndexed(in.bytes, victory.m_meetsExclusiveCondition, strategies);
    CityAI::readIndexed(in.bytes, victory.m_nextTurnChangeAllowed, strategies);
    CityAI::readIndexed(in.bytes, victory.m_yieldPriorities, GetYieldDefinitions());
    CityAI::readIndexed(in.bytes, victory.m_pseudoYieldPriorities, GetYieldDefinitions());
    return in;
}

} // namespace Serialization

namespace Simulation::Regions {

void KnownRegions::insert(unsigned int id) {
    // _Hashval (0x21b2c20) hashes the four bytes of the ID via 0x20ea2e0.
    const auto bucket = [&](unsigned int key) {
        return Simulation::Modifiers::HashSequence({reinterpret_cast<const char*>(&key), sizeof key}) &
               (heads.size() - 1);
    };
    const auto index = bucket(id);
    auto& head = heads[index];
    for (auto it = head; it != ids.end() && bucket(*it) == index; ++it)
        if (*it == id) return;

    // _Insert (0x21b2ad0) appends new buckets and prepends collisions.
    head = ids.insert(head, id);
    if (ids.size() <= heads.size()) return;

    // _Check_size and _Reinsert (0x21b2e10, 0x21b2ff0) replay the current list.
    heads.assign(heads.size() * (heads.size() < 512 ? 8 : 2), ids.end());
    std::list<unsigned int> previous;
    previous.splice(previous.end(), ids);
    while (!previous.empty()) {
        auto it = previous.begin();
        auto& position = heads[bucket(*it)];
        ids.splice(position, previous, it);
        position = it;
    }
}

} // namespace Simulation::Regions

namespace GameCore::AI {

// Linux XP2 RVA 0x2127af0
void RegionEvaluator<CitySettleSiteEvaluation, PlotEvaluation>::Initialize(
    PlayerTypes owner, IDType id, EvalFcn evaluate, InitFcn initialize) {
    player = int(owner);
    region = id;
    evaluator = evaluate;
    if (const auto* entry = Context::Globals::GetMap()->GetRegions().Get(id)) {
        sites.resize(entry->GetPlotCount());
        if (initialize) initialize(Scratchpad());
    }
    has_location = complete = false;
}

// Linux XP2 RVA 0x212cc50
void RegionEvaluator<CitySettleSiteEvaluation, PlotEvaluation>::Execute(std::uint32_t) {
    Scan(sites, has_location, complete, [&](auto accept) {
        if (region == UINT32_MAX || !evaluator) return;
        const auto& map = *Context::Globals::GetMap();
        for (unsigned i = 0; i < map.grid.GetPlotCount(); ++i) {
            if (!map.grid.GetPlot(i)) continue;
            const auto plot = map.View(i);
            const auto* entry = plot.GetRegion();
            if (!entry || entry->GetID() != region) continue;
            if (!accept([&](CitySettleSiteEvaluation& site) {
                return evaluator(&plot, site, Scratchpad());
            })) break;
        }
    });
}

namespace {
bool cityTurns(Player::Instance& player) {
    const auto* manager = player.GetCityManager();
    return manager && manager->IsInitialized();
}

bool autonomousStrategy(const Player::Instance& owner) {
    if (!owner.game) return false;
    const auto& slot = owner.game->config.GetPlayerConfiguration(owner.GetID());
    return !slot.IsHuman() && (slot.IsMinor() || slot.level == Simulation::Initialization::barbarian ||
                              owner.IsFreeCities(owner.game->config));
}
}

void GrandStrategic::bind(Player::Instance& owner) {
    m_pPlayer = &owner;
    owner.grand_strategic_ai = this;
    auto* game = Context::Globals::GetGame();
    if (autonomousStrategy(owner) && game && game->HasGlobalAi() && game->GetGlobalAi().IsInitialized() &&
        Context::Globals::GetContext() && Context::Globals::GetDefinitions()) {
        Initialize(&owner);
    } else {
        m_settlementValues.clear();
        if (Context::Globals::GetContext() && Context::Globals::GetDefinitions())
            m_settlementValues.resize(Definitions::GetSettlementPreferenceDefinitions().GetCount());
        m_unitProduction.Initialize(&owner);
        m_doneIslandCheck.m_value = m_isOnIsland.m_value = false;
        GetCityPlanner().m_player = &owner;
        m_unitProduction.Reset();
    }
}

// Linux XP2 RVA 0x1fe2950
bool GrandStrategic::IsProjectFavored(GameCore::ProjectTypes project) const {
    const auto index = static_cast<unsigned>(project);
    return index < m_favoredProjects.size() && m_favoredProjects[index] > 0;
}

// Linux XP2 RVA 0x1fe3fc0
GameCore::AI::CityPlanner & GrandStrategic::GetCityPlanner() {
    return m_cityPlanner.edit();
}

// Linux XP2 RVA 0x1fe4760
GameCore::AI::UnitProduction & GrandStrategic::GetUnitProduction() {
    return m_unitProduction;
}

// Linux XP2 RVA 0x200dc10
int GrandStrategic::GetUnitPriorityBoost(GameCore::UnitTypes unit) const {
    return m_unitPriorityBoost.at(static_cast<unsigned>(unit));
}

// Linux XP2 RVA 0x20def80
const GameCore::AI::UnitProduction & GrandStrategic::GetUnitProduction() const {
    return m_unitProduction;
}

// Linux XP2 RVA 0x210a6c0
GrandStrategic::SettlementValues& GrandStrategic::EditSettlementValues() {
    return m_settlementValues;
}

// Linux XP2 RVA 0x210b410
GrandStrategic::Preferences& GrandStrategic::EditFavoredAgendas() {
    return m_favoredAgendas;
}

// Linux XP2 RVA 0x210e3c0
GrandStrategic::Preferences& GrandStrategic::EditFavoredProjects() {
    return m_favoredProjects;
}

// Linux XP2 RVA 0x210f2a0
::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0>>& GrandStrategic::GetPseudoyieldPriorityBoosts() {
    return m_pseudoYieldPriorityBoost.edit();
}

// Linux XP2 RVA 0x2110130
::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0>>& GrandStrategic::GetYieldPriorityBoosts() {
    return m_yieldPriorityBoost;
}

// Linux XP2 RVA 0x2110eb0
YieldIndexList<FixedPointT<8>>::Storage& GrandStrategic::GetYieldSensitivities() {
    return m_yieldSensitivity.edit();
}

// Linux XP2 RVA 0x2112870
GrandStrategic::Preferences& GrandStrategic::EditFavoredCommemorations() {
    return m_favoredCommemorations;
}

// Linux XP2 RVA 0x211e180
void GrandStrategic::Write(Serialization::OStream& stream) const {
    using namespace Serialization::CityAI;
    requireDefinitions();
    if (!m_pPlayer) throw std::logic_error("unbound strategic AI");
    auto& out = stream.bytes;
    put(out, 12u, m_pPlayer->GetID());
    stream << m_cityPlanner.m_value;
    writeValues(out, m_primaryRegions.m_value);
    writeValues(out, m_expansionRegions.m_value);
    writeValues(out, m_tertiaryRegions.m_value);
    put(out, unsigned(m_settleCities.m_value.size()));
    RegionOutput output{stream};
    for (const auto& job : m_settleCities.m_value) job.Write(output);
    put(out, m_doneIslandCheck.m_value, m_isOnIsland.m_value, m_commemorateEra.m_value);
    stream << m_victoryManager.m_value;
    writeIndexed(out, m_pseudoYieldPriorityBoost.get(), Definitions::GetPseudoYieldDefinitions());
    writeIndexed(out, m_pseudoYieldAdjustments.get(), Definitions::GetPseudoYieldDefinitions());
    stream << m_unitProduction;
    writeIndexed(out, m_yieldSensitivityBoost.m_value.get(), Definitions::GetYieldDefinitions());
}

// Linux XP2 RVA 0x211e2b0
void GrandStrategic::Read(Serialization::IStream& stream) {
    using namespace Serialization::CityAI;
    requireDefinitions();
    auto& in = stream.bytes;
    version(in, 12);
    int id;
    get(in, id);
    auto& player = strategicOwner(id);
    if (player.grand_strategic_ai != this || (m_pPlayer && m_pPlayer != &player))
        throw std::runtime_error("foreign strategic AI");
    // A truncated reload must not leave a live dispatcher with incomplete jobs.
    struct PendingLoad {
        GrandStrategic* owner;
        ~PendingLoad() { if (owner) owner->Uninitialize(); }
    } pending{this};
    m_pPlayer = &player;
    stream >> m_cityPlanner.m_value;
    if (m_cityPlanner.m_value.m_player != m_pPlayer) throw std::runtime_error("foreign city planner");
    readValues(in, m_primaryRegions.m_value);
    readValues(in, m_expansionRegions.m_value);
    readValues(in, m_tertiaryRegions.m_value);
    unsigned count;
    get(in, count);
    auto& jobs = m_settleCities.m_value;
    jobs.clear();
    RegionInput input{stream};
    for (unsigned i = 0; i < count; ++i) {
        auto& job = jobs.emplace_back();
        job.Read(input);
        if (job.player != id) throw std::runtime_error("foreign settlement job");
    }
    get(in, m_doneIslandCheck.m_value, m_isOnIsland.m_value, m_commemorateEra.m_value);
    stream >> m_victoryManager.edit();
    if (m_victoryManager.m_value.m_player.get() != m_pPlayer) throw std::runtime_error("foreign victory strategy");
    m_pseudoYieldPriorityBoost.Reset();
    readIndexed(in, m_pseudoYieldPriorityBoost.edit(), Definitions::GetPseudoYieldDefinitions());
    m_pseudoYieldAdjustments.Reset({});
    readIndexed(in, m_pseudoYieldAdjustments.edit(), Definitions::GetPseudoYieldDefinitions());
    stream >> m_unitProduction;
    if (m_unitProduction.m_player != m_pPlayer) throw std::runtime_error("foreign unit production");
    auto& boosts = m_yieldSensitivityBoost.edit();
    boosts.Reset({});
    readIndexed(in, boosts.edit(), Definitions::GetYieldDefinitions());

    InitializeSignals();
    InitArchive();
    for (auto& job : m_settleCities.edit()) {
        job.InitializeFromLoad(
            // Linux XP2 RVA 0x2126320
            [this](const Map::Plot::Instance* plot, CitySettleSiteEvaluation& site, PlotEvaluation& scratch) {
                return m_cityPlanner.m_value.EvaluateSettleLocation(plot, site, scratch);
            });
    }
    m_unitProduction.Initialize(m_pPlayer);
    pending.owner = nullptr;
}

// Linux XP2 RVA 0x211fe30
GrandStrategic::GrandStrategic()
    : m_pPlayer(nullptr),
      m_priority("m_priority", m_syncArchive, Control::ControlPriority{4}),
      m_settleCities("m_settleCities", m_syncArchive),
      m_cityPlanner("m_cityPlanner", m_syncArchive),
      m_primaryRegions("m_primaryRegions", m_syncArchive),
      m_expansionRegions("m_expansionRegions", m_syncArchive),
      m_tertiaryRegions("m_tertiaryRegions", m_syncArchive),
      m_doneIslandCheck("m_doneIslandCheck", m_syncArchive, false),
      m_isOnIsland("m_isOnIsland", m_syncArchive, false),
      m_commemorateEra("m_commemorateEra", m_syncArchive, false),
      m_victoryManager("m_victoryManager", m_syncArchive),
      m_yieldSensitivityBoost("m_yieldSensitivityBoost", m_syncArchive) {}

// Linux XP2 RVA 0x21205d0
GrandStrategic::~GrandStrategic() = default;

// Linux XP2 RVA 0x2120740
void GrandStrategic::Initialize(Player::Instance* player) {
    if (!player || !player->game || (m_pPlayer && m_pPlayer != player))
        throw std::invalid_argument("missing or mismatched strategic AI owner");
    m_pPlayer = player;
    m_pseudoYieldPriorityBoost.Initialize({});
    InitArchive();
    if (Context::Globals::GetParameters()) {
        m_unitProduction.Initialize(player);
        m_victoryManager.edit().Initialize(player);
    }
    GetCityPlanner().Initialize(player);
    const auto preference = [&](const char* name) {
        const auto id = unsigned(Types::GetIndex(CitySettlementPreferences(Utilities::MakeHash(name))));
        return id < m_settlementValues.size() ? m_settlementValues[id] : 0;
    };
    const int base = preference("SETTLEMENT_MIN_VALUE_NEEDED");
    const int perCity = preference("SETTLEMENT_ADDITIONAL_VALUE_PER_CITY");
    if (player->GetCities()) GetCityPlanner().ResetExpansionScore(base, perCity);
    m_pseudoYieldAdjustments.Initialize({});
    m_yieldSensitivityBoost.edit().Initialize({});
    m_yieldSensitivity.Initialize({});
    m_doneIslandCheck.edit() = false;
    m_isOnIsland.edit() = false;
    m_commemorateEra.edit() = false;
    InitializeSignals();
}

// Linux XP2 RVA 0x21208b0
void GrandStrategic::InitArchive() {
    using namespace Definitions;
    m_syncArchive.SetID(m_pPlayer->IsParticipant()
        ? Player::ComponentID{PlayerTypes{m_pPlayer->GetID()}, 0, Player::ComponentID::AI_GRANDSTRATEGIC}.GetBits()
        : UINT32_MAX);
    const auto civ = CivilizationTypes{m_pPlayer->GetCivilizationType(m_pPlayer->game->config)};
    if (GlobalAi::HasAiPersonality(m_pPlayer)) {
        // In reduced catalogs individual leader queries can be absent. Keep the
        // leaderless defaults for those lists, including settlement preferences.
        m_favoredAgendas.assign(GetAgendaDefinitions().GetCount(), 0);
        m_favoredCommemorations.assign(GetCommemorationTypeDefinitions().GetCount(), 0);
        m_settlementValues.assign(GetSettlementPreferenceDefinitions().GetCount(), 0);
        m_unitPriorityBoost.assign(GetUnitDefinitions().GetCount(), 0);
        m_yieldPriorityBoost.assign(GetYieldDefinitions().GetCount(), FixedPoint{});
        m_favoredProjects.assign(GetProjectDefinitions().GetCount(), 0);
        m_yieldSensitivity.Reset({});
        const auto leader = GlobalAi::GetLeaderType(m_pPlayer);
        if (leader != LeaderTypes{-1}) {
            auto& ai = Context::Globals::GetGame()->GetGlobalAi();
            const auto* name = GetLeaderDefinitions().At(unsigned(leader))->GetLeaderType();
            const auto apply = [&](auto& handler, auto& list) {
                handler.ExecuteLeaderQuery(list, name, civ, HandicapTypes{m_pPlayer->difficulty});
            };
            apply(ai.GetAgendaHandler(), m_favoredAgendas);
            apply(ai.GetCommemorationsHandler(), m_favoredCommemorations);
            apply(ai.GetCitySettlementHandler(), m_settlementValues);
            apply(ai.GetUnitPriorityHandler(), m_unitPriorityBoost);
            apply(ai.GetYieldBonusHandler(), m_yieldPriorityBoost);
            apply(ai.GetYieldSensitivityHandler(), m_yieldSensitivity.edit());
            apply(ai.GetPseudoYieldBonusHandler(), m_pseudoYieldPriorityBoost.edit());
            apply(ai.GetProjectsHandler(), m_favoredProjects);
        }
    }
    m_scenarioSpecificCommands.clear();
    auto* db = Context::Globals::GetGameplayDatabase();
    if (!db) return;
    std::unique_ptr<Database::IDatabaseQuery1> query(db->Query(
        "SELECT scenario.CommandName, scenario.TargetHeuristic FROM ScenarioSpecificCommand scenario "
        "WHERE scenario.TraitName IN ( SELECT TraitType FROM CivilizationTraits WHERE CivilizationType = ? )", -1));
    const auto* civilization = GetCivilizationDefinitions().Find(unsigned(civ));
    if (!query || !civilization) return;
    query->Bind(1, civilization->GetCivilizationType(), false);
    while (query->Step()) {
        const auto* command = query->GetText(0);
        const auto* target = query->GetText(1);
        m_scenarioSpecificCommands.emplace_back(command ? command : "", target ? target : "");
    }
}

// Linux XP2 RVA 0x2120ea0
void GrandStrategic::InitializeSignals() {
    m_unitProduction.Reset();
    if (!m_pPlayer->player_signals) m_pPlayer->player_signals = std::make_unique<Player::Signals>();
    auto& signals = m_pPlayer->GetSignals();
    // CityManager already dispatches the three turn callbacks in control order.
    // The other subscriptions are independent of control and city ownership.
    if (!cityTurns(*m_pPlayer) && m_pPlayer->ai_control && !m_turnActivatedSignal.get()) {
        m_turnActivatedSignal = signals.turn_activate.SubscribeHandle([this](int priority, bool first) {
            if (!cityTurns(*m_pPlayer)) DoTurnActivate(Control::ControlPriority{priority}, first);
        });
        m_startTurnSignal = signals.start_new_turn.Subscribe([this](Control::ControlPriority priority) {
            return !cityTurns(*m_pPlayer) && autonomousStrategy(*m_pPlayer) && BeginTurn(priority);
        });
        m_offTurnSignal = signals.off_turn_processing.Subscribe([this](ShouldContinueFunction poll) {
            if (cityTurns(*m_pPlayer) || !autonomousStrategy(*m_pPlayer))
                return OffTurnProcessingStatus::NOT_PROCESSED;
            const auto result = DoOffTurn(poll);
            if (result == OffTurnProcessingStatus::PROCESSED_STOP) return result;
            return m_unitProduction.calculationIncomplete() ? OffTurnProcessingStatus::NOT_PROCESSED : result;
        });
    }
    if (!m_playerYieldBonus.get())
        m_playerYieldBonus = signals.YieldBonus.Subscribe(Message::Slot(this, &GrandStrategic::DesiredYieldBonus));
    auto& game = m_pPlayer->game->GetSignals();
    if (!m_cityConverted.get())
        m_cityConverted = game.city_changes_religion.SubscribeHandle([this](City::Instance* city, int from, int to) {
            OnCityConverted(city, ReligionTypes{from}, ReligionTypes{to});
        });
    if (!m_eraChanged.get())
        m_eraChanged = game.game_era_changed.SubscribeHandle([this](int from, int to) {
            OnEraChanged(EraTypes{from}, EraTypes{to});
        });
    if (!m_populationChangedHandle.get())
        m_populationChangedHandle = game.city_population_changed.SubscribeHandle(
            Message::Slot(this, &GrandStrategic::OnPopulationChanged));
}

// Linux XP2 RVA 0x2121260
void GrandStrategic::AddPlayerAgenda(AgendaTypes agenda) {
    auto& ai = Context::Globals::GetGame()->GetGlobalAi();
    const auto apply = [&](auto& handler, auto& list) {
        handler.ExecuteAgendaQuery(list, agenda, HandicapTypes{m_pPlayer->difficulty});
    };
    apply(ai.GetAgendaHandler(), m_favoredAgendas);
    apply(ai.GetCommemorationsHandler(), m_favoredCommemorations);
    apply(ai.GetCitySettlementHandler(), m_settlementValues);
    apply(ai.GetUnitPriorityHandler(), m_unitPriorityBoost);
    apply(ai.GetYieldBonusHandler(), m_yieldPriorityBoost);
    apply(ai.GetYieldSensitivityHandler(), m_yieldSensitivity.edit());
    apply(ai.GetPseudoYieldBonusHandler(), m_pseudoYieldPriorityBoost.edit());
    apply(ai.GetProjectsHandler(), m_favoredProjects);
    if (!m_victoryManager.m_value.m_player.IsNULL()) m_victoryManager.edit().AddPlayerAgenda(agenda);
    GetCityPlanner().AddPlayerAgenda(agenda);
}

// Linux XP2 RVA 0x21214c0
void GrandStrategic::InitializePostLoad() {
    m_victoryManager.edit().InitializePostLoad();
    auto* cities = m_pPlayer->EditCities();
    for (auto& city : cities->cities.Native())
        if (city.HasCityBuildAI()) city.EditCityBuildAI().InitializePostLoad();
}

// Linux XP2 RVA 0x2121570
void GrandStrategic::Uninitialize() {
    m_syncArchive.SetID(UINT32_MAX);
    GetCityPlanner().Uninitialize();
    if (m_pPlayer) {
        m_turnActivatedSignal.Unsubscribe();
        m_startTurnSignal.Unsubscribe();
        m_offTurnSignal.Unsubscribe();
        m_playerYieldBonus.Unsubscribe();
        m_cityConverted.Unsubscribe();
        m_populationChangedHandle.Unsubscribe();
        m_eraChanged.Unsubscribe();
    }
    m_pPlayer = nullptr;
    m_settleCities.edit().clear();
    m_unitProduction.Uninitialize();
    m_victoryManager.edit().Uninitialize();
    m_scenarioSpecificCommands.clear();
    m_primaryRegions.edit().clear();
    m_expansionRegions.edit().clear();
    m_tertiaryRegions.edit().clear();
}

// Linux XP2 RVA 0x2121710
bool GrandStrategic::BeginTurn(GameCore::AI::Control::ControlPriority priority) {
    (void)priority;
    m_unitProduction.Reset();
    m_victoryManager.edit().BeginTurn();
    for (auto& region : m_settleCities.edit()) region.Reset();
    return true;
}

// Linux XP2 RVA 0x2121790
bool GrandStrategic::IsPursuingStrategy(int iStrategyIndex) const {
    return m_victoryManager.m_value.IsPursuingStrategy(iStrategyIndex);
}

namespace {

FixedPoint strategicYieldGap(const Player::Instance& player, unsigned yield) {
    const auto* stats = player.GetStats();
    if (!stats || yield >= stats->yields_q8.size()) return {};
    const auto own = FixedPoint::FromRaw(stats->GetYield(yield, true));
    const auto& world = *player.game;
    const auto* diplomacy = player.GetDiplomacy();
    const auto* state = world.player_lifecycle.diplomacy;
    const auto* relations = state ? &state->contacts.relations :
        world.components ? Game::DiplomaticRelations::Get(*world.components) : nullptr;
    const auto compareMajors = [&](auto visit) {
        for (int id : world.GetAliveMajors()) {
            const auto& other = world.players.at(id);
            if (other.GetID() != player.GetID() &&
                !(diplomacy && relations && diplomacy->HasMet(other.GetID(), *relations))) continue;
            const auto* rival = other.GetStats();
            if (!rival || yield >= rival->yields_q8.size()) return false;
            visit(FixedPoint::FromRaw(rival->GetYield(yield, true)));
        }
        return true;
    };
    FixedPoint sum{}, high{};
    int count = 0;
    if (!compareMajors([&](FixedPoint value) {
        ++count;
        sum += value;
        high = std::max(high, value);
    }) || count <= 1) return {};
    const auto mean = sum / FixedPoint{count};
    FixedPoint squares{};
    compareMajors([&](FixedPoint value) {
        const auto delta = value - mean;
        squares += delta * delta;
    });
    // Only the sample variance division and square root use float.
    FixedPoint deviation{};
    deviation = std::sqrt(squares.AsFloat() / (count - 1));
    return deviation.raw > 0 && own < high ? (high - own) / deviation : FixedPoint{};
}

void strategicExpansion(GrandStrategic& ai, Player::Instance& player, const GlobalAi& global) {
    const auto& indices = global.indices;
    const auto minimum = unsigned(indices.settlement.SETTLEMENT_CITY_MINIMUM_VALUE);
    const auto multiplier = unsigned(indices.settlement.SETTLEMENT_CITY_VALUE_MULTIPLIER);
    const auto& values = ai.EditSettlementValues();
    if (std::max(minimum, multiplier) >= values.size() || !Context::Globals::GetParameters()) return;
    auto location = PlotCoord::Default();
    const int score = ai.GetBestSettleLocation(location, PlotCoord::Default());
    const auto* era = Definitions::GetEraDefinitions().At(player.GetEra());
    const FixedPoint scale{1.0f + (era ? era->GetChronologyIndex() * 0.5f : 0.0f)};
    FixedPoint cost{values[minimum]}, ratio{};
    if (score >= std::as_const(ai).GetCityPlanner().GetExpansionScore()) {
        GameModifierAnalysis trigger;
        int founder = -1;
        for (const auto& type : Definitions::GetUnitDefinitions()) {
            if (!type->IsFoundCity()) continue;
            founder = type->GetCollectionIndex();
            break;
        }
        auto value = cost;
        if (founder != -1) {
            for (const auto& [id, city] : player.GetCities()->GetList())
                if (city.HasCityBuildAI())
                    cost = std::max(cost, city.GetCityBuildAI().CachedPresentValueOf(UnitTypes{founder}));
            value = cost;
        } else {
            value = FixedPoint{std::max(cost.AsInt(), int(unsigned(values[multiplier]) * unsigned(score)))};
        }
        const auto shift = Context::Globals::GetParameters()->THRESHOLD_SHIFT_PER_CITY();
        const auto penalty = ValueManager::NormalizePseudoYields(FixedPoint{shift},
            indices.pseudo_yields.PSEUDOYIELD_GOLDENAGE_POINT, &player, PlayerTypes{-1}).Abs().AsInt();
        trigger.Count = int(unsigned((scale * value).AsInt()) - 50u * unsigned(penalty));
        player.GetSignals().unit_event.Emit(indices.events.AI_EVENT_DESIRE_SETTLE, &trigger);
        ratio = std::max(FixedPoint{1}, FixedPoint{score} / (scale * std::max(cost, FixedPoint{1})));
    }
    auto& adjustments = ai.pseudoYieldAdjustments();
    if (unsigned(indices.pseudo_yields.PSEUDOYIELD_UNIT_SETTLER) < adjustments.size())
        adjustments[unsigned(indices.pseudo_yields.PSEUDOYIELD_UNIT_SETTLER)] = ratio * FixedPoint{values[multiplier]};
}

void strategicPeople(GrandStrategic& ai, Player::Instance& player, const Game::GreatPeople& people) {
    auto& adjustments = ai.pseudoYieldAdjustments();
    const auto& priorities = ai.GetPseudoyieldPriorityBoosts();
    for (const auto& type : Definitions::GetGreatPersonClassDefinitions()) {
        const auto* reference = type->GetPseudoYieldReference();
        if (!reference) continue;
        const auto index = reference->GetCollectionIndex();
        if (index >= adjustments.size() || index >= priorities.size()) continue;
        const int id = type->GetCollectionIndex();
        auto& adjustment = adjustments[index];
        adjustment = 0;
        const auto cap = type->GetMaxPlayerInstances();
        if (!people.IsClassAvailable(GreatPersonClassTypes{id}) ||
            (cap && people.past.CountPeopleReceivedByPlayer(id, player.GetID()) >= *cap)) {
            adjustment = FixedPoint{-1} - priorities[index];
            continue;
        }
        const auto bonus = ai.victoryStrategy().PseudoYieldBonus(PseudoYieldTypes{int(index)});
        if (priorities[index].raw <= 0 && bonus.raw <= 0) continue;
        const auto* points = player.GetGreatPeoplePoints();
        if (!points) continue;
        const auto earned = points->GetPointsEarnedThisTurn(id);
        int remaining = player.game->GetAliveMajorsCount() / 3;
        for (int major : player.game->GetAliveMajors()) {
            const auto* other = player.game->players.at(major).GetGreatPeoplePoints();
            if (!other) { remaining = -1; break; }
            if (other->GetPointsEarnedThisTurn(id) > earned) --remaining;
        }
        if (remaining >= 0) adjustment = std::max(priorities[index] + bonus, FixedPoint{0.1f});
    }
}

} // namespace

// Linux XP2 RVA 0x21217a0
void GrandStrategic::DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation) {
    if (priority != m_priority.m_value || !firstActivation || !m_pPlayer || !m_pPlayer->game) return;
    const auto owner = m_pPlayer->GetID();
    const auto& world = *m_pPlayer->game;
    if (!autonomousStrategy(*m_pPlayer)) return;
    auto* game = Context::Globals::GetGame();
    const auto* map = Context::Globals::GetMap();
    if (!game || !game->HasGlobalAi() || !Context::Globals::GetDefinitions()) return;
    const bool attached = map && map == world.map_instance && Context::Globals::GetParameters() &&
        world.visibility && map->GetPlayerVisibility().IsValid(owner) && m_pPlayer->GetCities();
    if (attached) {
        auto& jobs = m_settleCities.edit();
        if (jobs.empty()) {
            const auto& regions = map->GetRegions();
            jobs.reserve(regions.GetCount());
            for (const auto& entry : regions) {
                if (!map->GetAreas().Get(entry.GetArea()) || entry.GetPlotCount() <= 0) continue;
                jobs.emplace_back().Initialize(PlayerTypes{owner}, entry.GetID(),
                    // Linux XP2 RVA 0x21253d0
                    [this](const Map::Plot::Instance* plot, CitySettleSiteEvaluation& site, PlotEvaluation& scratch) {
                        return m_cityPlanner.m_value.EvaluateSettleLocation(plot, site, scratch);
                    },
                    // Linux XP2 RVA 0x2125490
                    [](PlotEvaluation& scratch) { scratch.Initialize(); });
            }
            auto& ai = game->GetGlobalAi();
            Simulation::JobSubmission pending(ai.m_aiJobList);
            for (auto& job : jobs) ai.SubmitJob(job, "Settle City Evaluation");
            ai.RunJobs();
            ai.WaitForJobs();
        }
        const auto preference = [&](const char* name) {
            return unsigned(Types::GetIndex(CitySettlementPreferences(Utilities::MakeHash(name))));
        };
        const auto base = preference("SETTLEMENT_MIN_VALUE_NEEDED");
        const auto turns = preference("SETTLEMENT_DECAY_TURNS");
        const auto amount = preference("SETTLEMENT_DECAY_AMOUNT");
        if (std::max({base, turns, amount}) < m_settlementValues.size()) {
            GetCityPlanner().SetBaseExpansionScore(m_settlementValues[base]);
            GetCityPlanner().DoTurnActivate(m_settlementValues[turns], m_settlementValues[amount]);
        }
    }
    if (victoryStrategy().m_player.get() == m_pPlayer) m_victoryManager.edit().DoTurnActivate();
    auto& global = game->GetGlobalAi();
    if (m_pPlayer->GetCities()) strategicExpansion(*this, *m_pPlayer, global);
    const auto* people = world.components ? Game::GreatPeople::Get(*world.components) : nullptr;
    if (const auto* units = m_pPlayer->GetUnits()) {
        for (const auto& unit : units->GetList().Native()) {
            if (!unit.GetGreatPerson().IsGreatPerson() || unit.GetAiController() != UINT32_MAX) continue;
            GameModifierAnalysis trigger;
            trigger.UnitList.push_back(unit.GetID());
            if (people && people->HasPassiveEffect(int(unit.GetGreatPerson().GetIndividual()))) {
                const auto* grants = people->grants;
                if (!grants || (grants->GetGreatPersonEra(unit) != -1 &&
                    int(unsigned(grants->GetGreatPersonEraChronologyIndex(unit)) + 1) >= m_pPlayer->GetEra())) continue;
            }
            m_pPlayer->GetSignals().unit_event.Emit(global.indices.events.AI_EVENT_MANAGE_GREAT_PERSON, &trigger);
        }
    }
    if (m_commemorateEra.m_value) {
        CommemorateEraChange();
        m_commemorateEra.edit() = false;
    }
    m_yieldSensitivityBoost.edit().Reset({});
    for (const auto& row : Definitions::GetYieldDefinitions()) {
        const auto index = row->GetCollectionIndex();
        const auto weight = m_yieldSensitivity[index];
        if (weight.raw <= 0) continue;
        const auto gap = strategicYieldGap(*m_pPlayer, index);
        if (gap.raw != 0) m_yieldSensitivityBoost.edit()[index] = weight * gap;
    }
    // 0x2122467. A mainland result is final. Revisit an island after expansion.
    if (attached && (!m_doneIslandCheck.m_value || m_isOnIsland.m_value) && m_pPlayer->external_targets) {
        for (const auto& [id, city] : m_pPlayer->GetCities()->GetList()) {
            const auto* plot = map->grid.GetPlot(city.GetLocation());
            if (!plot) continue;
            const auto* area = map->GetAreas().Get(map->build.tiles.at(plot->index).area);
            if (!area || !(m_pPlayer->GetTargets().GetAreaPercentRevealed(area->GetID()) > 0.5f)) continue;
            m_doneIslandCheck.edit() = true;
            const int percent = Context::Globals::GetParameters()->AI_ISLAND_COAST_PERCENTAGE();
            const int minimum = static_cast<int>(unsigned(area->GetPlotCount()) * percent) / 100;
            m_isOnIsland.edit() = area->GetCoastalPlotCount() >= minimum;
            if (!m_isOnIsland.m_value) break;
        }
    }
    if (people) strategicPeople(*this, *m_pPlayer, *people);
}

// Linux XP2 RVA 0x2122b50
int GrandStrategic::GetBestSettleLocation(GameCore::PlotCoord & location, GameCore::PlotCoord excludeLocation) const {
    FixedPoint best{0};
    for (const auto& region : m_settleCities.m_value) {
        if (!region.HasLocation()) continue;
        const auto& site = *region.begin();
        if (site.Score.raw <= best.raw || site.Location == excludeLocation) continue;
        best = site.Score;
        location = site.Location;
    }
    return best.AsInt();
}

// Linux XP2 RVA 0x2122c30
void GrandStrategic::CommemorateEraChange() {
    // Eras::DoTurn populates options only for major civilizations. The NPC
    // path reaches the empty comparison list at 0x2122dd5 without an order.
    const auto* registry = m_pPlayer->game->components;
    const auto* eras = registry ? Game::Eras::Get(*registry) : nullptr;
    if (!eras) return;
    Game::Eras::CommemorateOptions choices;
    const int id = m_pPlayer->GetID();
    eras->GetPlayerCommemorateChoices(PlayerTypes{id}, choices);
    const auto allowed = eras->GetPlayerNumAllowedCommemorations(id);
    if (!eras->HasGoldenAge(id)) (void)eras->HasHeroicGoldenAge(id);
    if (auto* game = Context::Globals::GetGame(); game && game->HasGlobalAi())
        (void)game->GetGlobalAi().GetCommemorationModifierAnalyzers();
    if (choices.empty() || allowed <= 0) return;
    // Selection and orders for major civilizations remain external.
}

// Linux XP2 RVA 0x2122f70
GameCore::AI::OffTurnProcessingStatus GrandStrategic::DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue) {
    if (m_unitProduction.IsReady()) return OffTurnProcessingStatus::NOT_PROCESSED;
    auto* game = Context::Globals::GetGame();
    const auto* map = Context::Globals::GetMap();
    if (m_pPlayer && autonomousStrategy(*m_pPlayer) && game && game->HasGlobalAi() &&
        game->GetGlobalAi().IsInitialized() && Context::Globals::GetDefinitions() &&
        victoryStrategy().m_player.get() == m_pPlayer) {
        auto& ai = game->GetGlobalAi();
        Simulation::JobSubmission pending(ai.m_aiJobList);
        ai.SubmitJob(m_victoryManager.edit(), "Victory Conditions");
        auto& jobs = m_settleCities.edit();
        if (map && map == m_pPlayer->game->map_instance && Context::Globals::GetParameters() &&
            m_pPlayer->game->visibility && map->GetPlayerVisibility().IsValid(m_pPlayer->GetID()) &&
            m_pPlayer->GetCities())
            for (auto& job : jobs) ai.SubmitJob(job, "Settle City Evaluation");
        ai.RunJobs();
        // Control::Manager joins the outstanding jobs after dispatch.
    }
    m_unitProduction.CalculateBestUnits();
    return shouldContinue();
}

// Linux XP2 RVA 0x2123050
void GrandStrategic::OnCityConverted(City::Instance* city, ReligionTypes from, ReligionTypes to) {
    auto& world = *m_pPlayer->game;
    if (world.config.IsWorldBuilderEditor() || !city || !world.IsMajor(city->GetOwner())) return;
    auto* game = Context::Globals::GetGame();
    if (!game || !game->HasGlobalAi() || game->GetGlobalAi().GetReligiousManager().empty()) return;
    const auto favored = m_pPlayer->GetReligiousAI().GetFavoredReligion();
    if (favored == ReligionTypes{-1} || from == to || favored != from) return;

    GameModifierAnalysis trigger;
    trigger.CityId = city->GetComponentID();
    m_pPlayer->GetSignals().unit_event.Emit(game->GetGlobalAi().indices.events.AI_EVENT_RELIGIOUS_CITY_CONVERTED, &trigger);
}

// Linux XP2 RVA 0x2123170
void GrandStrategic::OnEraChanged(EraTypes, EraTypes) {
    if (!m_pPlayer->game->config.GetPlayerConfiguration(m_pPlayer->GetID()).IsHuman())
        m_commemorateEra.edit() = true;
}

// Linux XP2 RVA 0x2123270
void GrandStrategic::OnPopulationChanged(const City::Instance* city, int) {
    if (!city || city->GetOwner() != m_pPlayer->GetID()) return;
    auto& planner = GetCityPlanner();
    if (!GlobalAi::IsInstanced()) return;
    const auto decay = unsigned(GlobalAi::Get().indices.settlement.SETTLEMENT_DECAY_AMOUNT);
    if (decay < m_settlementValues.size())
        planner.ChangeExpansionScore(static_cast<int>(0u - 2u * unsigned(m_settlementValues[decay])));
}

// Linux XP2 RVA 0x21232e0
FixedPoint GrandStrategic::DesiredYieldBonus(YieldTypes) {
    return FixedPoint{0};
}

// Linux XP2 RVA 0x21232f0
void GrandStrategic::OnFoundCity(const GameCore::City::Instance * city) {
    if (!m_pPlayer || !m_pPlayer->GetCities() || !city || city->GetOwner() != m_pPlayer->GetID())
        throw std::logic_error("city founding requires the owner and city roster");
    const auto preference = [&](const char* name) {
        const auto index = Types::GetIndex(CitySettlementPreferences(Utilities::MakeHash(name)));
        if (unsigned(index) >= m_settlementValues.size())
            throw std::logic_error("founding requires settlement preferences in definition order");
        return m_settlementValues[unsigned(index)];
    };
    const int base = preference("SETTLEMENT_MIN_VALUE_NEEDED");
    const int perCity = preference("SETTLEMENT_ADDITIONAL_VALUE_PER_CITY");
    GetCityPlanner().ResetExpansionScore(base, perCity);

    const auto& map = *Context::Globals::GetMap();
    const auto center = map.View(city->GetPlot(map.grid)->index);
    const auto* home = center.GetRegion();
    if (!home) {
        AddPrimaryRegion(UINT32_MAX);
        return;
    }
    AddPrimaryRegion(home->GetID());
    using Hex = Simulation::FoundCity::CityHexspace;
    const auto count = Hex::GetNumPlots();
    for (unsigned i = 0; i < count; ++i) {
        const auto* cell = Hex::GetPlotFromCityIndex(map.grid, *city, i);
        if (!cell) continue;
        const auto plot = map.View(cell->index);
        const auto* region = plot.GetRegion();
        if (region && region != home) AddPrimaryRegion(region->GetID());
    }
}

// Linux XP2 RVA 0x2123400
bool GrandStrategic::AddPrimaryRegion(GameCore::IDType regionId) {
    auto& primary = m_primaryRegions.m_value;
    if (std::find(primary.begin(), primary.end(), regionId) != primary.end()) return true;
    primary.push_back(regionId);
    auto& secondary = m_expansionRegions.m_value;
    std::erase(secondary, regionId);

    const auto& regions = Context::Globals::GetMap()->GetRegions();
    if (const auto* region = regions.Get(regionId)) {
        for (auto link : *region) {
            const auto* edge = regions.GetChokepoint(link);
            const auto neighbor = edge->GetFront() == regionId ? edge->GetBack() : edge->GetFront();
            // XP2 checks only the secondary list here, even for a primary neighbor.
            if (std::find(secondary.begin(), secondary.end(), neighbor) == secondary.end())
                secondary.push_back(neighbor);
        }
    }
    return true;
}

// Linux XP2 RVA 0x21235f0
bool GrandStrategic::IsDoneOffTurn() const {
    bool ready = true;
    for (const auto& region : m_settleCities.m_value) ready &= region.IsReady();
    return ready && m_unitProduction.IsReady();
}

// Linux XP2 RVA 0x2123670
int GrandStrategic::GetBestSettleLocationInArea(PlotCoord& location, IDType area) const {
    FixedPoint best{0};
    const auto& regions = Context::Globals::GetMap()->GetRegions();
    for (const auto& evaluator : m_settleCities.m_value) {
        if (!evaluator.HasLocation()) continue;
        const auto* region = regions.Get(evaluator.GetRegion());
        if (!region || region->GetArea() != area) continue;
        const auto& site = *evaluator.begin();
        if (site.Score.raw > best.raw) {
            best = site.Score;
            location = site.Location;
        }
    }
    return best.AsInt();
}

// Linux XP2 RVA 0x2123770
FixedPoint GrandStrategic::GetSettleScoreFor(const PlotCoord& location) const {
    for (const auto& evaluator : m_settleCities.m_value)
        for (const auto& site : evaluator)
            if (site.Location == location) return site.Score;
    return FixedPoint{-1};
}

// Linux XP2 RVA 0x2123840
FixedPointT<8> GrandStrategic::PseudoYieldBonus(PseudoYieldTypes yield) const {
    const auto index = static_cast<int>(yield);
    auto total = m_pseudoYieldPriorityBoost[index];
    total += m_pseudoYieldAdjustments[index];
    total += m_victoryManager.m_value.PseudoYieldBonus(yield);
    if (m_pPlayer && m_pPlayer->military_ai) total += m_pPlayer->GetMilitaryAI().PseudoYieldBonus(yield);
    total = std::max(FixedPoint{-1}, total);
    if (!m_pPlayer || index < 0 || !Context::Globals::GetContext() || !Context::Globals::GetDefinitions())
        return total;

    const auto& rows = Definitions::GetPseudoYieldDefinitions();
    const auto general = rows.FindIndex("PSEUDOYIELD_GPP_GENERAL");
    if (general >= 0 && general <= index && index <= rows.FindIndex("PSEUDOYIELD_GPP_MUSICIAN")) {
        const auto* registry = m_pPlayer->game ? m_pPlayer->game->components : nullptr;
        if (const auto* eras = registry ? Game::Eras::Get(*registry) : nullptr) {
            const auto points = eras->GetPlayerEraScorePerGreatPersonEarned(m_pPlayer->GetID());
            const auto golden = rows.FindIndex("PSEUDOYIELD_GOLDENAGE_POINT");
            total += ValueManager::NormalizePseudoYields(FixedPoint{points}, PseudoYieldTypes{golden},
                                                       m_pPlayer, PlayerTypes{-1});
        }
    }
    if (index == rows.FindIndex("PSEUDOYIELD_DISTRICT")) {
        if (const auto* era = Definitions::GetEraDefinitions().At(m_pPlayer->GetEra()))
            total += FixedPoint{era->GetChronologyIndex() * 0.5f};
    }
    return total;
}

// Linux XP2 RVA 0x2123a00
FixedPointT<8> GrandStrategic::YieldBonus(GameCore::YieldTypes yield) const {
    const auto index = static_cast<unsigned>(yield);
    // Each native Q8 addition wraps in 32 bits. Only NormalizeYields caps the bonus.
    std::uint32_t total = index < m_yieldPriorityBoost.size() ? m_yieldPriorityBoost[index].raw : 0;
    total += m_victoryManager.m_value.YieldBonus(yield).raw;
    total += m_yieldSensitivityBoost.m_value[static_cast<int>(yield)].raw;
    if (m_pPlayer && m_pPlayer->GetCityManager())
        total += m_pPlayer->GetEconomicAI().YieldBonus(yield).raw;
    if (auto* game = Context::Globals::GetGame();
        m_pPlayer && game && game->HasGlobalAi() && !game->GetGlobalAi().GetReligiousManager().empty())
        total += m_pPlayer->GetReligiousAI().YieldBonus(yield).raw;
    return FixedPointT<8>::FromRaw(static_cast<std::int32_t>(total));
}

// Linux XP2 RVA 0x2123af0
FixedPointT<8> GrandStrategic::GetPlayerDiscount() const {
    return Context::Globals::GetGame()->GetGlobalAi().GetDefaultAiDiscount();
}

// Linux XP2 RVA 0x2123b20
void GrandStrategic::CreateTertiaryRegions(const Simulation::Regions::KnownRegions& knownRegions) {
    auto& regions = m_tertiaryRegions.m_value;
    regions.clear();
    for (auto id : knownRegions) regions.push_back(id);
}

// XP2 pending 0x2123ba0
void GrandStrategic::GetBestSettleLocations(unsigned int numSpots, GameCore::FixedPoint minScore, std::vector<int> & locations, std::vector<GameCore::AI::SettleScoreInformation> & scores) const {
    /* XP2 assembly
    0x2123ba0: push   rbp
    0x2123ba1: push   r15
    0x2123ba3: push   r14
    0x2123ba5: push   r13
    0x2123ba7: push   r12
    0x2123ba9: push   rbx
    0x2123baa: sub    rsp,0x218
    0x2123bb1: mov    rbx,r8
    0x2123bb4: mov    r12,rdx
    0x2123bb7: mov    DWORD PTR [rsp+0xc],esi
    0x2123bbb: mov    QWORD PTR [rsp+0x10],rdi
    0x2123bc0: mov    QWORD PTR [rsp+0x28],rcx
    0x2123bc5: mov    rdi,rcx
    0x2123bc8: call   1e730f0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2123bcd: mov    QWORD PTR [rsp+0x50],rbx
    0x2123bd2: mov    rdi,rbx
    0x2123bd5: call   1e85510 <Types::Vector<GameCore::AI::SettleScoreInformation, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2123bda: lea    rdi,[rsp+0x38]
    0x2123bdf: call   1eb6ee0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2123be4: lea    rbp,[rsp+0x8]
    0x2123be9: mov    rdi,rbp
    0x2123bec: mov    rsi,r12
    0x2123bef: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2123bf4: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2123bf9: mov    r15,rax
    0x2123bfc: lea    rdi,[rsp+0x68]
    0x2123c01: mov    esi,DWORD PTR [rsp+0xc]
    0x2123c05: call   1e2ded0 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::Vector(unsigned int)@plt>
    0x2123c0a: mov    rax,QWORD PTR [rsp+0x10]
    0x2123c0f: lea    rbx,[rax+0xf8]
    0x2123c16: mov    rdi,rbx
    0x2123c19: call   1e6a800 <Types::Vector<GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2123c1e: mov    r14,rax
    0x2123c21: mov    rdi,rbx
    0x2123c24: call   1ebd9e0 <Types::Vector<GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2123c29: mov    QWORD PTR [rsp+0x60],rax
    0x2123c2e: cmp    r14,rax
    0x2123c31: mov    QWORD PTR [rsp+0x30],r15
    0x2123c36: je     2123ef2
    0x2123c3c: mov    QWORD PTR [rsp+0x18],r12
    0x2123c41: mov    rdi,r14
    0x2123c44: call   1f6dbe0 <GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::HasLocation() const@plt>
    0x2123c49: test   al,al
    0x2123c4b: je     2123ee0
    0x2123c51: lea    rdi,[rsp+0x68]
    0x2123c56: call   1ea42a0 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2123c5b: mov    rdi,r14
    0x2123c5e: call   1f3eab0 <GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::begin() const@plt>
    0x2123c63: mov    r13,rax
    0x2123c66: mov    rdi,r14
    0x2123c69: call   1e9d2c0 <GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::end() const@plt>
    0x2123c6e: mov    QWORD PTR [rsp+0x58],rax
    0x2123c73: cmp    r13,rax
    0x2123c76: je     2123ee0
    0x2123c7c: lea    rbx,[r13+0x8]
    0x2123c80: mov    rdi,rbx
    0x2123c83: mov    rsi,r12
    0x2123c86: call   1f09140 <FixedPointT<8u>::operator<=(FixedPointT<8u> const&) const@plt>
    0x2123c8b: test   al,al
    0x2123c8d: jne    2123ee0
    0x2123c93: lea    rdi,[rsp+0x38]
    0x2123c98: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2123c9d: cmp    eax,DWORD PTR [rsp+0xc]
    0x2123ca1: jb     2123cb6
    0x2123ca3: mov    rdi,rbx
    0x2123ca6: mov    rsi,rbp
    0x2123ca9: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2123cae: test   al,al
    0x2123cb0: jne    2123ee0
    0x2123cb6: mov    QWORD PTR [rsp+0x20],rbx
    0x2123cbb: lea    rbp,[rsp+0x68]
    0x2123cc0: mov    rdi,rbp
    0x2123cc3: call   1e08160 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2123cc8: mov    rbx,rax
    0x2123ccb: mov    rdi,rbp
    0x2123cce: call   1edd650 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2123cd3: mov    rbp,rax
    0x2123cd6: cmp    rbx,rbp
    0x2123cd9: je     2123d00
    0x2123cdb: nop    DWORD PTR [rax+rax*1+0x0]
    0x2123ce0: mov    rdi,r15
    0x2123ce3: mov    rsi,rbx
    0x2123ce6: mov    rdx,r13
    0x2123ce9: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x2123cee: cmp    eax,0x3
    0x2123cf1: jl     2123ebf
    0x2123cf7: add    rbx,0x8
    0x2123cfb: cmp    rbp,rbx
    0x2123cfe: jne    2123ce0
    0x2123d00: lea    rdi,[rsp+0x68]
    0x2123d05: mov    rsi,r13
    0x2123d08: call   1e8bc10 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::PlotCoord const&)@plt>
    0x2123d0d: lea    rbp,[rsp+0x38]
    0x2123d12: mov    rdi,rbp
    0x2123d15: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2123d1a: cmp    eax,DWORD PTR [rsp+0xc]
    0x2123d1e: jae    2123da0
    0x2123d24: mov    rdi,rbp
    0x2123d27: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2123d2c: mov    r12,QWORD PTR [rsp+0x20]
    0x2123d31: mov    rsi,r12
    0x2123d34: test   eax,eax
    0x2123d36: lea    rbx,[rsp+0x8]
    0x2123d3b: je     2123d51
    0x2123d3d: mov    rdi,r12
    0x2123d40: mov    rsi,rbx
    0x2123d43: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2123d48: test   al,al
    0x2123d4a: mov    rsi,rbx
    0x2123d4d: cmovne rsi,r12
    0x2123d51: mov    rdi,rbx
    0x2123d54: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2123d59: mov    rax,QWORD PTR [r15]
    0x2123d5c: mov    rdi,r15
    0x2123d5f: mov    rsi,r13
    0x2123d62: call   QWORD PTR [rax+0x78]
    0x2123d65: mov    rdi,rax
    0x2123d68: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2123d6d: mov    DWORD PTR [rsp+0x90],eax
    0x2123d74: mov    rdi,QWORD PTR [rsp+0x28]
    0x2123d79: lea    rsi,[rsp+0x90]
    0x2123d81: call   1e4e1f0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::push_back(int&&)@plt>
    0x2123d86: mov    rdi,rbp
    0x2123d89: mov    rsi,QWORD PTR [rsp+0x20]
    0x2123d8e: call   1e818d0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::push_back(FixedPointT<8u> const&)@plt>
    0x2123d93: mov    r12,QWORD PTR [rsp+0x18]
    0x2123d98: jmp    2123ebf
    0x2123d9d: nop    DWORD PTR [rax]
    0x2123da0: mov    rdi,rbp
    0x2123da3: call   1e8fa70 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2123da8: mov    r15,rax
    0x2123dab: mov    rdi,rbp
    0x2123dae: call   1f3c9e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2123db3: mov    rbp,rax
    0x2123db6: cmp    r15,rbp
    0x2123db9: je     2123df3
    0x2123dbb: mov    rbx,r15
    0x2123dbe: add    rbx,0x4
    0x2123dc2: cmp    rbx,rbp
    0x2123dc5: je     2123df3
    0x2123dc7: nop    WORD PTR [rax+rax*1+0x0]
    0x2123dd0: mov    rdi,rbx
    0x2123dd3: mov    rsi,r15
    0x2123dd6: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2123ddb: mov    r12,rbx
    0x2123dde: test   al,al
    0x2123de0: jne    2123de5
    0x2123de2: mov    r12,r15
    0x2123de5: add    rbx,0x4
    0x2123de9: mov    r15,r12
    0x2123dec: cmp    rbp,rbx
    0x2123def: jne    2123dd0
    0x2123df1: jmp    2123df6
    0x2123df3: mov    r12,r15
    0x2123df6: lea    rdi,[rsp+0x38]
    0x2123dfb: call   1e8fa70 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2123e00: mov    rbx,rax
    0x2123e03: mov    rdi,QWORD PTR [rsp+0x30]
    0x2123e08: mov    rax,QWORD PTR [rdi]
    0x2123e0b: mov    rsi,r13
    0x2123e0e: call   QWORD PTR [rax+0x78]
    0x2123e11: mov    rdi,rax
    0x2123e14: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2123e19: mov    ebp,eax
    0x2123e1b: sub    r12,rbx
    0x2123e1e: shr    r12,0x2
    0x2123e22: movsxd rbx,r12d
    0x2123e25: mov    rdi,QWORD PTR [rsp+0x28]
    0x2123e2a: mov    rsi,rbx
    0x2123e2d: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2123e32: mov    DWORD PTR [rax],ebp
    0x2123e34: lea    r15,[rsp+0x38]
    0x2123e39: mov    rdi,r15
    0x2123e3c: mov    rsi,rbx
    0x2123e3f: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2123e44: mov    rdi,rax
    0x2123e47: mov    rsi,QWORD PTR [rsp+0x20]
    0x2123e4c: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2123e51: mov    rdi,r15
    0x2123e54: call   1e8fa70 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2123e59: mov    rbp,rax
    0x2123e5c: mov    rdi,r15
    0x2123e5f: call   1f3c9e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2123e64: mov    r15,rax
    0x2123e67: cmp    rbp,r15
    0x2123e6a: je     2123ea3
    0x2123e6c: mov    rbx,rbp
    0x2123e6f: add    rbx,0x4
    0x2123e73: cmp    rbx,r15
    0x2123e76: mov    r12,QWORD PTR [rsp+0x18]
    0x2123e7b: je     2123ead
    0x2123e7d: nop    DWORD PTR [rax]
    0x2123e80: mov    rdi,rbx
    0x2123e83: mov    rsi,rbp
    0x2123e86: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2123e8b: mov    rsi,rbx
    0x2123e8e: test   al,al
    0x2123e90: jne    2123e95
    0x2123e92: mov    rsi,rbp
    0x2123e95: add    rbx,0x4
    0x2123e99: mov    rbp,rsi
    0x2123e9c: cmp    r15,rbx
    0x2123e9f: jne    2123e80
    0x2123ea1: jmp    2123eb0
    0x2123ea3: mov    rsi,rbp
    0x2123ea6: mov    r12,QWORD PTR [rsp+0x18]
    0x2123eab: jmp    2123eb0
    0x2123ead: mov    rsi,rbp
    0x2123eb0: lea    rdi,[rsp+0x8]
    0x2123eb5: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2123eba: mov    r15,QWORD PTR [rsp+0x30]
    0x2123ebf: add    r13,0xc
    0x2123ec3: cmp    r13,QWORD PTR [rsp+0x58]
    0x2123ec8: lea    rbp,[rsp+0x8]
    0x2123ecd: jne    2123c7c
    0x2123ed3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2123ee0: add    r14,0x160
    0x2123ee7: cmp    r14,QWORD PTR [rsp+0x60]
    0x2123eec: jne    2123c41
    0x2123ef2: lea    rdi,[rsp+0x90]
    0x2123efa: call   1e077f0 <GameCore::AI::PlotEvaluation::PlotEvaluation()@plt>
    0x2123eff: lea    rdi,[rsp+0x90]
    0x2123f07: call   1eeb560 <GameCore::AI::PlotEvaluation::Initialize()@plt>
    0x2123f0c: lea    rdi,[rsp+0x80]
    0x2123f14: call   1ea48d0 <GameCore::AI::CitySettleSiteEvaluation::CitySettleSiteEvaluation()@plt>
    0x2123f19: lea    rdi,[rsp+0x38]
    0x2123f1e: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2123f23: test   eax,eax
    0x2123f25: je     2123fe9
    0x2123f2b: add    QWORD PTR [rsp+0x10],0x120
    0x2123f34: xor    ebp,ebp
    0x2123f36: lea    r12,[rsp+0x90]
    0x2123f3e: lea    r13,[rsp+0x168]
    0x2123f46: lea    r15,[rsp+0x1b8]
    0x2123f4e: mov    r14,QWORD PTR [rsp+0x30]
    0x2123f53: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2123f60: mov    rax,QWORD PTR [r14]
    0x2123f63: mov    rbx,QWORD PTR [rax+0x48]
    0x2123f67: mov    rdi,QWORD PTR [rsp+0x28]
    0x2123f6c: mov    rsi,rbp
    0x2123f6f: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2123f74: mov    esi,DWORD PTR [rax]
    0x2123f76: mov    rdi,r14
    0x2123f79: call   rbx
    0x2123f7b: test   rax,rax
    0x2123f7e: je     2123fd0
    0x2123f80: mov    rdi,QWORD PTR [rsp+0x10]
    0x2123f85: mov    rsi,rax
    0x2123f88: lea    rdx,[rsp+0x80]
    0x2123f90: mov    rcx,r12
    0x2123f93: call   1e8fa10 <GameCore::AI::CityPlanner::EvaluateSettleLocation(GameCore::Map::Plot::Instance const*, GameCore::AI::CitySettleSiteEvaluation&, GameCore::AI::PlotEvaluation&) const@plt>
    0x2123f98: mov    rdi,r13
    0x2123f9b: call   1f342c0 <GameCore::AI::SettleScoreInformation::SettleScoreInformation()@plt>
    0x2123fa0: mov    rdi,r15
    0x2123fa3: mov    rsi,QWORD PTR [rsp+0x10]
    0x2123fa8: mov    rdx,r12
    0x2123fab: mov    rcx,r13
    0x2123fae: call   1e6e380 <GameCore::AI::CityPlanner::ScorePlot(GameCore::AI::PlotEvaluation const&, GameCore::AI::SettleScoreInformation*) const@plt>
    0x2123fb3: mov    rdi,r15
    0x2123fb6: call   1e5eba0 <GameAttribute::~GameAttribute()@plt>
    0x2123fbb: mov    rdi,QWORD PTR [rsp+0x50]
    0x2123fc0: mov    rsi,r13
    0x2123fc3: call   1f9aaa0 <Types::Vector<GameCore::AI::SettleScoreInformation, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::SettleScoreInformation const&)@plt>
    0x2123fc8: mov    rdi,r13
    0x2123fcb: call   1f8d8b0 <GameCore::AI::SettleScoreInformation::~SettleScoreInformation()@plt>
    0x2123fd0: add    rbp,0x1
    0x2123fd4: lea    rdi,[rsp+0x38]
    0x2123fd9: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2123fde: mov    eax,eax
    0x2123fe0: cmp    rbp,rax
    0x2123fe3: jb     2123f60
    0x2123fe9: lea    rdi,[rsp+0x90]
    0x2123ff1: call   1ecf480 <GameCore::AI::PlotEvaluation::~PlotEvaluation()@plt>
    0x2123ff6: lea    rdi,[rsp+0x68]
    0x2123ffb: call   1f47f30 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2124000: lea    rdi,[rsp+0x38]
    0x2124005: call   1e5dea0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x212400a: add    rsp,0x218
    0x2124011: pop    rbx
    0x2124012: pop    r12
    0x2124014: pop    r13
    0x2124016: pop    r14
    0x2124018: pop    r15
    0x212401a: pop    rbp
    0x212401b: ret
    0x212401c: jmp    212404b
    0x212401e: jmp    212404b
    0x2124020: jmp    212405d
    0x2124022: mov    rbx,rax
    0x2124025: jmp    212406a
    0x2124027: mov    rbx,rax
    0x212402a: jmp    212406a
    0x212402c: mov    rbx,rax
    0x212402f: jmp    212406a
    0x2124031: jmp    212405d
    0x2124033: jmp    212404b
    0x2124035: jmp    212405d
    0x2124037: jmp    212405d
    0x2124039: mov    rbx,rax
    0x212403c: lea    rdi,[rsp+0x168]
    0x2124044: call   1f8d8b0 <GameCore::AI::SettleScoreInformation::~SettleScoreInformation()@plt>
    0x2124049: jmp    212404e
    0x212404b: mov    rbx,rax
    0x212404e: lea    rdi,[rsp+0x90]
    0x2124056: call   1ecf480 <GameCore::AI::PlotEvaluation::~PlotEvaluation()@plt>
    0x212405b: jmp    2124060
    0x212405d: mov    rbx,rax
    0x2124060: lea    rdi,[rsp+0x68]
    0x2124065: call   1f47f30 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x212406a: lea    rdi,[rsp+0x38]
    0x212406f: call   1e5dea0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2124074: mov    rdi,rbx
    0x2124077: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2123ba0);
}

// Linux XP2 RVA 0x213cd50
const GameCore::IdList & GrandStrategic::GetPrimaryRegions() const {
    return m_primaryRegions.m_value;
}

// Linux XP2 RVA 0x213cd60
const GameCore::IdList & GrandStrategic::GetSecondaryRegions() const {
    return m_expansionRegions.m_value;
}

// Linux XP2 RVA 0x213cd70
const GameCore::IdList & GrandStrategic::GetTertiaryRegions() const {
    return m_tertiaryRegions.m_value;
}

// Linux XP2 RVA 0x21d65f0
const GameCore::AI::CityPlanner & GrandStrategic::GetCityPlanner() const {
    return m_cityPlanner.m_value;
}

// Linux XP2 RVA 0x21de290
bool GrandStrategic::IsOnIsland() const {
    return m_isOnIsland.m_value;
}

// Linux XP2 RVA 0x2702e50
const std::vector<std::pair<std::string, std::string>> & GrandStrategic::GetScriptedUnitCommands() const {
    return m_scenarioSpecificCommands;
}

// Linux XP2 RVA 0x29fbcc0
int GrandStrategic::GetAgendaPreference(GameCore::AgendaTypes agenda) const {
    return m_favoredAgendas.at(static_cast<unsigned>(agenda));
}

} // namespace GameCore::AI

namespace Simulation::Regions {

std::list<unsigned int>::const_iterator KnownRegions::begin() const { return ids.begin(); }

std::list<unsigned int>::const_iterator KnownRegions::end() const { return ids.end(); }

} // namespace Simulation::Regions

namespace GameCore::AI {

bool GrandStrategic::boundTo(const Player::Instance& player) const { return m_pPlayer == &player; }

VictoryStrategy& GrandStrategic::victoryStrategy() { return m_victoryManager.m_value; }

YieldIndexList<FixedPointT<8>>::Storage& GrandStrategic::yieldSensitivityBoosts() { return m_yieldSensitivityBoost.m_value.edit(); }

PseudoYieldIndexList<FixedPointT<8>>::Storage& GrandStrategic::pseudoYieldAdjustments() { return m_pseudoYieldAdjustments.edit(); }

GrandStrategic::Preferences& GrandStrategic::unitPriorityBoosts() { return m_unitPriorityBoost; }

std::vector<GrandStrategic::SettleEvaluator>& GrandStrategic::settleEvaluators() { return m_settleCities.m_value; }

} // namespace GameCore::AI
