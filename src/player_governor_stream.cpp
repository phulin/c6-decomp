#include "c6/player_governor_stream.hpp"

#include "c6/message_stream.hpp"
#include "c6/string_stream.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6::initialization {
namespace {
using Id = governors::Int;
using Hash = governors::Hash;
using message_stream::Read;
using message_stream::Write;

template<class T>
T take(std::istream& in) {
    T value;
    Read(in, value);
    return value;
}

void count(std::ostream& out, std::size_t n) {
    if (n > UINT32_MAX) throw std::length_error("governor sequence exceeds size field");
    Write(out, Hash(n));
}

void write_city(std::ostream& out, WorkerCityID key) {
    Write(out, NotificationTarget{std::int16_t(key.owner), 2, key.id});
}

WorkerCityID read_city(std::istream& in) {
    const auto key = take<NotificationTarget>(in);
    if (key.type != 2) throw std::invalid_argument("expected governor city ID");
    return {key.owner, key.id};
}

void check_promotions(const governors::Governors& state, const governors::Instance& g) {
    if (g.promotions.size() != state.rules.promotions.size())
        throw std::invalid_argument("governor promotion definitions differ from storage");
}

constexpr Hash container_version = 0x10001, max_slots = 0x10000;

void visit_slot(std::vector<bool>& used, Hash slot) {
    if (slot >= used.size() || used[slot]) throw std::invalid_argument("invalid or duplicate governor slot");
    used[slot] = true;
}
} // namespace

// Linux XP2 RVA 0x2a6b4b0
std::ostream& PlayerGovernorStream::WriteIdentity(std::ostream& out) const {
    const auto& p = state.player;
    Write(out, Id{10});
    for (Id value : {p.extra_capital_radius, p.domestic_route_q8, p.martial_law_modifier,
            p.combat_foreign, p.combat_local, p.combat_golden, p.pillage_foreign, p.pillage_local,
            p.skip_free_city, p.foreign_work_q8, p.domestic_work_q8, p.foreign_wonder_q8,
            p.domestic_wonder_q8, p.loyal_coast})
        Write(out, value);
    return out;
}

// Linux XP2 RVA 0x2a6b5b0
std::istream& PlayerGovernorStream::ReadIdentity(std::istream& in) const {
    auto& p = state.player;
    const Id version = take<Id>(in);
    const auto field = [&](Id since) { return version >= since ? take<Id>(in) : 0; };
    Read(in, p.extra_capital_radius);
    p.domestic_route_q8 = field(2);
    p.martial_law_modifier = field(3);
    p.combat_foreign = field(4);
    p.combat_local = field(4);
    p.combat_golden = field(10);
    p.pillage_foreign = field(5);
    p.pillage_local = field(5);
    p.skip_free_city = field(6);
    p.foreign_work_q8 = field(7);
    p.domestic_work_q8 = field(7);
    p.foreign_wonder_q8 = field(9);
    p.domestic_wonder_q8 = field(9);
    p.loyal_coast = field(8);
    return in;
}

// Linux XP2 RVA 0x20e97f0
Hash PlayerGovernorStream::GovernorHash(Hash index) const {
    const auto& rules = state.rules;
    if (index < rules.governors.size()) return rules.governors[index].hash;
    return rules.FindGovernor(index) ? index : UINT32_MAX;
}

// Linux XP2 RVA 0x20e9f00
Id PlayerGovernorStream::GovernorIndex(Hash key) const {
    const auto* def = state.rules.FindGovernor(key);
    return def ? Id(def - state.rules.governors.data()) : -1;
}

// Linux XP2 RVA 0x20e8190
void PlayerGovernorStream::WriteIndexToHash(std::ostream& out, Hash index) const {
    Write(out, GovernorHash(index));
}

// Linux XP2 RVA 0x2bf6cb0
std::ostream& PlayerGovernorStream::WriteType(std::ostream& out, Id type) const {
    WriteIndexToHash(out, Hash(type));
    return out;
}

// Linux XP2 RVA 0x2bf6ce0
std::istream& PlayerGovernorStream::ReadType(std::istream& in, Id& type) const {
    type = GovernorIndex(take<Hash>(in));
    return in;
}

// Linux XP2 RVA 0x2b0cef0
void PlayerGovernorStream::SkipTypes(std::istream& in) const {
    Id ignored;
    for (auto n = take<Hash>(in); n; --n) ReadType(in, ignored);
}

// Linux XP2 RVA 0x2119840
Id PlayerGovernorStream::PromotionIndex(Hash key) const {
    const auto& defs = state.rules.promotions;
    if (key < defs.size()) return Id(key);
    const auto it = std::ranges::find(defs, key, &governors::Promotion::hash);
    return it == defs.end() ? -1 : Id(it - defs.begin());
}

// Linux XP2 RVA 0x2a37990
bool PlayerGovernorStream::WritePromotions(std::ostream& out, const Instance& g) const {
    check_promotions(state, g);
    count(out, g.promotions.size());
    for (std::size_t i = 0; i < g.promotions.size(); ++i) {
        Write(out, state.rules.promotions[i].hash);
        Write(out, bool(g.promotions[i]));
    }
    return true;
}

// Linux XP2 RVA 0x2a38670
bool PlayerGovernorStream::ReadPromotions(std::istream& in, Instance& g) const {
    check_promotions(state, g);
    for (auto n = take<Hash>(in); n; --n) {
        const auto i = PromotionIndex(take<Hash>(in));
        const bool value = take<bool>(in);
        if (i >= 0) g.promotions[i] = value;
    }
    return true;
}

// Linux XP2 RVA 0x2a37b50
bool PlayerGovernorStream::ReadVersionedPromotions(std::istream& in, Instance& g,
                                                 Id version, Id since, bool fallback) const {
    if (version >= since) return ReadPromotions(in, g);
    check_promotions(state, g);
    std::ranges::fill(g.promotions, fallback);
    return true;
}

// Linux XP2 RVA 0x2a36ab0
std::ostream& PlayerGovernorStream::WriteGrievance(std::ostream& out, const Grievance& value) {
    Write(out, Id{1});
    Write(out, value.first);
    return Write(out, value.second);
}

// Linux XP2 RVA 0x2a36af0
std::istream& PlayerGovernorStream::ReadGrievance(std::istream& in, Grievance& value) {
    take<Id>(in);
    Read(in, value.first);
    return Read(in, value.second);
}

// Linux XP2 RVA 0x2a37a20
std::ostream& PlayerGovernorStream::WriteGrievances(std::ostream& out, const std::vector<Grievance>& values) {
    count(out, values.size());
    for (const auto& value : values) WriteGrievance(out, value);
    return out;
}

// Linux XP2 RVA 0x2a38a80
void PlayerGovernorStream::LoadGrievances(std::istream& in, std::vector<Grievance>& values) {
    values.clear();
    for (auto n = take<Hash>(in); n; --n) ReadGrievance(in, values.emplace_back());
}

// Linux XP2 RVA 0x2a36430
std::ostream& PlayerGovernorStream::WriteInstance(std::ostream& out, const Instance& g) const {
    Write(out, Id{16});
    Write(out, g.id);
    WriteType(out, g.type);
    message_stream::WriteString(out, g.name);
    write_city(out, g.assigned);
    for (Id value : {g.owner, g.turns_on_site, g.pressure, g.domestic, g.foreign, g.domestic_once, g.foreign_once})
        Write(out, value);
    Write(out, g.established);
    for (Id value : {g.neutralized, g.neutralized_indefinitely, g.per_title, g.alliance_points,
            g.ignore_pressure, g.feature_no_improvement_appeal, g.prevent_structural_damage})
        Write(out, value);
    Write(out, g.foreign_major);
    Write(out, g.resource_power_change);
    Write(out, g.faith_purchase_districts);
    Write(out, g.extra_heal);
    count(out, g.turns.size());
    for (auto [city, turns] : g.turns) {
        write_city(out, city);
        Write(out, turns);
    }
    WritePromotions(out, g);
    Write(out, g.city_state);
    return WriteGrievances(out, g.grievances);
}

// Linux XP2 RVA 0x2a36660
std::istream& PlayerGovernorStream::ReadInstance(std::istream& in, Instance& g) const {
    const Id version = take<Id>(in);
    const auto field = [&](Id since) { return version >= since ? take<Id>(in) : 0; };
    Read(in, g.id);
    ReadType(in, g.type);
    message_stream::ReadString(in, g.name);
    g.assigned = read_city(in);
    Read(in, g.owner);
    Read(in, g.turns_on_site);
    Read(in, g.pressure);
    g.domestic = field(5);
    g.foreign = field(5);
    g.domestic_once = field(16);
    g.foreign_once = field(16);
    g.established = version >= 2 && take<bool>(in);
    g.neutralized = field(6);
    g.neutralized_indefinitely = field(15);
    g.per_title = field(7);
    g.alliance_points = field(9);
    g.ignore_pressure = field(9);
    g.feature_no_improvement_appeal = field(10);
    g.prevent_structural_damage = field(11);
    g.foreign_major = version >= 8 && take<bool>(in);
    g.resource_power_change = field(12);
    g.faith_purchase_districts = field(13);
    g.extra_heal = field(14);
    if (version >= 3) {
        for (Id n = take<Id>(in); n > 0; --n) {
            const auto city = read_city(in);
            g.turns[city] = take<Id>(in);
        }
    }
    ReadVersionedPromotions(in, g, version, 4, false);
    g.city_state = version >= 4 && take<bool>(in);
    if (version >= 9) LoadGrievances(in, g.grievances);
    return in;
}

// Linux XP2 RVA 0x2b0cd30
std::ostream& PlayerGovernorStream::WriteContainer(std::ostream& out) const {
    const auto& free = state.free_slots;
    if (state.capacity > max_slots || state.capacity % 8 ||
        state.capacity != state.instances.size() + free.size())
        throw std::invalid_argument("invalid governor capacity");
    Write(out, container_version);
    Write(out, Hash{16});
    Write(out, state.capacity);
    count(out, state.instances.size());
    std::vector<bool> used(state.capacity);
    for (const auto& [slot, g] : state.instances) {
        visit_slot(used, slot);
        Write(out, Id(slot));
        WriteInstance(out, g);
    }
    Write(out, state.generation);
    count(out, free.size());
    Write(out, free.empty() ? UINT32_MAX : free.front());
    Write(out, free.empty() ? UINT32_MAX : free.back());
    for (Hash slot : free) {
        visit_slot(used, slot);
        Write(out, slot);
    }
    return out;
}

// Partial. Reject inconsistent free chains instead of overwriting retained live entries.
// Linux XP2 RVA 0x2b0cf40
std::istream& PlayerGovernorStream::ReadContainer(std::istream& in) const {
    const Hash tag = take<Hash>(in);
    if (tag > container_version || (tag >= max_slots && take<Hash>(in) != 16))
        throw std::invalid_argument("unsupported governor container header");
    const Hash capacity = tag == container_version ? take<Hash>(in) : max_slots;
    if (capacity > max_slots || capacity % 8) throw std::invalid_argument("invalid governor capacity");
    if (tag == container_version && capacity != state.capacity) {
        state.DestroyInstances();
        state.Reserve(capacity);
    }
    const Hash active = tag < max_slots ? tag : take<Hash>(in);
    if (active > capacity) throw std::invalid_argument("invalid governor count");
    std::vector<bool> used(capacity);
    for (Hash i = 0; i < active; ++i) {
        const Hash slot = take<Hash>(in);
        visit_slot(used, slot);
        ReadInstance(in, *state.AddAt(slot));
    }
    if (tag >= max_slots) Read(in, state.generation);
    if (tag == container_version) {
        const Hash n = take<Hash>(in);
        const Hash first = take<Hash>(in);
        const Hash last = take<Hash>(in);
        if (state.instances.size() != active || n != capacity - active ||
            (!n && (first != UINT32_MAX || last != UINT32_MAX)))
            throw std::invalid_argument("invalid governor free list");
        std::deque<Hash> free;
        for (Hash i = 0; i < n; ++i) {
            const Hash slot = take<Hash>(in);
            visit_slot(used, slot);
            if ((!i && slot != first) || (i + 1 == n && slot != last))
                throw std::invalid_argument("invalid governor free list endpoints");
            free.push_back(slot);
        }
        state.free_slots.swap(free);
    }
    return in;
}

// Linux XP2 RVA 0x2b09260
std::ostream& PlayerGovernorStream::WriteGovernors(std::ostream& out) const {
    Write(out, Id{6});
    Write(out, state.points);
    WriteContainer(out);
    Write(out, state.indefinite);
    Write(out, state.considered);
    WriteType(out, state.target);
    return Write(out, state.favor);
}

// Linux XP2 RVA 0x2b092e0
std::istream& PlayerGovernorStream::ReadGovernors(std::istream& in) const {
    const Id version = take<Id>(in);
    if (version == 1) {
        take<Id>(in);
        SkipTypes(in);
        ReadContainer(in);
        SkipTypes(in);
    } else {
        Read(in, state.points);
        ReadContainer(in);
    }
    state.indefinite = version >= 6 ? take<Id>(in) : 0;
    state.considered = version >= 4 && take<bool>(in);
    if (version >= 5) ReadType(in, state.target);
    else state.target = -1;
    state.favor = version >= 5 ? take<Id>(in) : 0;
    state.sync(); // Rebuild borrowed simulation views without replaying appointment effects.
    return in;
}

} // namespace c6::initialization
