#include "c6/religion.hpp"

#include <algorithm>
#include <limits>
#include <stdexcept>

namespace c6::religion {
namespace {

using I32 = std::int32_t;
using I64 = std::int64_t;

I32 add(I32 a, I32 b) { return I32(I64{a} + b); }
I32 subtract(I32 a, I32 b) { return I32(I64{a} - b); }
Q8 whole(I32 n) { return Q8(I64{n} * 256); }
Q8 multiply(Q8 a, Q8 b) { return Q8((I64{a} * b) >> 8); }
Q8 divide(Q8 a, Q8 b) {
    if (!b) throw std::domain_error("zero Q8 divisor in city religion");
    return Q8((I64{a} * 256) / b);
}

Q8 total_pressure(const List& list) {
    Q8 total = 0;
    for (const auto& row : list) total = add(total, row.pressure);
    return total;
}

// The live and simulation paths repeat this calculation with different
// handling of nonpositive total pressure.
void allocate(List& list, I32 population, Q8 total) {
    const auto quota = divide(total, whole(population));
    auto remaining = population;
    for (auto& row : list) {
        row.followers = divide(row.pressure, quota) >> 8;
        remaining = subtract(remaining, row.followers);
        row.remainder = subtract(row.pressure, multiply(whole(row.followers), quota));
    }
    for (; remaining > 0; --remaining) {
        ReligionInCity* best = nullptr;
        Q8 largest = 0;
        for (auto& row : list) {
            if (row.remainder >= largest) {
                largest = row.remainder;
                best = &row;
            }
        }
        if (largest <= 0) break;
        best->followers = add(best->followers, 1);
        best->remainder = 0;
    }
}

const ReligionData* adopted_religion(const PlayerReligion& owner, const GameReligion& game) {
    if (!owner.adopts_ally_religions || owner.suzerain == none) return nullptr;
    const auto* founded = game.GetReligionCreatedByPlayer(owner.suzerain);
    return founded && founded->type > 0 ? founded : nullptr;
}

} // namespace

// Linux XP2 RVA 0x2a16d90
const ReligionData* GameReligion::GetReligion(Id type) const {
    for (const auto& row : religions) if (row.type == type) return &row;
    return nullptr;
}

// Linux XP2 RVA 0x2a16e00
const ReligionData* GameReligion::GetReligionCreatedByPlayer(Id player) const {
    for (const auto& row : religions) if (row.founder == player) return &row;
    return nullptr;
}

// Linux XP2 RVA 0x2b60fc0
bool PlayerReligion::HasCreatedReligion(const GameReligion& game) const {
    const auto* row = game.GetReligionCreatedByPlayer(id);
    return row && row->type > 0;
}

// Linux XP2 RVA 0x2b5ee20
Id PlayerReligion::GetReligionTypeCreated(const GameReligion& game) const {
    const auto* row = game.GetReligionCreatedByPlayer(id);
    return row ? row->type : none;
}

// Linux XP2 RVA 0x28c2c70
void CityReligion::Initialize(const CityView& city) {
    parent = &city;
    entries.clear();
}

// Linux XP2 RVA 0x28c2d50
void CityReligion::DoConquest(Id previous, Id responsible, const CityView& city,
                             const GameReligion& game) {
    parent = &city;
    RecomputeFollowers(previous, responsible, game);
}

// Linux XP2 RVA 0x2002a80
Id CityReligion::GetMajorityReligion() const {
    return majority;
}

// Linux XP2 RVA 0x28c4e10
void CityReligion::SetMajorityReligion(Id type) {
    if (majority != none) previous_majority = majority;
    majority = type;
}

// Linux XP2 RVA 0x28c3530
I32 CityReligion::GetNumFollowers(Id type) const {
    for (const auto& row : entries) if (row.type == type) return row.followers;
    return 0;
}

// Linux XP2 RVA 0x28c4200
bool CityReligion::HasBeenInitiated(Id type) const {
    const auto it = std::ranges::find(entries, type, &ReligionInCity::type);
    return it != entries.end() && it->initiated;
}

// Linux XP2 RVA 0x28c42b0
void CityReligion::SetInitiated(Id type, bool initiated) {
    const auto it = std::ranges::find(entries, type, &ReligionInCity::type);
    if (it != entries.end()) it->initiated = initiated;
}

// Linux XP2 RVA 0x28c4360
bool CityReligion::CanConvert(const GameReligion& game) const {
    return !adopted_religion(parent->owner, game);
}

// Linux XP2 RVA 0x28c32f0
Id CityReligion::ComputeReligiousMajority(const GameReligion& game, const List* list) const {
    if (const auto* adopted = adopted_religion(parent->owner, game)) return adopted->type;
    I32 total = 0;
    I32 followers = -1;
    Q8 pressure = 0;
    Id result = none;
    for (const auto& row : list ? *list : entries) {
        if (row.followers >= followers && row.pressure >= pressure) {
            followers = row.followers;
            pressure = row.pressure;
            result = row.type;
        }
        total = add(total, row.followers);
    }
    return add(followers, followers) >= total ? result : none;
}

// Linux XP2 RVA 0x28c2da0
void CityReligion::RecomputeFollowers(Id previous, Id responsible, const GameReligion& game) {
    const auto old_count = GetNumFollowers(previous);
    const auto population = parent->city.population;
    if (population <= 0) return;

    auto total = total_pressure(entries);
    if (total <= 0) {
        total = whole(game.rules.atheism_per_pop);
        entries.assign(1, ReligionInCity{none, 1, total});
    }
    allocate(entries, population, total);

    const auto current = ComputeReligiousMajority(game);
    SetMajorityReligion(current);
    const auto count = GetNumFollowers(current);
    if (previous == current && old_count == count) return;

    const auto& owner = parent->owner;
    const bool initiated = HasBeenInitiated(current);
    if (!initiated && owner.level == minor_level) {
        const auto* data = game.GetReligion(current);
        if (data && data->awards_envoy) game.effects.GiveFreeTokenToPlayer(data->founder, owner.id);
    }
    game.effects.CityChangedReligion(*this, previous, current);
    if (!initiated) SetInitiated(current, true);
    game.effects.ReportReligion(*this, current);
    game.effects.PlayerSignal(responsible, parent->owner.id, current);
    if (responsible != none && responsible != parent->owner.id &&
        owner.HasCreatedReligion(game) && owner.GetReligionTypeCreated(game) != current) {
        game.effects.SetHasCityConvertedBy(owner.id, responsible, *this);
    }
    game.MarkNearbyCitiesDirty(parent->location);
    game.effects.ReportFollowers(*this);
}

// Linux XP2 RVA 0x28c3590
void CityReligion::DoPopulationChange(I32 delta, const GameReligion& game) {
    const auto current = GetMajorityReligion();
    if (delta > 0) {
        const auto pressure = whole(I32(I64{delta} * game.rules.atheism_per_pop));
        AddReligiousPressure(current, pressure, none, game);
    } else if (delta < 0) {
        RecomputeFollowers(current, none, game);
    }
}

// Linux XP2 RVA 0x28c4d70
void CityReligion::OnPlayerGaveInfluenceToken(const GameReligion& game) {
    if (!parent->owner.is_major && parent->owner.adopts_ally_religions) {
        RecomputeFollowers(majority, none, game);
    }
}

// Linux XP2 RVA 0x28c46d0
void CityReligion::AddReligiousPressureToList(Id type, Q8 amount, List& list) {
    for (auto& row : list) {
        if (row.type == type) {
            row.pressure = add(row.pressure, amount);
            return;
        }
    }
    list.push_back({type, 0, amount});
}

// Linux XP2 RVA 0x28c3620
void CityReligion::AddReligiousPressure(Id type, Q8 amount, Id responsible, const GameReligion& game) {
    // Reason 8 also gates a localized floating text report, outside simulation.
    const auto previous = GetMajorityReligion();
    AddReligiousPressureToList(type, amount, entries);
    RecomputeFollowers(previous, responsible, game);
}

// Linux XP2 RVA 0x28c4770
void CityReligion::RemoveOtherReligionsFromList(Id keep, I32 percent, List& list) {
    auto old = list;
    list.clear();
    for (auto& row : old) {
        const auto retained = row.type == keep || row.type == none ? 100 : subtract(100, percent);
        if (retained <= 0) continue;
        row.pressure = divide(multiply(row.pressure, whole(retained)), whole(100));
        list.push_back(row);
    }
}

// Linux XP2 RVA 0x28c38a0
void CityReligion::RemoveOtherReligions(Id keep, I32 percent) {
    RemoveOtherReligionsFromList(keep, percent, entries);
}

// Linux XP2 RVA 0x28c48a0
void CityReligion::RemovePressureOneReligion(Id type, Q8 amount, Id responsible,
                                            const GameReligion& game) {
    const auto previous = GetMajorityReligion();
    for (auto& row : entries) {
        if (row.type == type) row.pressure = subtract(row.pressure, amount);
    }
    std::erase_if(entries, [](const auto& row) { return row.pressure <= 0; });
    RecomputeFollowers(previous, responsible, game);
}

// Linux XP2 RVA 0x28c38d0
Q8 CityReligion::PressureNeededForMajority(Id type) const {
    const auto population = parent->city.population;
    if (population <= 0) return 0;
    Q8 own = 0;
    for (const auto& row : entries) if (row.type == type) own = row.pressure;
    const auto rounded = whole((add(population, 1) / 2) * 2);
    const auto scaled = divide(multiply(total_pressure(entries), rounded), whole(population));
    return subtract(add(scaled, whole(1)), own);
}

// Linux XP2 RVA 0x28c37f0
void CityReligion::DoReligionFounded(Id type, const GameReligion& game) {
    RemoveOtherReligions(type, 100);
    const auto pressure = whole(I32(I64{game.rules.holy_city_per_pop} * parent->city.population));
    AddReligiousPressure(type, std::max(pressure, PressureNeededForMajority(type)), none, game);
}

// Linux XP2 RVA 0x28c43e0
void CityReligion::AddOneFollower(Id type, const GameReligion& game) {
    const auto previous = GetMajorityReligion();
    const auto population = parent->city.population;
    if (population <= 0) return;
    const auto total = total_pressure(entries);
    Q8 others = 0;
    for (const auto& row : entries) if (row.type != type) others = add(others, row.pressure);
    if (others <= 0) return;
    if (!total) {
        AddReligiousPressure(previous, whole(game.rules.atheism_per_pop), none, game);
        return;
    }
    const auto quota = divide(total, whole(population));
    for (auto& row : entries) {
        if (row.type == type) {
            row.pressure = add(row.pressure, quota);
        } else {
            const auto reduction = multiply(divide(row.pressure, quota), divide(total, others));
            row.pressure = subtract(row.pressure, reduction);
        }
    }
    RecomputeFollowers(previous, none, game);
}

// Linux XP2 RVA 0x28c4620
void CityReligion::SetAllCityToReligion(Id type, const GameReligion& game) {
    const auto previous = GetMajorityReligion();
    const auto amount = whole(I32(I64{game.rules.atheism_per_pop} * parent->city.population));
    entries.assign(1, ReligionInCity{type, 0, amount});
    RecomputeFollowers(previous, none, game);
}

// Linux XP2 RVA 0x28c4b20
void CityReligion::RecomputeFollowersForList(List& list) const {
    const auto population = parent->city.population;
    if (population <= 0) return;
    const auto total = total_pressure(list);
    if (total > 0) allocate(list, population, total);
}

// Linux XP2 RVA 0x28c4a20
void CityReligion::SimulateSpreadReligion(Id type, I32 remove_percent, Q8 amount,
                                         Id& projected_majority, I32& followers,
                                         const GameReligion& game) const {
    auto list = entries;
    RemoveOtherReligionsFromList(type, remove_percent, list);
    AddReligiousPressureToList(type, amount, list);
    RecomputeFollowersForList(list);
    projected_majority = ComputeReligiousMajority(game, &list);
    const auto it = std::ranges::find(list, type, &ReligionInCity::type);
    if (it != list.end()) followers = it->followers;
}

// Linux XP2 RVA 0x2428660
void CityReligion::ChangePressureModifier(I32 delta) {
    pressure_modifier = add(pressure_modifier, delta);
}

// Linux XP2 RVA 0x2428640
void CityReligion::SetReligionIgnorePressure(bool value) {
    ignore_pressure = value;
}

// Linux XP2 RVA 0x2b625c0
bool CityReligion::IsReligionIgnorePressure() const {
    return ignore_pressure;
}

// Linux XP2 RVA 0x28c3440
bool CityReligion::HasHolySite() const {
    for (const auto& site : parent->districts) if (site.allows_holy_city && site.present) return true;
    for (const auto& site : parent->buildings) if (site.allows_holy_city && site.present) return true;
    return false;
}

// Linux XP2 RVA 0x2b61690
I32 PlayerReligion::GetSpreadModifier() const {
    return spread_tech != none && has_spread_tech ? add(spread_modifier, tech_modifier) : spread_modifier;
}

// Linux XP2 RVA 0x2be3af0
Q8 Rules::AdjustForGameSpeedInverted(Q8 amount) const {
    const auto divisor = whole(speed_percent);
    if (speed_percent <= 0 || !divisor) return amount;
    const auto scaled = (I64{amount} * whole(100)) / divisor;
    return Q8(std::clamp<I64>(scaled, std::numeric_limits<Q8>::min(), std::numeric_limits<Q8>::max()));
}

// Linux XP2 RVA 0x28c3a40
Q8 CityReligion::GetPressureFromCity(const GameReligion& game) const {
    const auto type = GetMajorityReligion();
    if (type == none) return 0;
    const auto* data = game.GetReligion(type);
    if (!data) return 0;
    const auto& owner = parent->owner;
    const auto& rules = game.rules;
    auto pressure = whole(rules.adjacent_per_turn);
    bool holy = parent->location == data->holy_city;
    if (!holy) {
        if (owner.suzerain != none && owner.ally_capital_as_holy_city) {
            const auto* founded = game.GetReligionCreatedByPlayer(owner.suzerain);
            holy = founded && founded->type == type;
        }
        if (owner.holy_sites_as_holy_cities && HasHolySite()) holy = true;
    }
    if (holy) pressure = multiply(pressure, whole(rules.holy_city_multiplier));
    else if (HasHolySite()) pressure = multiply(pressure, whole(rules.holy_site_multiplier));

    auto modifier = add(owner.GetSpreadModifier(), pressure_modifier);
    modifier = add(modifier, parent->project_modifier);
    pressure = divide(multiply(pressure, whole(add(100, modifier))), whole(100));
    return rules.AdjustForGameSpeedInverted(pressure);
}

// Linux XP2 RVA 0x2b60910
Q8 PlayerReligion::GetAdjacentCityReligiousPressure(Id type, const CityReligion& source,
    const CityReligion& target, const GameReligion& game) const {
    const auto* from = game.GetReligion(source.GetMajorityReligion());
    const auto* to = game.GetReligion(target.GetMajorityReligion());
    if (from && to && from != to && game.effects.ReligiousAlliance(from->founder, to->founder)) {
        return 0;
    }
    if (target.IsReligionIgnorePressure()) {
        const auto* founded = game.GetReligionCreatedByPlayer(target.parent->owner.id);
        if (founded && founded->type != type) return 0;
    }
    const auto distance = game.map.GetPlotDistance(game.map.GetPlotIndex(source.parent->location),
                                                   game.map.GetPlotIndex(target.parent->location));
    if (source.GetMajorityReligion() != type) return 0;
    Q8 pressure = distance <= spread_distance ? source.GetPressureFromCity(game) : 0;
    pressure = add(pressure, game.effects.TradePressure(source, target, type, false));
    return add(pressure, game.effects.TradePressure(source, target, type, true));
}

// Linux XP2 RVA 0x28c3d20
Q8 CityReligion::GetTotalPressureOnCity(Id type, const GameReligion& game) const {
    Q8 total = 0;
    for (const auto* source : game.ever_alive_cities) {
        if (source->parent->location == parent->location) continue;
        const auto pressure = source->parent->owner.GetAdjacentCityReligiousPressure(
            type, *source, *this, game);
        if (pressure > 0) total = add(total, pressure);
    }
    return total;
}

// Linux XP2 RVA 0x28c4e30
void CityReligion::SetNextReligionDirty() {
    next = none;
    turns = -1;
}

// Linux XP2 RVA 0x2a173f0
void GameReligion::MarkNearbyCitiesDirty(PlotCoord location) const {
    const auto distance = add(rules.adjacent_distance, rules.adjacent_distance);
    for (auto* city : alive_cities) {
        if (map.GetPlotDistance(map.GetPlotIndex(location),
                                map.GetPlotIndex(city->parent->location)) < distance) {
            city->SetNextReligionDirty();
        }
    }
}

// Linux XP2 RVA 0x28c4e40
void CityReligion::RecomputeNextReligion(const GameReligion& game) {
    if (next != none || turns != -1) return;
    turns = 0;
    Id strongest = none;
    Q8 best = 0;
    Q8 incoming = 0;
    for (const auto& religion : game.religions) {
        const auto pressure = GetTotalPressureOnCity(religion.type, game);
        if (pressure > best) {
            best = pressure;
            strongest = religion.type;
        }
        incoming = add(incoming, pressure);
    }
    if (strongest == none || strongest == majority) return;
    const auto gain = subtract(best, divide(incoming, whole(2)));
    if (gain <= 0) return;

    // The native temporary array indexes each religion by type + 1.
    // Only the final value for the strongest incoming religion is read.
    Q8 current = 0;
    for (const auto& row : entries) if (row.type == strongest) current = row.pressure;
    const auto deficit = subtract(divide(total_pressure(entries), whole(2)), current);
    next = strongest;
    turns = add(divide(deficit, gain) >> 8, 1);
}

} // namespace c6::religion
