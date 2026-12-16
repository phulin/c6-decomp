#include "Serialization/GameLinkedStream.hpp"
#include "Serialization/Stream.hpp"

#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Strategy.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Gossip/Manager.hpp"
#include "GameCore/Game/Gossip/OccurrenceInstance.hpp"
#include "GameCore/Game/NameManager.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "Serialization/Hash.hpp"
#include "Serialization/MessageStream.hpp"
#include "Serialization/PlayerID.hpp"
#include "Serialization/StringStream.hpp"

#include <EASTL/algorithm.h>
#include <stdexcept>

namespace GameCore::Game::Gossip {

namespace detail {
void RequireDefinitions() {
    if (!GameCore::Context::Globals::GetContext() || !GameCore::Context::Globals::GetDefinitions())
        throw std::logic_error("missing Gossip definitions");
}

int StrategyIndex(unsigned hash) {
    return Serialization::HashToIndex(hash, Definitions::GetStrategyDefinitions());
}

unsigned StrategyHash(int index) {
    return Serialization::IndexToHash(index, Definitions::GetStrategyDefinitions());
}
} // namespace detail

namespace {
template<class Data, GossipTypes type>
void register_factory(Manager& owner) {
    owner.RegisterType(type, [] { return OccurrenceInstance<Data, type>::CreateBase().release(); },
                       nullptr, nullptr);
}
} // namespace

// The constructor at 0x29b1500 registers 62 handlers. Only the creation
// callback is needed for deserialization. Signal callbacks remain pending.
void RegisterOccurrenceFactories(Manager& owner) {
    using enum GossipTypes;
    register_factory<AgendaData, GOSSIP_AGENDA_KUDOS>(owner);
    register_factory<AgendaData, GOSSIP_AGENDA_WARNING>(owner);
    register_factory<OtherPlayerData, GOSSIP_ALLIED>(owner);
    register_factory<AnarchyData, GOSSIP_ANARCHY_BEGINS>(owner);
    register_factory<ArtifactData, GOSSIP_ARTIFACT_EXTRACTED>(owner);
    register_factory<OtherPlayerData, GOSSIP_ATTACK_LAUNCHED>(owner);
    register_factory<CityData, GOSSIP_BARBARIAN_INVASION_STARTED>(owner);
    register_factory<CityData, GOSSIP_BARBARIAN_RAID_STARTED>(owner);
    register_factory<PlotData, GOSSIP_BEACH_RESORT_CREATED>(owner);
    register_factory<GovernmentData, GOSSIP_CHANGE_GOVERNMENT>(owner);
    register_factory<CityData, GOSSIP_CITY_BESIEGED>(owner);
    register_factory<ConquerCityData, GOSSIP_CITY_LIBERATED>(owner);
    register_factory<OtherPlayerData, GOSSIP_CITY_RAZED>(owner);
    register_factory<CityStateData, GOSSIP_CITY_STATE_INFLUENCE>(owner);
    register_factory<UnitImprovementData, GOSSIP_CLEAR_CAMP>(owner);
    register_factory<ConquerCityData, GOSSIP_CONQUER_CITY>(owner);
    register_factory<CityBuildingData, GOSSIP_CONSTRUCT_BUILDING>(owner);
    register_factory<CityDistrictData, GOSSIP_CONSTRUCT_DISTRICT>(owner);
    register_factory<PlayerBeliefData, GOSSIP_CREATE_PANTHEON>(owner);
    register_factory<PlayerCivicData, GOSSIP_CULTUREVATE_CIVIC>(owner);
    register_factory<OtherPlayerData, GOSSIP_DECLARED_FRIENDSHIP>(owner);
    register_factory<OtherPlayerData, GOSSIP_DELEGATION>(owner);
    register_factory<OtherPlayerData, GOSSIP_DENOUNCED>(owner);
    register_factory<OtherPlayerData, GOSSIP_EMBASSY>(owner);
    register_factory<PlayerEraData, GOSSIP_ERA_CHANGED>(owner);
    register_factory<PlayerFeatureData, GOSSIP_FIND_NATURAL_WONDER>(owner);
    register_factory<CityData, GOSSIP_FOUND_CITY>(owner);
    register_factory<PlayerReligionData, GOSSIP_FOUND_RELIGION>(owner);
    register_factory<GreatPersonData, GOSSIP_GREATPERSON_CREATED>(owner);
    register_factory<PlayerReligionData, GOSSIP_INQUISITION_LAUNCHED>(owner);
    register_factory<UnitPromotionData, GOSSIP_LAND_UNIT_LEVEL>(owner);
    register_factory<OtherPlayerData, GOSSIP_MAKE_DOW>(owner);
    register_factory<PlotData, GOSSIP_NATIONAL_PARK_CREATED>(owner);
    register_factory<UnitPromotionData, GOSSIP_NAVAL_UNIT_LEVEL>(owner);
    register_factory<PlayerReligionData, GOSSIP_NEW_RELIGIOUS_MAJORITY>(owner);
    register_factory<UnitImprovementBuildingData, GOSSIP_PILLAGE>(owner);
    register_factory<PolicyData, GOSSIP_POLICY_ENACTED>(owner);
    register_factory<CityData, GOSSIP_POWERED_CITY>(owner);
    register_factory<ProjectData, GOSSIP_PROJECT_STARTED>(owner);
    register_factory<RandomEventData, GOSSIP_RANDOM_EVENT>(owner);
    register_factory<OtherPlayerData, GOSSIP_RECEIVE_DOW>(owner);
    register_factory<ArtifactData, GOSSIP_RELIC_RECEIVED>(owner);
    register_factory<OtherPlayerData, GOSSIP_RESEARCH_AGREEMENT>(owner);
    register_factory<PlayerTechData, GOSSIP_RESEARCH_TECH>(owner);
    register_factory<RockConcertData, GOSSIP_ROCK_CONCERT>(owner);
    register_factory<ProjectData, GOSSIP_SPACE_RACE_PROJECT_COMPLETED>(owner);
    register_factory<SpyData, GOSSIP_SPY_BREACH_DAM>(owner);
    register_factory<SpyData, GOSSIP_SPY_DISRUPT_ROCKETRY>(owner);
    register_factory<SpyData, GOSSIP_SPY_GREAT_WORK_HEIST>(owner);
    register_factory<SpyData, GOSSIP_SPY_RECRUIT_PARTISANS>(owner);
    register_factory<SpyData, GOSSIP_SPY_SABOTAGE_PRODUCTION>(owner);
    register_factory<SpyData, GOSSIP_SPY_SIPHON_FUNDS>(owner);
    register_factory<SpyData, GOSSIP_SPY_STEAL_TECH_BOOST>(owner);
    register_factory<OtherPlayerData, GOSSIP_TRADE_DEAL>(owner);
    register_factory<OtherPlayerData, GOSSIP_TRADE_RENEGE>(owner);
    register_factory<UnitData, GOSSIP_TRAIN_SETTLER>(owner);
    register_factory<UnitData, GOSSIP_TRAIN_UNIT>(owner);
    register_factory<StrategyData, GOSSIP_VICTORY_STRATEGY_CHANGED>(owner);
    register_factory<OtherPlayerData, GOSSIP_WAR_PREPARATION>(owner);
    register_factory<WMDStrikeData, GOSSIP_WMD_CITY_STRIKE>(owner);
    register_factory<UnitData, GOSSIP_WMD_STRIKE>(owner);
    register_factory<CityBuildingData, GOSSIP_WONDER_STARTED>(owner);
}

} // namespace GameCore::Game::Gossip

namespace Serialization {
namespace {
namespace Gossip = GameCore::Game::Gossip;
using Pairings = GameCore::ObjectPairing::Manager;
using GameCore::Game::NameManager;
using Simulation::MessageStream::Read;
using Simulation::MessageStream::Write;

void require_version(IStream& in, unsigned expected) {
    unsigned version;
    Read(in.bytes, version);
    if (version != expected) throw std::runtime_error("unsupported game component version");
}

void write_count(OStream& out, std::size_t n) {
    if (n > INT32_MAX) throw std::length_error("game component sequence too long");
    Write(out.bytes, static_cast<unsigned>(n));
}

unsigned read_count(IStream& in) {
    unsigned n;
    Read(in.bytes, n);
    if (n > INT32_MAX) throw std::runtime_error("invalid game component sequence length");
    return n;
}

} // namespace

// Linux XP2 RVA 0x26961a0
OStream& operator<<(OStream& out, const Pairings& manager) {
    Write(out.bytes, 1);
    write_count(out, manager.children.size());
    for (const auto& [parent, children] : manager.children) {
        Write(out.bytes, parent);
        write_count(out, children.size());
        for (const auto& child : children) Write(out.bytes, child);
    }
    write_count(out, manager.parents.size());
    for (const auto& [child, parent] : manager.parents) {
        Write(out.bytes, child);
        Write(out.bytes, parent);
    }
    return out;
}

// Linux XP2 RVA 0x26962f0
IStream& operator>>(IStream& in, Pairings& manager) {
    require_version(in, 1);
    // Uninitialize resets the manager on Game load. The operator itself
    // assigns incoming keys only. AddChild would also change the other map.
    for (auto n = read_count(in); n; --n) {
        Pairings::Key parent;
        Read(in.bytes, parent);
        std::vector<Pairings::Key> children;
        for (auto size = read_count(in); size; --size) Read(in.bytes, children.emplace_back());
        manager.children[parent] = std::move(children);
    }
    for (auto n = read_count(in); n; --n) {
        Pairings::Key child, parent;
        Read(in.bytes, child);
        Read(in.bytes, parent);
        manager.parents[child] = parent;
    }
    return in;
}

// Linux XP2 RVA 0x29b0fb0
OStream& operator<<(OStream& out, const Gossip::TurnVisibility& row) {
    Write(out.bytes, 3);
    Write(out.bytes, row.GetTurn());
    Simulation::Initialization::WritePlayerID(out.bytes, row.GetViewingPlayer());
    Simulation::Initialization::WritePlayerID(out.bytes, row.GetViewedPlayer());
    Write(out.bytes, row.GetVisibility());
    Gossip::detail::RequireDefinitions();
    out << GameCore::DiplomaticVisibilitySources(row.GetSource());
    Write(out.bytes, row.GetSourceNameIndex());
    return out;
}

// Linux XP2 RVA 0x29b1070
IStream& operator>>(IStream& in, Gossip::TurnVisibility& row) {
    require_version(in, 3);
    Gossip::detail::RequireDefinitions();
    int value;
    Read(in.bytes, value);
    row.SetTurn(value);
    Read(in.bytes, value);
    row.SetViewingPlayer(value);
    Read(in.bytes, value);
    row.SetViewedPlayer(value);
    Read(in.bytes, value);
    row.SetVisibility(value);
    GameCore::DiplomaticVisibilitySources source;
    in >> source;
    row.SetSource(int(source));
    Read(in.bytes, value);
    row.SetSourceNameIndex(value);
    return in;
}

// Linux XP2 RVA 0x29b6c60
OStream& operator<<(OStream& out, const Gossip::OccurrenceList& list) {
    write_count(out, list.size());
    Gossip::OccurrenceRules rules{};
    rules.live = true;
    Gossip::Output payload{out.bytes, rules};
    for (const auto& item : list) {
        if (!item) throw std::logic_error("missing Gossip occurrence");
        Write(out.bytes, item->GetType());
        item->Write(payload);
    }
    return out;
}

// Linux XP2 RVA 0x29b6d30
IStream& ReadOccurrences(IStream& in, Gossip::OccurrenceList& list, Gossip::Manager& manager) {
    Gossip::OccurrenceRules rules{};
    rules.live = true;
    Gossip::Input payload{in.bytes, rules};
    for (auto n = read_count(in); n; --n) {
        GameCore::GossipTypes type;
        Read(in.bytes, type);
        std::unique_ptr<Gossip::Occurrence> item(manager.CreateOccurrence(type));
        if (!item) throw std::runtime_error("unknown Gossip occurrence");
        item->Read(payload);
        if (item->GetType() != type) throw std::runtime_error("mismatched Gossip occurrence type");
        list.emplace_back(std::move(item));
    }
    return in;
}

// Linux XP2 RVA 0x29b1160
OStream& operator<<(OStream& out, const Gossip::Manager& manager) {
    Write(out.bytes, 3);
    out << manager.items;
    write_count(out, manager.history.size());
    for (const auto& row : manager.history) out << row;
    return out << manager.queued;
}

// Linux XP2 RVA 0x29b2d70
static bool same_occurrence(const Gossip::OccurrenceRef& queued, const Gossip::OccurrenceRef& item) {
    return queued->m_eType == item->m_eType && queued->m_iGameTurn == item->m_iGameTurn &&
           queued->m_eViewedPlayer == item->m_eViewedPlayer;
}

// Linux XP2 RVA 0x29b11c0
IStream& operator>>(IStream& in, Gossip::Manager& manager) {
    require_version(in, 3);
    manager.items.clear();
    manager.history.clear();
    ReadOccurrences(in, manager.items, manager);
    for (auto n = read_count(in); n; --n) in >> manager.history.emplace_back();

    // The queued list contains serialized copies. XP2 discards unmatched
    // copies and reuses the first matching item even if payloads differ.
    // Direct list reads append. Game initialization clears the old queue.
    ReadOccurrences(in, manager.queued, manager);
    const auto queued = manager.queued;
    manager.queued.clear();
    for (const auto& copy : queued) {
        auto item = eastl::find_if(manager.items.begin(), manager.items.end(),
                                 [&](const auto& row) { return same_occurrence(copy, row); });
        if (item != manager.items.end()) manager.queued.push_back(*item);
    }
    return in;
}

// Linux XP2 RVA 0x29ff7f0
OStream& operator<<(OStream& out, const NameManager& manager) {
    Write(out.bytes, 1u);
    write_count(out, manager.used.size());
    for (const auto& name : manager.used) Simulation::MessageStream::WriteString(out.bytes, name);
    return out;
}

// Linux XP2 RVA 0x29ff830
IStream& operator>>(IStream& in, NameManager& manager) {
    require_version(in, 1);
    manager.used.clear();
    for (auto n = read_count(in); n; --n)
        Simulation::MessageStream::ReadString(in.bytes, manager.used.emplace_back());
    return in;
}

} // namespace Serialization
