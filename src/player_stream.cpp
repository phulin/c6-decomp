#include "c6/player_stream.hpp"
#include "c6/player_names.hpp"
#include "c6/district_stream.hpp"
#include "c6/city_transfer.hpp"
#include "c6/culture_stream.hpp"
#include "c6/research_stream.hpp"
#include "c6/upkeep.hpp"

#include "c6/builder.hpp"
#include "c6/improvement_capture.hpp"
#include "c6/message_stream.hpp"
#include "c6/player_quests_stream.hpp"
#include "c6/quests.hpp"
#include "c6/player_bonuses.hpp"
#include "c6/player_diplomacy_stream.hpp"
#include "c6/player_cities_stream.hpp"
#include "c6/player_economy_stream.hpp"
#include "c6/player_faith_stream.hpp"
#include "c6/player_governor_stream.hpp"
#include "c6/player_spy_stream.hpp"
#include "c6/elimination.hpp"
#include "c6/player_stats_stream.hpp"
#include "c6/player_council_stream.hpp"
#include "c6/player_grants.hpp"
#include "c6/player_heroes_stream.hpp"
#include "c6/player_trade_stream.hpp"
#include "c6/promotions.hpp"
#include "c6/unit_stream.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6::initialization {
namespace {
using message_stream::Write;
using message_stream::Read;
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

template<class T, class Decode>
void read_vector(std::istream& in, std::vector<T>& values, Decode decode) {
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
std::ostream& PlayerStream::WriteNode(std::ostream& out, const skip_turn::PathNode& node) {
    Write(out, Id{1});
    Write(out, node.data1_q8);
    Write(out, node.data2);
    Write(out, node.flags);
    Write(out, node.x);
    return Write(out, node.y);
}

// Linux XP2 RVA 0x2a53bf0
std::istream& PlayerStream::ReadNode(std::istream& in, skip_turn::PathNode& node) {
    read<Id>(in);
    Read(in, node.data1_q8);
    Read(in, node.data2);
    Read(in, node.flags);
    Read(in, node.x);
    return Read(in, node.y);
}

// Linux XP2 RVA 0x2a53c50
std::ostream& PlayerStream::WritePath(std::ostream& out, const std::vector<skip_turn::PathNode>& path) {
    write_count(out, path.size());
    for (const auto& node : path) WriteNode(out, node);
    return out;
}

// Linux XP2 RVA 0x2a53cb0
std::istream& PlayerStream::ReadPath(std::istream& in, std::vector<skip_turn::PathNode>& path) {
    read_vector(in, path, [](std::istream& input) {
        skip_turn::PathNode node;
        ReadNode(input, node);
        return node;
    });
    return in;
}

// Linux XP2 RVA 0x293b440
std::ostream& PlayerStream::WriteFormation(std::ostream& out, const movement::Formation& group) {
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

// The logical owner ID replaces the native cached player pointer.
// Linux XP2 RVA 0x293b560
std::istream& PlayerStream::ReadFormation(std::istream& in, movement::Formation& group) {
    read<Id>(in);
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
    ReadPath(in, group.cache.path);
    Read(in, group.cache.location);
    read_vector(in, group.members, read<Hash>);
    group.evaluating = false;
    group.GetAutoArchive() = group.GetComponentID().GetBits();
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

std::ostream& write_slots(std::ostream& out, const ComponentSlots& slots, const auto& entries,
                          Hash capacity, auto write_entry) {
    // Entries are allocated in blocks of eight. ComponentSlots omits trailing
    // fresh slots and stores the head at the back of the released vector.
    const auto extent = entries.size() + slots.released.size();
    if (extent > max_slots) throw std::length_error("too many component slots");
    Write(out, container_version);
    Write(out, Hash{16});
    Write(out, capacity);
    write_count(out, entries.size());
    std::vector<bool> used(capacity);
    for (const auto& [key, entry] : entries) {
        const auto slot = key & 0xffff;
        check_slot(used, slot);
        if ((entry.id & 0xffff) != slot) throw std::invalid_argument("component ID differs from slot");
        Write(out, slot);
        write_entry(entry);
    }
    Write(out, slots.serial);
    const Hash available = capacity - entries.size();
    Write(out, available);
    const Hash first = slots.released.empty() ? Hash(extent) : slots.released.back();
    const Hash last = extent < capacity ? capacity - 1 : (available ? slots.released.front() : none);
    Write(out, available ? first : none);
    Write(out, last);
    for (auto it = slots.released.rbegin(); it != slots.released.rend(); ++it) {
        check_slot(used, *it);
        Write(out, Hash(*it));
    }
    for (Hash slot = extent; slot < capacity; ++slot) {
        check_slot(used, slot);
        Write(out, slot);
    }
    return out;
}

// The container never removes unmentioned slots on a capacity match. A
// current-format free chain covering one would overwrite a live linkage.
std::istream& read_slots(std::istream& in, ComponentSlots& slots, const auto& entries,
                         Hash current, auto replace, auto read_entry) {
    const auto tag = read<Hash>(in);
    if (tag > container_version) throw std::invalid_argument("unknown component container version");
    if (tag >= max_slots && read<Hash>(in) != 16)
        throw std::invalid_argument("unsupported component slot width");
    const Hash capacity = tag == container_version ? read<Hash>(in) : max_slots;
    if (capacity > max_slots || capacity % 8 != 0)
        throw std::invalid_argument("invalid component capacity");
    if (tag == container_version && current != capacity) replace(capacity);
    const Hash count = tag < max_slots ? tag : read<Hash>(in);
    if (count > capacity || (tag == container_version && count < entries.size()))
        throw std::invalid_argument("invalid component count");
    std::vector<bool> used(capacity);
    for (Hash i = 0; i < count; ++i) {
        const auto slot = read<Hash>(in);
        check_slot(used, slot);
        read_entry(slot);
    }
    if (tag >= max_slots) Read(in, slots.serial);
    if (tag == container_version) {
        const auto free_count = read<Hash>(in);
        const auto first = read<Hash>(in);
        const auto last = read<Hash>(in);
        if (entries.size() != count || free_count != capacity - count ||
            (!free_count && (first != none || last != none)))
            throw std::invalid_argument("invalid component free list");
        std::vector<std::uint16_t> free;
        for (Hash i = 0; i < free_count; ++i) {
            const auto slot = read<Hash>(in);
            check_slot(used, slot);
            if ((!i && slot != first) || (i + 1 == free_count && slot != last))
                throw std::invalid_argument("invalid component free list endpoints");
            free.push_back(static_cast<std::uint16_t>(slot));
        }
        slots.released.assign(free.rbegin(), free.rend());
    }
    return in;
}

} // namespace

// Linux XP2 RVA 0x2b04f20
std::ostream& PlayerStream::WriteContainer(std::ostream& out, const Player::Formations& groups) {
    return write_slots(out, groups.slots, groups, groups.Capacity(),
                       [&](const auto& group) { WriteFormation(out, group); });
}

// Partial. Reject saved free chains that would overlap retained objects.
// Linux XP2 RVA 0x2b050a0
std::istream& PlayerStream::ReadContainer(std::istream& in, Player::Formations& groups) {
    return read_slots(in, groups.slots, groups, groups.Capacity(), [&](Hash capacity) {
        groups.Destroy();
        groups.Reserve(capacity);
    }, [&](Hash slot) {
        auto& group = *groups.AddAt(slot);
        ReadFormation(in, group);
        groups.SetSlotID(slot, group.id);
    });
}

// Linux XP2 RVA 0x2ba8f30
std::ostream& PlayerUnitStream::WriteContainer(std::ostream& out) const {
    const auto& owner = manager.owner;
    const auto id = owner.movement.formations.owner;
    if (&unit.grants.players.at(id) != &owner || owner.units.size() != owner.movement.units.size())
        throw std::invalid_argument("unit roster binding mismatch");
    return write_slots(out, owner.unit_slots, owner.units, owner.UnitCapacity(), [&](const auto& u) {
        if (u.owner != id || !owner.units.contains(u.id))
            throw std::invalid_argument("unit identity differs from roster");
        unit.Write(out, u, owner.movement.units.at(u.id));
    });
}

// External component stores borrow unit addresses and must release them
// while the old slot and its movement entry are both still live.
// Linux XP2 RVA 0x2babd80
void PlayerUnitStream::DestroyContainer() const {
    auto& owner = manager.owner;
    if (discard) for (auto& [id, u] : owner.units) discard(u);
    UnitManager::Clear(owner);
    owner.unit_slots.released.clear();
}

// Linux XP2 RVA 0x2babde0
void PlayerUnitStream::Reserve(Hash count) const {
    auto& owner = manager.owner;
    if (count > max_slots) throw std::length_error("unit capacity exceeds 16 bits");
    if (count > owner.UnitCapacity()) owner.unit_slots.Extend(owner.units.size(), (count + 7u) & ~7u);
}

// Partial. Host bindings are responsible for external indices and subscriptions.
// Linux XP2 RVA 0x2ba9220
std::istream& PlayerUnitStream::ReadContainer(std::istream& in) const {
    auto& owner = manager.owner;
    const auto player = owner.movement.formations.owner;
    if (&unit.grants.players.at(player) != &owner || owner.units.size() != owner.movement.units.size())
        throw std::invalid_argument("unit roster binding mismatch");
    for (const auto& [id, u] : owner.units)
        if (u.id != id || u.owner != player || !owner.movement.units.contains(id))
            throw std::invalid_argument("unit and movement slots differ");
    return read_slots(in, owner.unit_slots, owner.units, owner.UnitCapacity(), [&](Hash capacity) {
        DestroyContainer();
        Reserve(capacity);
    }, [&](Hash slot) { unit.ReadSlot(in, owner, slot); });
}

// Linux XP2 RVA 0x2b04d70
std::ostream& PlayerStream::WriteFormations(std::ostream& out, const Player::Formations& groups) {
    Write(out, Id{1});
    return WriteContainer(out, groups);
}

// Linux XP2 RVA 0x2b04da0
std::istream& PlayerStream::ReadFormations(std::istream& in, Player::Formations& groups) {
    read<Id>(in);
    return ReadContainer(in, groups);
}

namespace {
Id index_of(Definitions rows, Hash key) {
    if (key < rows.size()) return Id(key);
    const auto it = std::ranges::find(rows, key);
    return it == rows.end() ? -1 : Id(it - rows.begin());
}

Hash hash_of(Definitions rows, Id index) {
    if (Hash(index) < rows.size()) return rows[index];
    return index_of(rows, Hash(index)) < 0 ? none : Hash(index);
}

void write_types(std::ostream& out, Definitions rows, const std::vector<Id>& values) {
    write_count(out, values.size());
    for (Id entry : values) Write(out, hash_of(rows, entry));
}

void read_types(std::istream& in, Definitions rows, std::vector<Id>& values) {
    read_vector(in, values, [rows](std::istream& input) { return index_of(rows, read<Hash>(input)); });
}

template<class T>
void write_array(std::ostream& out, Definitions rows, const std::vector<T>& values) {
    if (values.size() != rows.size()) throw std::invalid_argument("player definition array size mismatch");
    write_count(out, rows.size());
    for (std::size_t i = 0; i < rows.size(); ++i) {
        Write(out, rows[i]);
        Write(out, values[i]);
    }
}

template<class T>
void read_array(std::istream& in, Definitions rows, std::vector<T>& values) {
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
std::ostream& PlayerStream::WriteGoodies(std::ostream& out, const std::vector<Id>& counts) const {
    Write(out, Id{1});
    write_array(out, goodies, counts);
    return out;
}

// Linux XP2 RVA 0x2b06180
std::istream& PlayerStream::ReadGoodies(std::istream& in, std::vector<Id>& counts) const {
    read<Id>(in);
    read_array(in, goodies, counts);
    return in;
}

// Linux XP2 RVA 0x2a562e0
std::ostream& PlayerStream::WriteBonuses(std::ostream& out, const player_effects::Bonuses& bonuses) {
    Write(out, Id{4});
    write_count(out, bonuses.flat.size());
    for (const auto& entry : bonuses.flat) {
        Write(out, entry.hash);
        Write(out, entry.amount);
    }
    return out;
}

// Linux XP2 RVA 0x2a56330
std::istream& PlayerStream::ReadBonuses(std::istream& in, player_effects::Bonuses& bonuses) {
    const auto version = read<Id>(in);
    for (auto& entry : bonuses.flat) entry.amount = 0;
    if (version > 3) {
        const auto count = read<Hash>(in);
        for (Hash i = 0; i < count; ++i) {
            const auto index = bonuses.GetTypeIndex(read<Hash>(in));
            const auto value = read<Id>(in);
            if (index >= 0) bonuses.flat.at(index).amount = value;
        }
    } else {
        const auto count = read<Hash>(in);
        for (Hash i = 0; i < count; ++i) {
            const auto value = read<Id>(in);
            if (i < bonuses.flat.size()) bonuses.flat[i].amount = value;
        }
        if (version <= 2) {
            const int obsolete = version == 2 ? 5 : 4;
            for (int i = 0; i < obsolete; ++i) {
                const auto size = read<Hash>(in);
                for (Hash j = 0; j < size; ++j) read<Id>(in);
            }
        }
    }
    return in;
}

namespace {
Id era_index(const Configuration& config, Hash key) {
    if (key < config.eras.size()) return Id(key);
    const auto it = std::ranges::find(config.eras, key, &Era::type);
    return it == config.eras.end() ? -1 : Id(it - config.eras.begin());
}
} // namespace

// Linux XP2 RVA 0x2aee400
std::ostream& PlayerStream::WriteEras(std::ostream& out, const Player& player) const {
    Write(out, Id{2});
    for (Id value : {player.era, player.game_era}) {
        const Id index = era_index(config, Hash(value));
        Write(out, index == -1 ? none : config.eras[index].type);
    }
    return out;
}

// Linux XP2 RVA 0x2aee450
std::istream& PlayerStream::ReadEras(std::istream& in, Player& player) const {
    const auto version = read<Id>(in);
    player.era = era_index(config, read<Hash>(in));
    player.game_era = version >= 2 ? era_index(config, read<Hash>(in)) : -1;
    return in;
}

// XP2 writes the feature as a signed integer but reads it via FeatureTypes.
// Linux XP2 RVA 0x2b4ecc0
std::ostream& PlayerStream::WriteChop(std::ostream& out, const Player::Chop& entry) {
    Write(out, entry.feature);
    Write(out, entry.ban);
    Write(out, entry.yield);
    return Write(out, entry.amount);
}

// Linux XP2 RVA 0x2b4ed10
std::istream& PlayerStream::ReadChop(std::istream& in, Player::Chop& entry) const {
    entry.feature = index_of(features, read<Hash>(in));
    Read(in, entry.ban);
    Read(in, entry.yield);
    return Read(in, entry.amount);
}

// Linux XP2 RVA 0x2b4ed60
std::ostream& PlayerStream::WritePillage(std::ostream& out, const Player::Pillage& entry) const {
    Write(out, entry.plunder);
    Write(out, hash_of(improvements, entry.improvement));
    districts.Write(out, entry.district);
    return Write(out, entry.amount);
}

// Linux XP2 RVA 0x2b4edb0
std::istream& PlayerStream::ReadPillage(std::istream& in, Player::Pillage& entry) const {
    Read(in, entry.plunder);
    entry.improvement = index_of(improvements, read<Hash>(in));
    entry.district = districts.Read(in);
    return Read(in, entry.amount);
}

namespace {
using enum PlayerPart;
constexpr PlayerPart before_eras[]{
    congress, cities, diplomacy, districts, names, culture, espionage, religion,
    resources, stats, techs, treasury
};
constexpr PlayerPart after_eras[]{
    trade, great_people_points, influence, quests, excluded_component,
    improvements, governors, cultural_identity, heroes
};
constexpr PlayerPart participant_parts[]{
    control, influence_map, planning, city_manager, culture_ai, diplomatic, economic,
    governors_ai, grand_strategic, homeland, military, research, tactical, targets, behavior_trees
};

// Local binding. XP2 stores policy data in the player culture component.
policies::PlayerPolicies* research_bindings(const Player& player, const PlayerRecords& records) {
    if (!records.tech_rules && !records.culture_catalog) return nullptr;
    auto* active = player.active_upkeep();
    auto* grants = player.roster ? &player.roster->player.world.cities.grants
                                 : player.game ? player.game->grants : nullptr;
    if (records.tech_rules && (!player.GetTechs() ||
        (active ? &active->tech_rules : &grants->techs) != records.tech_rules))
        throw std::invalid_argument("missing or mismatched player technology state");
    auto* catalog = records.culture_catalog;
    if (!catalog) return nullptr;
    auto* culture = player.GetCulture();
    if (!culture || (active ? &active->civic_rules : &grants->civics) != &catalog->game)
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

void check_bindings(const Player& player, const PlayerRecords& records) {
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
        &records.name_manager->grants.game.players.at(player.id) != &player))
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
        records.district_stream->manager.owner != &player))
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
        if (religion.id != player.id || (religion.parent && religion.parent != &player) ||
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
        if (manager.player.id != player.id || (manager.player.parent && manager.player.parent != &player) ||
            (identity && identity != &manager.player) || (city_governors && city_governors != &manager) ||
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
            (q.state.parent && q.state.parent != &q.owner) ||
            (player.GetQuests() && player.GetQuests() != &q.state))
            throw std::invalid_argument("quests belong to another player");
    }
    if (records.improvements_stream) {
        const auto& state = records.improvements_stream->state;
        const auto* view = player.GetImprovements();
        if (state.parent != &player || (view && (view->player != player.id || view->improvements != &state)))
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
    if (&records.bonuses.player != &player || records.formations.owner != player.id ||
        (player.GetFormations() && player.GetFormations() != &records.formations))
        throw std::invalid_argument("player record bindings differ from player");
}
} // namespace

// Linux XP2 RVA 0x2b4ee00
std::ostream& PlayerStream::WritePlayer(std::ostream& out, const Player& player,
                                       const PlayerRecords& records, const Writer& write) const {
    check_bindings(player, records);
    auto* policies = research_bindings(player, records);
    if (records.great_people_points_stream && !records.great_people_points_stream->points.GetPlayer())
        throw std::invalid_argument("unattached Great Person points in player writer");
    if (records.influence_stream && records.influence_stream->envoys.influence.owner != player.id)
        throw std::invalid_argument("unbound influence owner");
    auto component = [&](PlayerPart part) {
        if (part == PlayerPart::congress && records.congress_stream)
            records.congress_stream->WriteCongress(out, records.bonuses);
        else if (part == PlayerPart::influence && records.influence_stream)
            records.influence_stream->WriteInfluence(out);
        else if (part == PlayerPart::quests && records.quests_stream)
            records.quests_stream->WriteQuests(out);
        else if (part == PlayerPart::improvements && records.improvements_stream)
            records.improvements_stream->WriteImprovements(out);
        else if (part == PlayerPart::cities && records.cities) records.cities->Write(out);
        else if (part == PlayerPart::diplomacy && records.diplomacy_stream)
            records.diplomacy_stream->WriteDiplomacy(out);
        else if (part == PlayerPart::districts && records.district_stream)
            records.district_stream->WriteDistricts(out);
        else if (part == PlayerPart::names && records.name_manager) out << *records.name_manager;
        else if (part == PlayerPart::culture && policies)
            research::stream::WritePlayerCulture(out, *records.culture_catalog, *player.GetCulture(), *policies);
        else if (part == PlayerPart::techs && records.tech_rules)
            research::stream::WritePlayerTechs(out, *records.tech_rules, *player.GetTechs());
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

// Linux XP2 RVA 0x2a567a0
player_effects::Bonuses& PlayerStream::AssignBonuses(player_effects::Bonuses& target,
                                                      const player_effects::Bonuses& source) {
    target.flat = source.flat;
    return target;
}

// Linux XP2 RVA 0x2b505f0
std::istream& PlayerStream::ReadVersionedBonuses(std::istream& in, player_effects::Bonuses& bonuses,
                                                 Id version, Id since, const player_effects::Bonuses& fallback) {
    if (version < since) AssignBonuses(bonuses, fallback);
    else ReadBonuses(in, bonuses);
    return in;
}

// Linux XP2 RVA 0x2b50620
std::istream& PlayerStream::ReadVersionedEspionage(std::istream& in, const PlayerSpyStream& spies,
                                                   Id version, Id since, const PlayerSpyStream& fallback) {
    if (version < since) spies.state.Assign(fallback.state, spies.captivity, fallback.captivity);
    else spies.ReadEspionage(in);
    return in;
}

// Linux XP2 RVA 0x2b507b0
std::istream& PlayerStream::ReadVisibility(std::istream& in, Values& values,
                                           Id version, Id since, const Values& fallback) {
    if (version < since) values = fallback;
    else read_ints(in, values);
    return in;
}

// Linux XP2 RVA 0x2b507e0
std::istream& PlayerStream::ReadPromotionClasses(std::istream& in, Values& values,
                                                 Id version, Id since, const Values& fallback) const {
    if (version < since) values = fallback;
    else read_types(in, promotion_classes, values);
    return in;
}

// Linux XP2 RVA 0x2b50810
std::istream& PlayerStream::ReadNavalDistricts(std::istream& in, Values& values,
                                               Id version, Id since, const Values& fallback) const {
    if (version < since) values = fallback;
    else read_types(in, districts.rows, values);
    return in;
}

// Linux XP2 RVA 0x2b50860
std::istream& PlayerStream::ReadProjects(std::istream& in, Values& values,
                                         Id version, Id since, const Values& fallback) const {
    if (version < since) values = fallback;
    else read_array(in, projects.rows, values);
    return in;
}

// Linux XP2 RVA 0x2b50890
std::istream& PlayerStream::ReadChops(std::istream& in, std::vector<Player::Chop>& values,
                                      Id version, Id since, const std::vector<Player::Chop>& fallback) const {
    if (version < since) values = fallback;
    else read_vector(in, values, [&](std::istream& input) {
        Player::Chop entry;
        ReadChop(input, entry);
        return entry;
    });
    return in;
}

// Linux XP2 RVA 0x2b508c0
std::istream& PlayerStream::ReadPillages(std::istream& in, std::vector<Player::Pillage>& values,
                                         Id version, Id since, const std::vector<Player::Pillage>& fallback) const {
    if (version < since) values = fallback;
    else read_vector(in, values, [&](std::istream& input) {
        Player::Pillage entry;
        ReadPillage(input, entry);
        return entry;
    });
    return in;
}

// Linux XP2 RVA 0x2b508f0
std::istream& PlayerStream::ReadIntegers(std::istream& in, Values& values,
                                         Id version, Id since, const Values& fallback) {
    if (version < since) values = fallback;
    else read_ints(in, values);
    return in;
}

// Linux XP2 RVA 0x2b50920
std::istream& PlayerStream::ReadReplacements(std::istream& in, Values& values,
                                             Id version, Id since, const Values& fallback) const {
    if (version < since) values = fallback;
    else {
        const auto count = read<Hash>(in);
        for (Hash i = 0; i < count; ++i) {
            const auto key = index_of(improvements, read<Hash>(in));
            const auto value = index_of(improvements, read<Hash>(in));
            if (key >= 0) values.at(key) = value;
        }
    }
    return in;
}

// Legacy external components are consumed through the same host boundary as
// their current counterparts. Legacy initialization calls consume no bytes.
// Linux XP2 RVA 0x2b4f490
std::istream& PlayerStream::ReadPlayer(std::istream& in, Player& player, PlayerRecords records,
                                      const Reader& consume) const {
    check_bindings(player, records);
    auto* policies = research_bindings(player, records);
    auto component = [&](PlayerPart part) {
        if (part == PlayerPart::congress && records.congress_stream)
            records.congress_stream->ReadCongress(in, records.bonuses);
        else if (part == PlayerPart::influence && records.influence_stream)
            records.influence_stream->ReadInfluence(in, player.id);
        else if (part == PlayerPart::quests && records.quests_stream)
            records.quests_stream->ReadQuests(in);
        else if (part == PlayerPart::improvements && records.improvements_stream)
            records.improvements_stream->ReadImprovements(in);
        else if (part == PlayerPart::cities && records.cities) records.cities->Read(in);
        else if (part == PlayerPart::diplomacy && records.diplomacy_stream)
            records.diplomacy_stream->ReadDiplomacy(in);
        else if (part == PlayerPart::districts && records.district_stream)
            records.district_stream->ReadDistricts(in);
        else if (part == PlayerPart::names && records.name_manager) in >> *records.name_manager;
        else if (part == PlayerPart::culture && policies)
            research::stream::ReadPlayerCulture(in, *records.culture_catalog, *player.EditCulture(), *policies);
        else if (part == PlayerPart::techs && records.tech_rules)
            research::stream::ReadPlayerTechs(in, *records.tech_rules, *player.EditTechs());
        else if (part == PlayerPart::resources && records.resources_stream)
            records.resources_stream->ReadResources(in);
        else if (part == PlayerPart::treasury && records.treasury_stream)
            records.treasury_stream->ReadTreasury(in);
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
        else if (!consume || !consume(part, in, player)) throw std::logic_error("missing player component reader");
        if (!in) throw std::runtime_error("short player component");
    };
    const auto version = ReadPrefix(in, player);
    if (version < 1 || version > 47) throw std::invalid_argument("unsupported player body version");
    ReadFormations(in, records.formations);
    ReadGoodies(in, records.player_goodies);
    ReadVersionedBonuses(in, records.bonuses, version, 3, player_effects::Bonuses{player});
    for (auto part : before_eras) {
        if (part == PlayerPart::congress && version < 36) continue;
        if (part != PlayerPart::espionage) {
            component(part);
        } else if (records.spy_stream) {
            const auto& spies = *records.spy_stream;
            PlayerEspionage empty{player.id};
            elimination::Captivity captivity;
            ReadVersionedEspionage(in, spies, version, 6, {empty, captivity, spies.commands, spies.operations});
            if (!in) throw std::runtime_error("short player espionage component");
        } else component(version < 6 ? PlayerPart::reset_espionage : part);
    }
    if (records.unit_stream) records.unit_stream->Read(in);
    else component(PlayerPart::units);
    ReadEras(in, player);
    for (auto part : after_eras) {
        if ((part == PlayerPart::excluded_component && version < 5) ||
            (part == PlayerPart::improvements && version < 14) ||
            (part == PlayerPart::governors && version < 15) ||
            (part == PlayerPart::cultural_identity && version < 19) ||
            (part == PlayerPart::heroes && version < 47)) break;
        component(part);
    }

    if (player.ever_alive) {
        read_array(in, units, player.encountered_units);
        if (version >= 13) read_array(in, features, player.revealed_features);
        if (version >= 20) read_array(in, continents, player.found_continents);
        for (auto part : participant_parts) {
            if (part == PlayerPart::influence_map && version < 10) {
                component(PlayerPart::update_influence_map);
                continue;
            }
            if (part == PlayerPart::governors_ai && version < 16) continue;
            component(part);
            if (part == PlayerPart::planning && version < 18) {
                component(PlayerPart::legacy_flavors);
                if (version == 1) component(PlayerPart::initialize_city_manager);
            }
        }
        if (version >= 9) {
            const auto count = read<Id>(in);
            if (count < 0) throw std::invalid_argument("negative agenda count");
            player.agendas.resize(count, -1);
            for (Id i = 0; i < count; ++i) {
                const auto key = read<Hash>(in);
                if (key == none) continue;
                player.agendas[i] = index_of(agendas, key);
                if (initialize_agenda) initialize_agenda(player, player.agendas[i]);
            }
        }
        ReadVisibility(in, player.agenda_visibility, version, 22, player.agenda_visibility);
        ReadPromotionClasses(in, player.foreign_continent_units, version, 40, player.foreign_continent_units);
        ReadNavalDistricts(in, player.naval_districts, version, 40, player.naval_districts);
        if (version >= 11) read_types(in, improvements, player.allowed_improvements);
        player.allowed_projects.assign(projects.rows.size(), 0);
        ReadProjects(in, player.allowed_projects, version, 37, player.allowed_projects);
        player.chop_behaviors.clear();
        ReadChops(in, player.chop_behaviors, version, 41, player.chop_behaviors);
        player.additional_pillage.clear();
        ReadPillages(in, player.additional_pillage, version, 42, player.additional_pillage);
        player.co2_reductions.fill(0);
        Values reductions(player.co2_reductions.size());
        ReadIntegers(in, reductions, version, 43, reductions);
        if (reductions.size() != player.co2_reductions.size())
            throw std::invalid_argument("unexpected player emissions vector size");
        std::ranges::copy(reductions, player.co2_reductions.begin());
    }

    component(PlayerPart::properties);
    player.hut_replacements.assign(improvements.size(), -1);
    ReadReplacements(in, player.hut_replacements, version, 46, player.hut_replacements);
    if (version < 46) {
        Values old;
        read_types(in, improvements, old);
        for (auto type : old) {
            if (type < 0) throw std::invalid_argument("unknown legacy village replacement");
            player.hut_replacements.at(type) = index_of(improvements, MakeHash("IMPROVEMENT_GOODY_HUT"));
        }
    }
    if (version >= 23) read_types(in, random_events, player.avoided_events);
    ReadIntegers(in, player.terrain_work_impassable, version, 29, player.terrain_work_impassable);
    ReadIntegers(in, player.random_event_no_unit_damage, version, 38, player.random_event_no_unit_damage);
    ReadIntegers(in, player.opposing_damage, version, 38, player.opposing_damage);
    player.InitializeListeners(player.game->effects);
    return in;
}

} // namespace c6::initialization
