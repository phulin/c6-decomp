#include "GameCore/Player/Diplomacy.hpp"
#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/City/Manager.hpp"
#include "Serialization/AIRecordStream.hpp"
#include "Serialization/CityBuildStream.hpp"
#include "Serialization/Hash.hpp"
#include "GameCore/Player/WMDs.hpp"
#include "Serialization/BehaviorTreeStream.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "RecycledIDContainer.hpp"
#include "Serialization/PlayerID.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "Serialization/PlayerManagerStream.hpp"
#include "GameCore/Player/NameManager.hpp"
#include "Serialization/DistrictStream.hpp"
#include "GameCore/City/Transfer.hpp"
#include "Serialization/CultureStream.hpp"
#include "Serialization/ResearchStream.hpp"
#include "GameCore/Quests/Upkeep.hpp"

#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "Serialization/MessageStream.hpp"
#include "Serialization/PlayerQuestsStream.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "GameCore/Player/Goody_Hut.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "Simulation/Components/Game.hpp"
#include "Simulation/Components/PlayerManager.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "Serialization/PlayerDiplomacyStream.hpp"
#include "Serialization/PlayerCitiesStream.hpp"
#include "Serialization/PlayerEconomyStream.hpp"
#include "Serialization/PlayerFaithStream.hpp"
#include "Serialization/PlayerGovernorStream.hpp"
#include "Serialization/PlayerSpyStream.hpp"
#include "Serialization/PlayerStatsStream.hpp"
#include "Serialization/PlayerCouncilStream.hpp"
#include "GameEffects/Effects/PlayerGrants.hpp"
#include "Serialization/PlayerHeroesStream.hpp"
#include "Serialization/PlayerTradeStream.hpp"
#include "Serialization/PlayerPropertyStream.hpp"
#include "GameCore/Unit/Promotions.hpp"
#include "Serialization/UnitStream.hpp"

#include "Serialization/RecycledStream.hpp"
#include "Serialization/TradeGraphStream.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "Serialization/DiplomaticStream.hpp"
#include "GameCore/AI/Governors.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/Homeland.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/AI/Targets.hpp"
#include "Serialization/TargetsStream.hpp"
#include "GameCore/AI/Planning/Manager.hpp"
#include "GameCore/AI/Military.hpp"
#include "Serialization/MilitaryStream.hpp"
#include "GameCore/AI/Tactical.hpp"
#include "GameCore/Context/Globals.hpp"

#include <algorithm>
#include <stdexcept>

namespace Simulation::Initialization {
namespace {
using MessageStream::Write;
using MessageStream::Read;
using Definitions = PlayerStream::Definitions;

template<class T>
T read(std::istream& in) {
    T value;
    Read(in, value);
    return value;
}

void write_count(std::ostream& out, std::size_t count) {
    if (count > UINT32_MAX) throw std::length_error("player sequence too large");
    Write(out, Hash(count));
}

template<class Container, class Decode>
void read_vector(std::istream& in, Container& values, Decode decode) {
    const auto count = read<Hash>(in);
    values.clear();
    for (Hash i = 0; i < count; ++i) values.push_back(decode(in));
}

void read_ints(std::istream& in, std::vector<Id>& values) {
    read_vector(in, values, read<Id>);
}

void write_ints(std::ostream& out, std::span<const Id> values) {
    write_count(out, values.size());
    for (Id value : values) Write(out, value);
}
} // namespace

// Linux XP2 RVA 0x2a53b90
std::ostream& PlayerStream::WriteNode(std::ostream& out, const GameCore::Pathfinder::ResultNode& node) {
    Write(out, Id{1});
    Write(out, node.data1_q8);
    Write(out, node.data2);
    Write(out, node.flags);
    Write(out, node.x);
    return Write(out, node.y);
}

// Linux XP2 RVA 0x2a53bf0
std::istream& PlayerStream::ReadNode(std::istream& in, GameCore::Pathfinder::ResultNode& node) {
    read<Id>(in);
    Read(in, node.data1_q8);
    Read(in, node.data2);
    Read(in, node.flags);
    Read(in, node.x);
    return Read(in, node.y);
}

// Linux XP2 RVA 0x2a53c50
std::ostream& PlayerStream::WritePath(std::ostream& out, const std::vector<GameCore::Pathfinder::ResultNode>& path) {
    write_count(out, path.size());
    for (const auto& node : path) WriteNode(out, node);
    return out;
}

// Linux XP2 RVA 0x2a53cb0
std::istream& PlayerStream::ReadPath(std::istream& in, std::vector<GameCore::Pathfinder::ResultNode>& path) {
    read_vector(in, path, [](std::istream& input) {
        GameCore::Pathfinder::ResultNode node;
        ReadNode(input, node);
        return node;
    });
    return in;
}

// Linux XP2 RVA 0x293b440
std::ostream& PlayerStream::WriteFormation(std::ostream& out, const GameCore::Formation::Instance& group) {
    Write(out, Id{1});
    Write(out, group.id);
    Write(out, group.location);
    WritePlayerID(out, group.owner);
    Write(out, group.remaining_q8);
    Write(out, group.domain);
    Write(out, group.embarked);
    Write(out, group.can_embark);
    Write(out, group.can_attack);
    Write(out, group.includes_ranged);
    Write(out, group.can_capture);
    Write(out, group.has_moved);
    Write(out, group.moved_into_zoc);
    Write(out, group.ignores_zoc);
    WritePath(out, group.cache.path);
    Write(out, group.cache.location);
    write_count(out, group.members.size());
    for (auto member : group.members) Write(out, member);
    return out;
}

static void readFormationFields(std::istream& in, GameCore::Formation::Instance& group, bool archive) {
    Read(in, group.id);
    Read(in, group.location);
    ReadPlayerID(in, group.owner);
    Read(in, group.remaining_q8);
    Read(in, group.domain);
    Read(in, group.embarked);
    Read(in, group.can_embark);
    Read(in, group.can_attack);
    Read(in, group.includes_ranged);
    Read(in, group.can_capture);
    Read(in, group.has_moved);
    Read(in, group.moved_into_zoc);
    Read(in, group.ignores_zoc);
    // Only the sync archive registers the evaluation flag before the path.
    if (archive) Read(in, group.evaluating);
    PlayerStream::ReadPath(in, group.cache.path);
    Read(in, group.cache.location);
    read_vector(in, group.members, read<Hash>);
}

void PlayerStream::LoadFormationArchive(Serialization::IStream& input, GameCore::Formation::Instance& group) {
    readFormationFields(input.bytes, group, true);
}

// The logical owner ID replaces the native cached player pointer.
// Linux XP2 RVA 0x293b560
std::istream& PlayerStream::ReadFormation(std::istream& in, GameCore::Formation::Instance& group) {
    read<Id>(in);
    readFormationFields(in, group, false);
    group.evaluating = false;
    group.GetAutoArchive().SetID(group.GetComponentID().GetBits());
    return in;
}

namespace {
constexpr Hash container_version = 0x10001;
constexpr Hash max_slots = 1u << 16;

void check_slot(std::vector<bool>& used, Hash index) {
    if (index >= used.size() || used[index])
        throw std::invalid_argument("invalid or duplicate component slot");
    used[index] = true;
}

std::ostream& write_slots(std::ostream& out, const auto& slots, auto write_entry) {
    Write(out, container_version);
    Write(out, Hash{16});
    Write(out, slots.Capacity());
    write_count(out, slots.size());
    for (Hash slot = 0; slot < slots.Capacity(); ++slot) {
        const auto* entry = slots.GetAtIndex(slot);
        if (!entry) continue;
        if ((entry->id & 0xffff) != slot) throw std::invalid_argument("component ID differs from slot");
        Write(out, slot);
        write_entry(*entry);
    }
    Write(out, slots.Generation());
    const auto free = slots.FreeIndices();
    write_count(out, free.size());
    Write(out, slots.FirstFree());
    Write(out, free.empty() ? none : free.back());
    for (auto slot : free) Write(out, slot);
    return out;
}

// The container never removes unmentioned slots on a capacity match. A
// current-format free chain covering one would overwrite a live linkage.
std::istream& read_slots(std::istream& in, auto& slots, auto replace, auto read_entry) {
    if (read<Hash>(in) != container_version)
        throw std::invalid_argument("unsupported component container version");
    if (read<Hash>(in) != 16) throw std::invalid_argument("unsupported component slot width");
    const auto capacity = read<Hash>(in);
    if (capacity > max_slots || capacity % 8 != 0)
        throw std::invalid_argument("invalid component capacity");
    if (slots.Capacity() != capacity) replace(capacity);
    const auto count = read<Hash>(in);
    if (count > capacity || count < slots.size())
        throw std::invalid_argument("invalid component count");
    std::vector<bool> used(capacity);
    for (Hash i = 0; i < count; ++i) {
        const auto slot = read<Hash>(in);
        check_slot(used, slot);
        read_entry(slot);
    }
    const auto generation = RecycledStream::generation(in);
    slots.RestoreFreeIndices(RecycledStream::links(in, used, count, slots.size()));
    slots.Generation() = generation;
    return in;
}

} // namespace

// Linux XP2 RVA 0x2b04f20
std::ostream& PlayerStream::WriteContainer(std::ostream& out, const GameCore::Player::Instance::Formations& groups) {
    return write_slots(out, groups.GetList(),
                       [&](const auto& group) { WriteFormation(out, group); });
}

// Linux XP2 RVA 0x2b050a0
std::istream& PlayerStream::ReadContainer(std::istream& in, GameCore::Player::Instance::Formations& groups) {
    return read_slots(in, groups.EditList(), [&](Hash capacity) {
        groups.EditList().Destroy();
        groups.EditList().Reserve(capacity);
    }, [&](Hash slot) {
        auto& group = *groups.CreateAt(slot);
        ReadFormation(in, group);
        if ((group.id & 0xffff) != slot) throw std::invalid_argument("formation ID differs from slot");
    });
}

// Linux XP2 RVA 0x2ba8f30
std::ostream& PlayerUnitStream::WriteContainer(std::ostream& out) const {
    const auto& owner = manager.owner;
    const auto id = owner.movement.formations.owner;
    if (&unit.grants.players.at(id) != &owner || owner.units.size() != owner.movement.units.size())
        throw std::invalid_argument("unit roster binding mismatch");
    const auto& slots = owner.units.Slots();
    return write_slots(out, slots, [&](const auto& u) {
        if (u.owner != id || !owner.units.contains(u.id))
            throw std::invalid_argument("unit identity differs from roster");
        unit.Write(out, u, owner.movement.units.at(u.id));
    });
}

// External component stores borrow unit addresses and must release them
// while the old slot and its movement entry are both still live.
void PlayerUnitStream::DestroyContainer() const {
    auto& owner = manager.owner;
    if (discard) for (auto& u : owner.units.Native()) discard(u);
    owner.DestroyUnitSlots();
}

// Linux XP2 RVA 0x2babde0
void PlayerUnitStream::Reserve(Hash count) const {
    auto& owner = manager.owner;
    if (count > max_slots) throw std::length_error("unit capacity exceeds 16 bits");
    owner.units.Slots().Reserve(count);
}

// Linux XP2 RVA 0x2ba9220
std::istream& PlayerUnitStream::ReadContainer(std::istream& in) const {
    auto& owner = manager.owner;
    const auto player = owner.movement.formations.owner;
    if (&unit.grants.players.at(player) != &owner || owner.units.size() != owner.movement.units.size())
        throw std::invalid_argument("unit roster binding mismatch");
    for (const auto& [id, u] : owner.units)
        if (u.id != id || u.owner != player || !owner.movement.units.contains(id))
            throw std::invalid_argument("unit and movement slots differ");
    return read_slots(in, owner.units.Slots(), [&](Hash capacity) {
        DestroyContainer();
        Reserve(capacity);
    }, [&](Hash slot) { unit.ReadSlot(in, owner, slot, rekey); });
}

// Linux XP2 RVA 0x2b04d70
std::ostream& PlayerStream::WriteFormations(std::ostream& out, const GameCore::Player::Instance::Formations& groups) {
    Write(out, Id{1});
    return WriteContainer(out, groups);
}

// Linux XP2 RVA 0x2b04da0
std::istream& PlayerStream::ReadFormations(std::istream& in, GameCore::Player::Instance::Formations& groups) {
    read<Id>(in);
    return ReadContainer(in, groups);
}

namespace {
Id index_of(Definitions rows, Hash key) {
    if (key < rows.size()) return Id(key);
    const auto it = std::ranges::find(rows, key);
    return it == rows.end() ? -1 : Id(it - rows.begin());
}

Hash hash_of(Definitions rows, Hash index) {
    if (index < rows.size()) return rows[index];
    return index_of(rows, index) < 0 ? none : index;
}

void write_types(std::ostream& out, Definitions rows, const auto& values) {
    write_count(out, values.size());
    for (auto entry : values) Write(out, hash_of(rows, static_cast<Hash>(entry)));
}

void read_types(std::istream& in, Definitions rows, auto& values) {
    using Value = std::ranges::range_value_t<decltype(values)>;
    read_vector(in, values, [rows](std::istream& input) {
        return static_cast<Value>(index_of(rows, read<Hash>(input)));
    });
}

void write_array(std::ostream& out, Definitions rows, const auto& values) {
    if (values.size() != rows.size()) throw std::invalid_argument("player definition array size mismatch");
    write_count(out, rows.size());
    for (std::size_t i = 0; i < rows.size(); ++i) {
        Write(out, rows[i]);
        Write(out, values[i]);
    }
}

template<class T, class A, template<class, class> class Container>
void read_array(std::istream& in, Definitions rows, Container<T, A>& values) {
    values.resize(rows.size());
    const auto count = read<Hash>(in);
    for (Hash i = 0; i < count; ++i) {
        const auto index = index_of(rows, read<Hash>(in));
        const auto value = read<T>(in);
        if (index >= 0) values[index] = value;
    }
}
} // namespace

// Linux XP2 RVA 0x2b06130
std::ostream& PlayerStream::WriteGoodies(std::ostream& out, const PlayerRecords::Goodies& counts) const {
    Write(out, Id{1});
    write_array(out, goodies, counts);
    return out;
}

// Linux XP2 RVA 0x2b06180
std::istream& PlayerStream::ReadGoodies(std::istream& in, PlayerRecords::Goodies& counts) const {
    read<Id>(in);
    read_array(in, goodies, counts);
    return in;
}

// Linux XP2 RVA 0x2a562e0
std::ostream& PlayerStream::WriteBonuses(std::ostream& out, const GameCore::Player::Bonuses& bonuses) {
    Write(out, Id{4});
    const auto& amounts = bonuses.FlatBonuses();
    write_count(out, amounts.size());
    for (Hash index = 0; index < amounts.size(); ++index) {
        Write(out, bonuses.GetTypeHash(index));
        Write(out, amounts[index]);
    }
    return out;
}

// Linux XP2 RVA 0x2a56330
std::istream& PlayerStream::ReadBonuses(std::istream& in, GameCore::Player::Bonuses& bonuses) {
    if (read<Id>(in) != 4) throw std::invalid_argument("unsupported player bonuses version");
    auto& amounts = bonuses.EditFlatBonuses();
    std::fill(amounts.begin(), amounts.end(), 0);
    const auto count = read<Hash>(in);
    for (Hash i = 0; i < count; ++i) {
        const auto index = bonuses.GetTypeIndex(read<Hash>(in));
        const auto value = read<Id>(in);
        if (index >= 0) amounts.at(index) = value;
    }
    return in;
}

namespace {
Id era_index(const GameCore::Configuration::Game::Instance& config, Hash key) {
    if (key < config.eras.size()) return Id(key);
    const auto it = std::ranges::find(config.eras, key, &Era::type);
    return it == config.eras.end() ? -1 : Id(it - config.eras.begin());
}
} // namespace

// Linux XP2 RVA 0x2aee400
std::ostream& PlayerStream::WriteEras(std::ostream& out, const GameCore::Player::Instance& player) const {
    Write(out, Id{2});
    for (Id value : {player.era, player.game_era}) {
        const Id index = era_index(config, Hash(value));
        Write(out, index == -1 ? none : config.eras[index].type);
    }
    return out;
}

// Linux XP2 RVA 0x2aee450
std::istream& PlayerStream::ReadEras(std::istream& in, GameCore::Player::Instance& player) const {
    if (read<Id>(in) != 2) throw std::invalid_argument("unsupported player eras version");
    player.era = era_index(config, read<Hash>(in));
    player.game_era = era_index(config, read<Hash>(in));
    return in;
}

// XP2 writes the feature as a signed integer but reads it via FeatureTypes.
// Linux XP2 RVA 0x2b4ecc0
std::ostream& PlayerStream::WriteChop(std::ostream& out, const GameCore::Player::Instance::Chop& entry) {
    Write(out, entry.feature);
    Write(out, entry.ban);
    Write(out, entry.yield);
    return Write(out, entry.amount);
}

// Linux XP2 RVA 0x2b4ed10
std::istream& PlayerStream::ReadChop(std::istream& in, GameCore::Player::Instance::Chop& entry) const {
    entry.feature = index_of(features, read<Hash>(in));
    Read(in, entry.ban);
    Read(in, entry.yield);
    return Read(in, entry.amount);
}

// Linux XP2 RVA 0x2b4ed60
std::ostream& PlayerStream::WritePillage(std::ostream& out, const GameCore::Player::Instance::Pillage& entry) const {
    Write(out, entry.plunder);
    Write(out, hash_of(improvements, entry.improvement));
    Serialization::WriteIndexToHash(out, entry.district, districts);
    return Write(out, entry.amount);
}

// Linux XP2 RVA 0x2b4edb0
std::istream& PlayerStream::ReadPillage(std::istream& in, GameCore::Player::Instance::Pillage& entry) const {
    Read(in, entry.plunder);
    entry.improvement = index_of(improvements, read<Hash>(in));
    entry.district = Serialization::ReadHashToIndex(in, districts);
    return Read(in, entry.amount);
}

namespace {
using enum PlayerPart;
constexpr PlayerPart before_eras[]{
    congress, cities, diplomacy, districts, names, culture, espionage, religion,
    resources, stats, techs, treasury
};
constexpr PlayerPart after_eras[]{
    trade, great_people_points, influence, quests, wmds,
    improvements, governors, cultural_identity, heroes
};
constexpr PlayerPart participant_parts[]{
    control, influence_map, planning, city_manager, culture_ai, diplomatic, economic,
    governors_ai, grand_strategic, homeland, military, research, tactical, targets, behavior_trees
};

// Local binding. XP2 stores policy data in the player culture component.
Policies::PlayerPolicies* research_bindings(const GameCore::Player::Instance& player, const PlayerRecords& records) {
    if (!records.tech_rules && !records.culture_catalog) return nullptr;
    auto* active = player.active_upkeep();
    auto* grants = player.roster ? &player.roster->player.world.cities.grants
                                 : player.game ? player.game->grants : nullptr;
    if (records.tech_rules && ((!active && !grants) || !player.GetTechs() ||
        (active ? &active->tech_rules : &grants->techs) != records.tech_rules))
        throw std::invalid_argument("missing or mismatched player technology state");
    auto* catalog = records.culture_catalog;
    if (!catalog) return nullptr;
    auto* culture = player.GetCulture();
    if ((!active && !grants) || !culture || (active ? &active->civic_rules : &grants->civics) != &catalog->game)
        throw std::invalid_argument("missing or mismatched player culture state");
    if (active && active->culture_turn.policies) {
        const auto& turn = active->culture_turn;
        if (!turn.context || &turn.context->rules != &catalog->rules ||
            &turn.context->player != culture || &turn.context->culture != &catalog->game)
            throw std::invalid_argument("policy context differs from player culture");
        return turn.policies;
    }
    if (grants && &grants->civics == &catalog->game && &grants->policies == &catalog->rules) {
        auto it = grants->players.find(player.id);
        if (it != grants->players.end() && culture == &it->second.culture) return &it->second.policies;
    }
    throw std::invalid_argument("missing player policy state");
}

void check_bindings(const GameCore::Player::Instance& player, const PlayerRecords& records) {
    if (records.congress_stream) {
        const auto& c = *records.congress_stream;
        if (c.council.id != player.id || (c.envoys.congress && c.envoys.congress != &c.council) ||
            (records.influence_stream && &records.influence_stream->envoys != &c.envoys))
            throw std::invalid_argument("Congress binding differs from player");
    }
    if (records.influence_stream || records.congress_stream) {
        const auto& state = records.influence_stream ? records.influence_stream->envoys.influence
                                                     : records.congress_stream->envoys.influence;
        if (((state.initialized || state.owner != -1) && state.owner != player.id) ||
            (player.GetInfluence() && player.GetInfluence() != &state))
            throw std::invalid_argument("influence binding differs from player");
    }
    if (records.trade_stream && (&records.trade_stream->player != &player ||
        records.trade_stream->state.owner != player.id ||
        (player.GetTrade() && player.GetTrade() != &records.trade_stream->state)))
        throw std::invalid_argument("trade manager belongs to another player");
    if (records.name_manager && (records.name_manager->owner != player.id ||
        records.name_manager->m_pPlayer != &player))
        throw std::invalid_argument("name manager belongs to another player");
    if (records.cities) {
        const auto& bindings = records.cities->overrides;
        if (bindings.owner != player.id || &bindings.world.cities.grants.game.players.at(player.id) != &player)
            throw std::invalid_argument("city roster belongs to another player");
    }
    if (records.diplomacy_stream && (&records.diplomacy_stream->player != player.GetDiplomacy() ||
        records.diplomacy_stream->player.player != player.id))
        throw std::invalid_argument("diplomacy belongs to another player");
    if (records.district_stream && (&records.district_stream->manager != player.districts ||
        records.district_stream->manager.owner.get() != &player))
        throw std::invalid_argument("player district manager belongs to another player");
    if (records.resources_stream && (&records.resources_stream->resources != player.GetResources() ||
        &records.resources_stream->resources.GetPlayer() != &player))
        throw std::invalid_argument("resource account differs from player");
    if (records.treasury_stream && (&records.treasury_stream->treasury != player.GetTreasury() ||
        records.treasury_stream->treasury.GetPlayer() != player.id))
        throw std::invalid_argument("treasury differs from player");
    if (records.spy_stream) {
        const auto& state = records.spy_stream->state;
        if (state.owner != player.id || (state.parent && state.parent != &player) ||
            (player.GetEspionage() && player.GetEspionage() != &state))
            throw std::invalid_argument("espionage belongs to another player");
    }
    if (records.religion_stream) {
        const auto& religion = records.religion_stream->player;
        if (religion.id != player.id || (!religion.parent.IsNULL() && religion.parent.get() != &player) ||
            (player.GetReligion() && player.GetReligion() != &religion))
            throw std::invalid_argument("religion belongs to another player");
    }
    if (records.great_people_points_stream) {
        const auto& stream = *records.great_people_points_stream;
        if (stream.owner.id != player.id ||
            (stream.points.GetPlayer() && stream.points.GetPlayer() != &stream.owner) ||
            (player.GetGreatPeoplePoints() && player.GetGreatPeoplePoints() != &stream.points))
            throw std::invalid_argument("Great Person points belong to another player");
    }
    if (records.governor_stream) {
        const auto& manager = records.governor_stream->state;
        const auto* upkeep = player.active_upkeep();
        const auto* identity = player.GetCulturalIdentity();
        const auto* cities = records.cities ? &records.cities->overrides.world :
                             player.roster ? &player.roster->player.world : nullptr;
        const auto* city_governors = cities ? cities->city_rules.at(player.id).governors : nullptr;
        if (manager.identity().id != player.id || (!manager.identity().m_pkPlayer.IsNULL() && manager.identity().m_pkPlayer.get() != &player) ||
            (identity && identity != &manager.identity()) || (city_governors && city_governors != &manager) ||
            (upkeep && upkeep->governors && upkeep->governors != &manager))
            throw std::invalid_argument("governors or cultural identity differ from player");
    }
    if (records.stats_stream) {
        const auto& s = records.stats_stream->state;
        if (s.congress.id != player.id || (player.GetStats() && player.GetStats() != &s) ||
            (player.GetUnits() && player.GetUnits() != s.player) ||
            (records.unit_stream && &records.unit_stream->manager.owner != s.player))
            throw std::invalid_argument("statistics belong to another player");
    }
    if (records.quests_stream) {
        const auto& q = *records.quests_stream;
        if (&q.game != player.game || q.owner.id != player.id ||
            (q.state.influence && q.state.influence != &q.owner) ||
            (!q.state.m_pPlayer.IsNULL() && q.state.m_pPlayer.get() != &player) ||
            (player.GetQuests() && player.GetQuests() != &q.state))
            throw std::invalid_argument("quests belong to another player");
    }
    if (records.wmd_definitions && (!player.m_pkWMDs || player.m_pkWMDs != player.owned_wmds.get() ||
        !player.game || &GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes{player.id}) != &player))
        throw std::invalid_argument("inventory differs from player");
    if (records.improvements_stream) {
        const auto& state = records.improvements_stream->state;
        const auto* view = player.GetImprovements();
        if (state.m_pPlayer.get() != &player || (view && (view->player != player.id || view->improvements != &state)))
            throw std::invalid_argument("improvements differ from player");
    }
    if (records.heroes_stream) {
        const auto& stream = *records.heroes_stream;
        const auto& heroes = stream.player;
        const auto* grants = player.roster ? &player.roster->player.world.cities.grants :
                             player.game ? player.game->grants : nullptr;
        const auto owned = heroes.manager.players.find(player.id);
        if (heroes.id != player.id || &heroes.grants.player != &player ||
            owned == heroes.manager.players.end() || &owned->second != &heroes ||
            (grants && grants->hero_manager && grants->hero_manager != &heroes.manager) ||
            (player.game && stream.eras.manager.GetParent() != player.game))
            throw std::invalid_argument("heroes belong to another player or game");
    }
    if (records.unit_stream) {
        const auto& manager = records.unit_stream->manager;
        if (&manager.owner.movement.formations != &records.formations ||
            (manager.parent && manager.parent != &player) ||
            (player.GetUnits() && player.GetUnits() != &manager.owner))
            throw std::invalid_argument("unit manager differs from player");
    }
    if (records.property_stream && &records.property_stream->player != &player)
        throw std::invalid_argument("property map belongs to another player");
    if (records.bonuses.m_pPlayer != &player || records.formations.owner != player.id ||
        (player.GetFormations() && player.GetFormations() != &records.formations))
        throw std::invalid_argument("player record bindings differ from player");
}
} // namespace

// Linux XP2 RVA 0x2b4ee00
std::ostream& PlayerStream::WritePlayer(std::ostream& out, const GameCore::Player::Instance& player,
                                       const PlayerRecords& records, const Writer& write) const {
    check_bindings(player, records);
    auto* policies = research_bindings(player, records);
    if (records.great_people_points_stream && !records.great_people_points_stream->points.GetPlayer())
        throw std::invalid_argument("unattached Great Person points in player writer");
    if (records.influence_stream && records.influence_stream->envoys.influence.owner != player.id)
        throw std::invalid_argument("unbound influence owner");
    auto component = [&](PlayerPart part) {
        if (part == PlayerPart::congress && records.congress_stream)
            records.congress_stream->WriteCongress(out);
        else if (part == PlayerPart::influence && records.influence_stream)
            records.influence_stream->WriteInfluence(out);
        else if (part == PlayerPart::quests && records.quests_stream)
            records.quests_stream->WriteQuests(out);
        else if (part == PlayerPart::wmds && records.wmd_definitions) {
            Serialization::OStream stream{out, *records.wmd_definitions, {}};
            stream << player.GetWMDs();
        }
        else if (part == PlayerPart::improvements && records.improvements_stream)
            records.improvements_stream->WriteImprovements(out);
        else if (part == PlayerPart::cities && records.cities) records.cities->Write(out);
        else if (part == PlayerPart::city_manager && records.city_ai_definitions) {
            auto* manager = player.roster && player.roster->city_manager ?
                player.roster->city_manager : player.m_pkCityAIManager;
            if (!manager || manager->m_pkPlayer != &player)
                throw std::invalid_argument("city AI manager differs from player");
            Serialization::OStream stream{out, *records.city_ai_definitions, {}};
            stream << *manager;
        }
        else if (part == PlayerPart::culture_ai && records.culture_ai_definitions) {
            if (!player.culture_ai || !player.culture_ai->boundTo(player))
                throw std::invalid_argument("missing culture AI binding");
            Serialization::OStream stream{out, *records.culture_ai_definitions, {}};
            stream << *player.culture_ai;
        }
        else if (part == PlayerPart::diplomatic && records.diplomatic_definitions) {
            if (!player.m_pkDiplomaticAi || player.m_pkDiplomaticAi->GetPlayer() != &player)
                throw std::invalid_argument("diplomatic AI differs from player");
            Serialization::OStream stream{out, *records.diplomatic_definitions, {}};
            stream << player.GetDiplomaticAI();
        }
        else if (part == PlayerPart::diplomacy && records.diplomacy_stream)
            records.diplomacy_stream->WriteDiplomacy(out);
        else if (part == PlayerPart::districts && records.district_stream)
            records.district_stream->WriteDistricts(out);
        else if (part == PlayerPart::names && records.name_manager) out << *records.name_manager;
        else if (part == PlayerPart::culture && policies)
            Research::Stream::WritePlayerCulture(out, *records.culture_catalog, *player.GetCulture(), *policies);
        else if (part == PlayerPart::techs && records.tech_rules)
            Research::Stream::WritePlayerTechs(out, *records.tech_rules, *player.GetTechs());
        else if (part == PlayerPart::resources && records.resources_stream)
            records.resources_stream->WriteResources(out);
        else if (part == PlayerPart::treasury && records.treasury_stream)
            records.treasury_stream->WriteTreasury(out);
        else if (part == PlayerPart::espionage && records.spy_stream)
            records.spy_stream->WriteEspionage(out);
        else if (part == PlayerPart::religion && records.religion_stream)
            records.religion_stream->WriteReligion(out);
        else if (part == PlayerPart::great_people_points && records.great_people_points_stream)
            records.great_people_points_stream->WritePoints(out);
        else if (part == PlayerPart::stats && records.stats_stream)
            records.stats_stream->WriteStats(out);
        else if (part == PlayerPart::heroes && records.heroes_stream)
            records.heroes_stream->WriteHeroes(out);
        else if (part == PlayerPart::trade && records.trade_stream) records.trade_stream->WriteTrade(out);
        else if (part == PlayerPart::governors && records.governor_stream)
            records.governor_stream->WriteGovernors(out);
        else if (part == PlayerPart::cultural_identity && records.governor_stream)
            records.governor_stream->WriteIdentity(out);
        else if (records.economic_definitions && (part == PlayerPart::economic ||
                 part == PlayerPart::governors_ai || part == PlayerPart::research)) {
            Serialization::OStream stream{out, *records.economic_definitions, {}};
            if (part == PlayerPart::economic) {
                const auto* manager = player.roster && player.roster->city_manager ?
                    player.roster->city_manager : player.m_pkCityAIManager;
                if (!manager || manager->economy.m_player != &player) throw std::invalid_argument("foreign economic AI");
                stream << manager->economy;
            } else if (part == PlayerPart::governors_ai) {
                auto* governors = GameCore::AI::Governors::Find(player);
                if (!governors || !governors->boundTo(player)) throw std::invalid_argument("missing governor AI");
                stream << *governors;
            } else {
                if (!player.research_ai || !player.research_ai->IsInitialized() ||
                    player.research_ai->GetOwner() != GameCore::PlayerTypes{player.GetID()})
                    throw std::invalid_argument("missing research AI");
                stream << *player.research_ai;
            }
        }
        else if (part == PlayerPart::grand_strategic && records.strategic_definitions) {
            if (!player.grand_strategic_ai || !player.grand_strategic_ai->boundTo(player))
                throw std::invalid_argument("missing strategic AI binding");
            Serialization::OStream stream{out, *records.strategic_definitions, {}};
            stream << *player.grand_strategic_ai;
        }
        else if (part == PlayerPart::control && records.control_definitions) {
            if (!player.ai_control || player.ai_control->owner != &player)
                throw std::invalid_argument("AI control binding differs from player");
            Serialization::OStream stream{out, *records.control_definitions, {}};
            stream << player.GetAiControlManager();
        } else if (part == PlayerPart::influence_map && records.planning_definitions) {
            if (!player.influence_map || !player.influence_map->boundTo(player))
                throw std::invalid_argument("missing influence map binding");
            Serialization::OStream stream{out, *records.planning_definitions, {}};
            stream << *player.influence_map;
        } else if (part == PlayerPart::planning && records.planning_definitions) {
            if (!player.unit_planning || !player.unit_planning->boundTo(player))
                throw std::invalid_argument("missing planning manager binding");
            Serialization::OStream stream{out, *records.planning_definitions, {}};
            stream << *player.unit_planning;
        } else if (part == PlayerPart::tactical && records.movement_definitions) {
            if (!player.m_pkTacticalAI || !player.m_pkTacticalAI->boundTo(player)) throw std::invalid_argument("missing Tactical binding");
            Serialization::OStream stream{out, *records.movement_definitions, {}};
            stream << *player.m_pkTacticalAI;
        } else if (part == PlayerPart::homeland && records.movement_definitions) {
            if (!player.m_pkHomelandAI || !player.m_pkHomelandAI->boundTo(player)) throw std::invalid_argument("missing Homeland binding");
            Serialization::OStream stream{out, *records.movement_definitions, {}};
            stream << *player.m_pkHomelandAI;
        } else if (part == PlayerPart::military && records.military_definitions) {
            if (!player.military_ai || !player.military_ai->boundTo(player))
                throw std::invalid_argument("missing military AI binding");
            Serialization::OStream stream{out, *records.military_definitions, {}};
            stream << *player.military_ai;
        } else if (part == PlayerPart::targets && records.target_definitions) {
            if (!player.external_targets || !player.GetTargets().boundTo(player))
                throw std::invalid_argument("missing Targets binding");
            Serialization::OStream stream{out, *records.target_definitions, {}};
            stream << player.GetTargets();
        } else if (part == PlayerPart::behavior_trees && records.tree_definitions) {
            if (!player.behavior_trees || player.behavior_trees->GetOwner() != &player)
                throw std::invalid_argument("missing behavior tree manager binding");
            Serialization::OStream stream{out, *records.tree_definitions, {}};
            stream << *player.behavior_trees;
        } else if (part == PlayerPart::properties && records.property_stream)
            records.property_stream->WriteProperties(out);
        else if (!write || !write(part, out, player)) throw std::logic_error("missing player component writer");
        if (!out) throw std::runtime_error("failed player component write");
    };
    WritePrefix(out, player);
    WriteFormations(out, records.formations);
    WriteGoodies(out, records.player_goodies);
    WriteBonuses(out, records.bonuses);
    for (auto part : before_eras) component(part);
    if (records.unit_stream) records.unit_stream->Write(out);
    else component(PlayerPart::units);
    WriteEras(out, player);
    for (auto part : after_eras) component(part);

    if (player.ever_alive) {
        write_array(out, units, player.encountered_units);
        write_array(out, features, player.revealed_features);
        write_array(out, continents, player.found_continents);
        for (auto part : participant_parts) component(part);
        write_types(out, agendas, player.agendas);
        write_ints(out, player.agenda_visibility);
        write_types(out, promotion_classes, player.foreign_continent_units);
        write_types(out, districts.rows, player.naval_districts);
        write_types(out, improvements, player.allowed_improvements);
        write_array(out, projects.rows, player.allowed_projects);
        write_count(out, player.chop_behaviors.size());
        for (const auto& entry : player.chop_behaviors) WriteChop(out, entry);
        write_count(out, player.additional_pillage.size());
        for (const auto& entry : player.additional_pillage) WritePillage(out, entry);
        write_ints(out, player.co2_reductions);
    }

    component(PlayerPart::properties);
    if (player.hut_replacements.size() != improvements.size())
        throw std::invalid_argument("player replacement array size mismatch");
    write_count(out, improvements.size());
    for (std::size_t i = 0; i < improvements.size(); ++i) {
        Write(out, improvements[i]);
        Write(out, hash_of(improvements, player.hut_replacements[i]));
    }
    write_types(out, random_events, player.avoided_events);
    write_ints(out, player.terrain_work_impassable);
    write_ints(out, player.random_event_no_unit_damage);
    write_ints(out, player.opposing_damage);
    return out;
}

// Linux XP2 RVA 0x2b4f490
std::istream& PlayerStream::ReadPlayer(std::istream& in, GameCore::Player::Instance& player, PlayerRecords records,
                                      const Reader& consume) const {
    check_bindings(player, records);
    auto* policies = research_bindings(player, records);
    auto component = [&](PlayerPart part) {
        if (part == PlayerPart::congress && records.congress_stream)
            records.congress_stream->ReadCongress(in);
        else if (part == PlayerPart::influence && records.influence_stream)
            records.influence_stream->ReadInfluence(in, player.id);
        else if (part == PlayerPart::quests && records.quests_stream)
            records.quests_stream->ReadQuests(in);
        else if (part == PlayerPart::wmds && records.wmd_definitions) {
            Serialization::IStream stream{in, *records.wmd_definitions, {}};
            stream >> player.EditWMDs();
        }
        else if (part == PlayerPart::improvements && records.improvements_stream)
            records.improvements_stream->ReadImprovements(in);
        else if (part == PlayerPart::cities && records.cities) records.cities->Read(in);
        else if (part == PlayerPart::city_manager && records.city_ai_definitions) {
            auto* manager = player.roster && player.roster->city_manager ?
                player.roster->city_manager : player.m_pkCityAIManager;
            if (!manager || manager->m_pkPlayer != &player)
                throw std::invalid_argument("city AI manager differs from player");
            Serialization::IStream stream{in, *records.city_ai_definitions, {}};
            stream >> *manager;
        }
        else if (part == PlayerPart::culture_ai && records.culture_ai_definitions) {
            if (!player.culture_ai || &GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes{player.GetID()}) != &player)
                throw std::invalid_argument("missing culture AI binding");
            Serialization::IStream stream{in, *records.culture_ai_definitions, {}};
            stream >> *player.culture_ai;
        }
        else if (part == PlayerPart::diplomatic && records.diplomatic_definitions) {
            if (!player.m_pkDiplomaticAi || &GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes{player.GetID()}) != &player)
                throw std::invalid_argument("diplomatic AI differs from player");
            Serialization::IStream stream{in, *records.diplomatic_definitions, {}};
            stream >> player.GetDiplomaticAI();
        }
        else if (part == PlayerPart::diplomacy && records.diplomacy_stream)
            records.diplomacy_stream->ReadDiplomacy(in);
        else if (part == PlayerPart::districts && records.district_stream)
            records.district_stream->ReadDistricts(in);
        else if (part == PlayerPart::names && records.name_manager) in >> *records.name_manager;
        else if (part == PlayerPart::culture && policies)
            Research::Stream::ReadPlayerCulture(in, *records.culture_catalog, *player.EditCulture(), *policies);
        else if (part == PlayerPart::techs && records.tech_rules)
            Research::Stream::ReadPlayerTechs(in, *records.tech_rules, *player.EditTechs());
        else if (part == PlayerPart::resources && records.resources_stream)
            records.resources_stream->ReadResources(in);
        else if (part == PlayerPart::treasury && records.treasury_stream)
            records.treasury_stream->ReadTreasury(in);
        else if (part == PlayerPart::espionage && records.spy_stream)
            records.spy_stream->ReadEspionage(in);
        else if (part == PlayerPart::religion && records.religion_stream)
            records.religion_stream->ReadReligion(in);
        else if (part == PlayerPart::great_people_points && records.great_people_points_stream)
            records.great_people_points_stream->ReadPoints(in);
        else if (part == PlayerPart::stats && records.stats_stream)
            records.stats_stream->ReadStats(in);
        else if (part == PlayerPart::heroes && records.heroes_stream)
            records.heroes_stream->ReadHeroes(in);
        else if (part == PlayerPart::trade && records.trade_stream) records.trade_stream->ReadTrade(in);
        else if (part == PlayerPart::governors && records.governor_stream)
            records.governor_stream->ReadGovernors(in);
        else if (part == PlayerPart::cultural_identity && records.governor_stream)
            records.governor_stream->ReadIdentity(in);
        else if (records.economic_definitions && (part == PlayerPart::economic ||
                 part == PlayerPart::governors_ai || part == PlayerPart::research)) {
            Serialization::IStream stream{in, *records.economic_definitions, {}};
            if (part == PlayerPart::economic) {
                if (!player.GetCityManager()) throw std::invalid_argument("foreign economic AI");
                stream >> player.GetEconomicAI();
            } else if (part == PlayerPart::governors_ai) {
                auto* governors = GameCore::AI::Governors::Find(player);
                if (!governors) throw std::invalid_argument("missing governor AI");
                stream >> *governors;
            } else {
                if (!player.research_ai)
                    throw std::invalid_argument("missing research AI");
                stream >> *player.research_ai;
            }
        }
        else if (part == PlayerPart::grand_strategic && records.strategic_definitions) {
            if (!player.grand_strategic_ai)
                throw std::invalid_argument("missing strategic AI binding");
            Serialization::IStream stream{in, *records.strategic_definitions, {}};
            stream >> *player.grand_strategic_ai;
        }
        else if (part == PlayerPart::control && records.control_definitions) {
            if (!player.ai_control || &GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes{player.GetID()}) != &player)
                throw std::invalid_argument("AI control binding differs from player");
            Serialization::IStream stream{in, *records.control_definitions, {}};
            stream >> player.GetAiControlManager();
        } else if (part == PlayerPart::influence_map && records.planning_definitions) {
            if (!player.influence_map || !player.influence_map->boundTo(player))
                throw std::invalid_argument("missing influence map binding");
            Serialization::IStream stream{in, *records.planning_definitions, {}};
            stream >> *player.influence_map;
        } else if (part == PlayerPart::planning && records.planning_definitions) {
            if (!player.unit_planning)
                throw std::invalid_argument("missing planning manager binding");
            Serialization::IStream stream{in, *records.planning_definitions, {}};
            stream >> *player.unit_planning;
        } else if (part == PlayerPart::tactical && records.movement_definitions) {
            if (!player.m_pkTacticalAI) throw std::invalid_argument("missing Tactical binding");
            Serialization::IStream stream{in, *records.movement_definitions, {}};
            stream >> *player.m_pkTacticalAI;
        } else if (part == PlayerPart::homeland && records.movement_definitions) {
            if (!player.m_pkHomelandAI) throw std::invalid_argument("missing Homeland binding");
            Serialization::IStream stream{in, *records.movement_definitions, {}};
            stream >> *player.m_pkHomelandAI;
        } else if (part == PlayerPart::military && records.military_definitions) {
            if (!player.military_ai)
                throw std::invalid_argument("missing military AI binding");
            Serialization::IStream stream{in, *records.military_definitions, {}};
            stream >> *player.military_ai;
        } else if (part == PlayerPart::targets && records.target_definitions) {
            if (!player.EditTargets() || &GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes(player.GetID())) != &player)
                throw std::invalid_argument("missing Targets binding");
            Serialization::IStream stream{in, *records.target_definitions, {}};
            stream >> *player.EditTargets();
        } else if (part == PlayerPart::behavior_trees && records.tree_definitions) {
            if (!player.behavior_trees)
                throw std::invalid_argument("missing behavior tree manager binding");
            Serialization::IStream stream{in, *records.tree_definitions, {}};
            stream >> *player.behavior_trees;
        } else if (part == PlayerPart::properties && records.property_stream)
            records.property_stream->ReadProperties(in);
        else if (!consume || !consume(part, in, player)) throw std::logic_error("missing player component reader");
        if (!in) throw std::runtime_error("short player component");
    };
    if (records.planning_definitions) {
        if (!player.game || !player.influence_map)
            throw std::invalid_argument("unbound player influence map");
        if (player.unit_planning && player.unit_planning->IsInitialized()) {
            // Disconnect before the unit record can replace the roster.
            auto* manager = player.unit_planning;
            if (!manager->boundTo(player)) throw std::invalid_argument("foreign planning manager");
            manager->Uninitialize();
            player.unit_planning = manager;
        }
        // The host callback can also supply generation services for the new world.
        if (!initialize_influence_map) player.influence_map->Initialize(&player);
    }
    ReadPrefix(in, player);
    ReadFormations(in, records.formations);
    ReadGoodies(in, records.player_goodies);
    ReadBonuses(in, records.bonuses);
    for (auto part : before_eras) component(part);
    if (records.unit_stream) records.unit_stream->Read(in);
    else component(PlayerPart::units);
    ReadEras(in, player);
    for (auto part : after_eras) component(part);

    if (player.ever_alive) {
        read_array(in, units, player.encountered_units);
        read_array(in, features, player.revealed_features);
        read_array(in, continents, player.found_continents);
        for (auto part : participant_parts) component(part);
        const auto count = read<Id>(in);
        // XP2 resizes before reading even the first hash. Bound this eager
        // allocation to 16 MiB on malformed streams, as for property buffers.
        if (count < 0 || count > 4 * 1024 * 1024)
            throw std::invalid_argument("invalid agenda count");
        player.agendas.resize(count, -1);
        for (Id i = 0; i < count; ++i) {
            const auto key = read<Hash>(in);
            if (key == none) continue;
            player.agendas[i] = index_of(agendas, key);
            if (initialize_agenda) initialize_agenda(player, player.agendas[i]);
            else player.InitializeAgenda(player.agendas[i]);
        }
        read_ints(in, player.agenda_visibility);
        read_types(in, promotion_classes, player.foreign_continent_units);
        read_types(in, districts.rows, player.naval_districts);
        read_types(in, improvements, player.allowed_improvements);
        player.allowed_project_fallback = 0;
        player.allowed_projects.assign(projects.rows.size(), 0);
        read_array(in, projects.rows, player.allowed_projects);
        read_vector(in, player.chop_behaviors, [&](std::istream& input) {
            GameCore::Player::Instance::Chop entry;
            ReadChop(input, entry);
            return entry;
        });
        read_vector(in, player.additional_pillage, [&](std::istream& input) {
            GameCore::Player::Instance::Pillage entry;
            ReadPillage(input, entry);
            return entry;
        });
        player.co2_reductions.fill(0);
        if (read<Hash>(in) != player.co2_reductions.size())
            throw std::invalid_argument("unexpected player emissions vector size");
        for (auto& entry : player.co2_reductions) Read(in, entry);
    }

    component(PlayerPart::properties);
    player.hut_replacements.assign(improvements.size(), -1);
    const auto count = read<Hash>(in);
    for (Hash i = 0; i < count; ++i) {
        const auto key = index_of(improvements, read<Hash>(in));
        const auto value = index_of(improvements, read<Hash>(in));
        if (key >= 0) player.hut_replacements[key] = value;
    }
    read_types(in, random_events, player.avoided_events);
    read_ints(in, player.terrain_work_impassable);
    read_ints(in, player.random_event_no_unit_damage);
    read_ints(in, player.opposing_damage);
    player.InitializeListeners(player.game->effects);
    return in;
}

namespace {
// Never cache these bindings. The next reset replaces the registry's
// components even when the player's address in the allocation pool is reused.
template<class Visit>
void visit_player(const PlayerManagerStream& stream, const Initializer& game,
                  const GameCore::Player::Instance& slot, Visit visit) {
    if (slot.game != &game || game.GetPlayer(slot.id) != &slot || !slot.IsInitialized())
        throw std::invalid_argument("player stream requires an initialized manager slot");
    auto& player = *slot.game->GetPlayer(slot.id);
    auto* groups = player.EditFormations();
    auto* hut = player.EditGoodyHut();
    if (!groups || !hut || hut->m_pkParent != &player || hut->owner != slot.id || &hut->grants.game != &game)
        throw std::invalid_argument("missing or mismatched player formations or village");
    auto* manager = game.components ? game.components->ActiveManager() : nullptr;
    auto* bonuses = manager ? GameCore::Player::Bonuses::Edit(*manager, slot.id)
                            : stream.standalone_bonuses ? &stream.standalone_bonuses(player) : nullptr;
    if (!bonuses) throw std::invalid_argument("missing player bonuses");
    PlayerRecords records{*groups, hut->StreamCounts(), *bonuses};
    std::optional<CongressStream> congress;
    if (manager) {
        auto* council = GameCore::Player::Congress::Edit(*manager, slot.id);
        auto* orders = game.signals ? game.signals->envoys : nullptr;
        if (!council || council->m_pPlayer != &player || !orders || !orders->players.contains(slot.id))
            throw std::invalid_argument("missing or mismatched player Congress");
        congress.emplace(*council, orders->players.at(slot.id), stream.minor_bonuses, stream.resolutions);
        records.congress_stream = &*congress;
    }
    PlayerPropertyStream properties{player};
    if (const auto* defs = stream.participant_definitions) {
        records.control_definitions = records.planning_definitions = records.city_ai_definitions = defs;
        records.culture_ai_definitions = records.diplomatic_definitions = records.economic_definitions = defs;
        records.strategic_definitions = records.movement_definitions = records.military_definitions = defs;
        records.target_definitions = records.tree_definitions = defs;
        records.property_stream = &properties;
    }
    if (stream.bind) stream.bind(slot, records);
    if (congress && records.congress_stream != &*congress)
        throw std::invalid_argument("player stream cannot replace registered Congress");
    visit(records);
}
} // namespace

FAutoArchive* PlayerManagerStream::CreateCity(const Initializer& game, FAutoArchiveHeader& header,
                                               Serialization::IStream& input) const {
    const GameCore::Player::ComponentID key{header.GetID()};
    if (!key.IsValid() || key.GetType() != GameCore::Player::ComponentID::CITY || unsigned(key.GetPlayer()) >= 64)
        return nullptr;
    auto* player = game.GameGetPlayer(int(key.GetPlayer()));
    if (!player || !player->IsInitialized()) return nullptr;
    FAutoArchive* result = nullptr;
    visit_player(*this, game, *player, [&](const PlayerRecords& records) {
        if (!records.cities) return;
        const auto& world = records.cities->overrides.world;
        if (&world.cities.grants.game != &game || (player->roster && &player->roster->player.world != &world))
            throw std::invalid_argument("city archive bound to a different game or roster");
        result = GameCore::City::Manager::CreateCity(*records.cities, header, input.bytes);
    });
    return result;
}

std::ostream& PlayerManagerStream::Write(std::ostream& out, const Initializer& game) const {
    if (&codec.config != &game.config) throw std::invalid_argument("player catalog differs from game");
    return game.WritePlayerManager(out, [&](auto& bytes, const auto& player) {
        visit_player(*this, game, player, [&](const auto& records) {
            codec.WritePlayer(bytes, player, records, write);
        });
    });
}

std::istream& PlayerManagerStream::Read(std::istream& in, Initializer& game) const {
    if (&codec.config != &game.config) throw std::invalid_argument("player catalog differs from game");
    return game.ReadPlayerManager(in, [&](auto& bytes, auto& player) {
        visit_player(*this, game, player, [&](auto& records) {
            codec.ReadPlayer(bytes, player, records, read);
        });
    });
}

} // namespace Simulation::Initialization

namespace Simulation::RecycledStream {

std::uint32_t word(std::istream& in) {
    std::uint32_t value;
    MessageStream::Read(in, value);
    return value;
}

std::uint32_t generation(std::istream& in) {
    const auto value = word(in);
    if (value & 0xffff) throw std::invalid_argument("invalid component generation");
    return value;
}

std::vector<std::uint16_t> links(std::istream& in, std::vector<bool>& used,
                                 std::size_t saved, std::size_t live) {
    const auto count = word(in);
    const auto head = word(in);
    const auto tail = word(in);
    if (live != saved || count != used.size() - saved ||
        (!count && (head != UINT32_MAX || tail != UINT32_MAX)))
        throw std::invalid_argument("invalid component free list");
    std::vector<std::uint16_t> order;
    order.reserve(count);
    for (std::uint32_t i = 0; i != count; ++i) {
        const auto slot = word(in);
        if (slot >= used.size() || used[slot] || (!i && slot != head) ||
            (i + 1 == count && slot != tail))
            throw std::invalid_argument("invalid component free link");
        used[slot] = true;
        order.push_back(static_cast<std::uint16_t>(slot));
    }
    return order;
}

} // namespace Simulation::RecycledStream
