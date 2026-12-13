#include "c6/governors.hpp"

#include "c6/city_yield.hpp"
#include "c6/governor_effects.hpp"

#include <algorithm>
#include <limits>
#include <stdexcept>
#include <type_traits>

namespace c6::governors {
namespace {

Int add(Int a, Int b) { return static_cast<Int>(static_cast<Hash>(a) + b); }
Int negate(Int a) { return static_cast<Int>(0u - a); }
bool valid(CityID id) { return id.owner != -1 && id.id != unassigned.id; }

template<class T>
bool contains(const std::vector<T>& values, T value) {
    return std::ranges::find(values, value) != values.end();
}

void report(const Governors& m, Hash event, Int type, CityID city = unassigned, Int promotion = -1) {
    if (m.events.report) m.events.report(event, m.player.id, type, promotion, city);
}

void notify(const Governors& m, Hash message, CityID city = unassigned) {
    if (m.events.notify) m.events.notify(message, m.player.id, city);
}

void change(Governors& m, const Instance& g, Int& field, Int delta) {
    field = add(field, delta);
    m.sync();
    report(m, 0xcb6c9e05, g.type);
}

void grant_favor(Governors& m, const Instance& g) {
    if (m.target != g.type || !m.favor) return;
    if (!m.events.change_favor) throw std::logic_error("governor needs Congress::ChangeDiplomaticFavor");
    m.events.change_favor(m.favor, true);
}

Int owned_cities(const Governors& m) {
    return static_cast<Int>(std::ranges::count_if(m.cities, [&](const Site& s) {
        return s.identity.owner == m.player.id;
    }));
}

} // namespace

// Linux XP2 RVA 0x242fef0
bool CityOrder::operator()(CityID a, CityID b) const {
    // City component type is constant. ID occupies the high word.
    if (a.id != b.id) return a.id < b.id;
    return static_cast<std::uint16_t>(a.owner) < static_cast<std::uint16_t>(b.owner);
}

Site* Governors::find(CityID key) const {
    for (auto& city : cities)
        if (city.key() == key) return &city;
    return nullptr;
}

// Materialize the views that identity and yields otherwise accept from callers.
// Only the city's own manager supplies its direct pressure and title count.
void Governors::sync() {
    player.governors.clear();
    for (const auto& [slot, g] : instances) {
        const Site* s = g.GetAssignedCity(*this);
        player.governors.push_back({s ? &s->identity : nullptr, g.GetIgnoreIdentityPressure(),
            g.domestic, g.foreign, g.domestic_once, g.foreign_once});
    }
    for (auto& site : cities) {
        if (site.identity.owner != player.id) continue;
        auto* g = GetAssignedGovernor(site);
        site.identity.assigned_governor_pressure = g ? std::optional{g->GetIdentityPressure()} : std::nullopt;
        if (site.yields)
            site.yields->established_governor_titles =
                g && g->established ? std::optional{g->GetNumTitles()} : std::nullopt;
    }
}

// Linux XP2 RVA 0x2b099f0
void Governors::Reset() {
    if (game_effects) game_effects->Clear();
    points = 0;
    instances.clear();
    generation = 0;
    free_slots.clear();
    for (Hash i = 0; i < capacity; ++i) free_slots.push_back(i);
    indefinite = 0;
    considered = false;
    target = -1;
    favor = 0;
    maximum = static_cast<Int>(rules.promotions.size());
    sync();
}

// Linux XP2 RVA 0x2b0e190
void Governors::AddBlock() {
    if (capacity > 0xffffu) return;
    for (Hash i = 0; i < 8; ++i) free_slots.push_back(capacity++);
}

// Linux XP2 RVA 0x2b0d610
Instance* Governors::Add() {
    if (free_slots.empty()) AddBlock();
    if (free_slots.empty()) return nullptr;
    const Hash slot = free_slots.front();
    free_slots.pop_front();
    auto& g = instances.try_emplace(slot).first->second;
    g.promotions.resize(rules.promotions.size());
    generation += 0x10000;
    g.id = generation | slot;
    return &g;
}

// Linux XP2 RVA 0x2b09e20
bool Governors::HasGovernor(Int type) const {
    return GetGovernor(type) != nullptr;
}

// Linux XP2 RVA 0x2b09ec0
const Instance* Governors::GetGovernor(Int type) const {
    for (const auto& [slot, g] : instances)
        if (g.type == type) return &g;
    return nullptr;
}

// Linux XP2 RVA 0x2b0a020
Instance* Governors::EditGovernor(Int type) {
    for (auto& [slot, g] : instances)
        if (g.type == type) return &g;
    return nullptr;
}

// Linux XP2 RVA 0x2b0c360
const Instance* Governors::GetAssignedGovernor(CityID city) const {
    for (const auto& [slot, g] : instances)
        if (g.assigned == city) return &g;
    return nullptr;
}

// Linux XP2 RVA 0x2b0c290
const Instance* Governors::GetAssignedGovernor(const Site& site) const {
    return GetAssignedGovernor(site.key());
}

// Linux XP2 RVA 0x2a36cf0
Site* Instance::GetAssignedCity(const Governors& m) const {
    return assigned.owner == -1 ? nullptr : m.find(assigned);
}

// Linux XP2 RVA 0x2a373d0
bool Instance::HasPromotion(Int promotion) const {
    return promotions.at(promotion) != 0;
}

// Linux XP2 RVA 0x2b0d960
void Instance::SetPromotion(Int promotion) {
    promotions.at(promotion) = true;
}

// Linux XP2 RVA 0x2a36de0
Int Instance::GetNumTitles() const {
    return static_cast<Int>(std::ranges::count(promotions, 1));
}

// Linux XP2 RVA 0x2a36db0
Int Instance::GetIdentityPressure() const {
    return add(pressure, static_cast<Int>(static_cast<Hash>(per_title) * GetNumTitles()));
}

// Linux XP2 RVA 0x2a37470
void Instance::EditIdentityPressure(Governors& m, Int delta) {
    change(m, *this, pressure, delta);
}

// Linux XP2 RVA 0x2a374b0
void Instance::EditIdentityPressureDomestic(Governors& m, Int delta) {
    change(m, *this, domestic, delta);
}

// Linux XP2 RVA 0x2a374f0
void Instance::EditIdentityPressureForeign(Governors& m, Int delta) {
    change(m, *this, foreign, delta);
}

// Linux XP2 RVA 0x2a37530
void Instance::EditIdentityPressureDomesticOncePerCity(Governors& m, Int delta) {
    change(m, *this, domestic_once, delta);
}

// Linux XP2 RVA 0x2a37570
void Instance::EditIdentityPressureForeignOncePerCity(Governors& m, Int delta) {
    change(m, *this, foreign_once, delta);
}

// Linux XP2 RVA 0x2a375b0
void Instance::ChangeIdentityPerTitle(Governors& m, Int delta) {
    change(m, *this, per_title, delta);
}

// Linux XP2 RVA 0x242bf00
void Instance::ChangeIgnoreIdentityPressure(Governors& m, Int delta) {
    ignore_pressure = add(ignore_pressure, delta);
    m.sync();
}

// Linux XP2 RVA 0x2879160
bool Instance::GetIgnoreIdentityPressure() const {
    return ignore_pressure > 0;
}

// Linux XP2 RVA 0x2d2cee0
bool Governors::AppointmentExpired(bool human) const {
    return !human || points <= GetGovernorPointsSpent() || considered;
}

// Linux XP2 RVA 0x2b0a240
Int Governors::GetGovernorPointsSpent() const {
    Int spent = 0;
    for (const auto& [slot, g] : instances) spent = add(spent, g.GetNumTitles());
    return spent;
}

// Linux XP2 RVA 0x2b0c6e0
void Governors::ChangeGovernorPoints(Int delta) {
    if (!player.major) return;
    if (delta > 0) {
        points = std::min(maximum, add(points, delta));
        HandleGovernorTitleMessaging();
    }
    report(*this, 0xda3ef23d, delta);
}

// Linux XP2 RVA 0x2b0af40
void Governors::SetTitleConsidered(bool value) {
    considered = value;
    if (events.update_blocking) events.update_blocking();
}

// Linux XP2 RVA 0x2b0c790
void Governors::HandleGovernorTitleMessaging() {
    SetTitleConsidered(false);
    const bool appoint = CanAppoint();
    const bool promote = CanPromote();
    if (!appoint) {
        if (promote) notify(*this, 0xe713cfb6);
        return;
    }
    if (!promote && static_cast<Int>(instances.size()) >= owned_cities(*this)) return;
    notify(*this, promote ? 0x66b458a0 : 0x77af5297);
    if (events.update_blocking) events.update_blocking();
}

// Linux XP2 RVA 0x2b0a180
bool Governors::CanAppoint() const {
    if (GetGovernorPointsSpent() >= points) return false;
    Int owned = 0;
    for (Int i = 0; i < static_cast<Int>(rules.governors.size()); ++i)
        if (HasGovernor(i)) ++owned;
    return owned < static_cast<Int>(rules.governors.size()) && owned <= rules.max_appointments;
}

// Linux XP2 RVA 0x2b0a300
bool Governors::CanPromote() const {
    if (GetGovernorPointsSpent() >= points || GetGovernorPointsSpent() >= maximum) return false;
    for (const auto& [slot, g] : instances)
        for (Int promotion : rules.governors.at(g.type).promotions)
            if (!g.HasPromotion(promotion)) return true;
    return false;
}

// Linux XP2 RVA 0x2b0a470
bool Governors::CanEverAppointGovernor(Int type) const {
    // The native missing-definition branch returns true. Appoint checks Find separately.
    if (static_cast<Hash>(type) >= rules.governors.size()) return true;
    const auto& def = rules.governors[type];
    for (Int s : def.societies)
        if (!contains(aware, s) || (society != -1 && society != s)) return false;
    Int replacement = -1;
    for (auto [base, row] : rules.replacements)
        if (base == type) replacement = row;
    if (replacement != -1) {
        const auto trait = rules.governors.at(replacement).trait;
        return !trait || !contains(traits, *trait);
    }
    return !def.trait || contains(traits, *def.trait);
}

// Linux XP2 RVA 0x2b0a430
bool Governors::CanAppointGovernor(Int type) const {
    return CanAppoint() && !HasGovernor(type) && CanEverAppointGovernor(type);
}

// Linux XP2 RVA 0x2b0a840
bool Governors::AppointGovernor(Int type) {
    if (!CanAppointGovernor(type) || static_cast<Hash>(type) >= rules.governors.size()) return false;
    const auto& def = rules.governors[type];
    Instance* g = Add();
    if (!g) throw std::overflow_error("governor slots exhausted");
    g->owner = player.id;
    g->type = type;
    g->name = def.name;
    g->EditIdentityPressure(*this, def.pressure);
    g->city_state = def.city_state;
    g->foreign_major = def.foreign_major;
    for (Int promotion : def.promotions)
        if (rules.promotions.at(promotion).base) PromoteGovernor(type, promotion);
    grant_favor(*this, *g);
    report(*this, 0x69356374, type);
    if (events.signal) events.signal(Signal::appointed, *g, nullptr, -1);
    notify(*this, 0x22508f03);
    SetTitleConsidered(false);
    return true;
}

// Linux XP2 RVA 0x2b0af80
bool Governors::CanPromoteGovernor(Int type) const {
    if (!CanPromote() || static_cast<Hash>(type) >= rules.governors.size()) return false;
    for (Int p : rules.governors[type].promotions)
        if (CanEarnPromotion(type, p)) return true;
    return false;
}

// Linux XP2 RVA 0x2b0b020
bool Governors::CanEarnPromotion(Int type, Int promotion) const {
    return type != -1 && promotion != -1 && CanEarnPromotion(GetGovernor(type), promotion);
}

// Linux XP2 RVA 0x2b0b180
bool Governors::CanEarnPromotion(const Instance* g, Int promotion) const {
    if (!g || promotion == -1 || GetGovernorPointsSpent() >= points ||
        static_cast<Hash>(promotion) >= rules.promotions.size() || g->HasPromotion(promotion))
        return false;
    if (!contains(rules.governors.at(g->type).promotions, promotion)) return false;
    const auto& def = rules.promotions[promotion];
    // The accumulator starts false, including for an empty prerequisite list.
    bool allowed = std::ranges::any_of(def.prerequisites, [&](Int p) { return g->HasPromotion(p); });
    for (Int earliest : def.earliest_eras) {
        if (earliest == era) continue;
        const Int later = max_era ? max_era(earliest, era) : std::max(earliest, era);
        if (later == earliest) allowed = false;
    }
    return allowed;
}

// Linux XP2 RVA 0x2b0ac10
bool Governors::PromoteGovernor(Int type, Int promotion) {
    // The caller checks CanEarnPromotion for elective titles. Base abilities bypass it.
    if (type == -1 || promotion == -1) return false;
    for (auto& [slot, g] : instances) {
        if (g.type != type || g.HasPromotion(promotion)) continue;
        g.SetPromotion(promotion);
        sync();
        grant_favor(*this, g);
        if (events.signal) events.signal(Signal::promoted, g, nullptr, promotion);
        OnGovernorPromoted(g, promotion);
        report(*this, 0x8c6b2399, type, unassigned, promotion);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b0b3b0
bool Governors::CanAssignGovernor(Int type, CityID id) const {
    if (type == -1 || !valid(id)) return false;
    const auto* city = find(id);
    return city && CanAssignGovernor(GetGovernor(type), city);
}

// Linux XP2 RVA 0x2b0b4a0
bool Governors::CanAssignGovernor(const Instance* g, const Site* city) const {
    if (!g || !city || static_cast<Hash>(g->type) >= rules.governors.size() ||
        rules.governors[g->type].cannot_assign || g->GetNeutralizedTurns(*this) > 0 ||
        !city->revealed || g->assigned == city->key()) return false;
    const Int owner = city->identity.owner;
    if (g->city_state && city->identity.city_state && contains(player.met, owner) &&
        city->can_give_tokens && !city->at_war) return true;
    if (g->foreign_major && !city->identity.city_state && owner != player.id &&
        owner != -1 && !city->at_war) return true;
    return owner == player.id;
}

// Linux XP2 RVA 0x2b0b810
void Governors::AssignGovernor(Int type, CityID id) {
    if (type == -1 || !valid(id)) return;
    if (auto* site = find(id)) AssignGovernor(EditGovernor(type), site);
}

// Linux XP2 RVA 0x2b0b900
void Governors::AssignGovernor(Instance* g, Site* city) {
    if (!g || !city || !CanAssignGovernor(g, city)) return;
    for (auto& [slot, other] : instances)
        if (other.assigned == city->key()) UnassignGovernor(other, true, false);
    if (valid(g->assigned) && g->assigned != city->key()) {
        if (g->GetAssignedCity(*this)) notify(*this, 0xa29292b2, city->key());
        UnassignGovernor(*g, true, false);
    }
    g->assigned = city->key();
    g->SetEstablished(*this, false);
    sync();
    if (g->GetTurnsOnSite(g->assigned) >= GetTurnsToEstablish(g->type))
        g->SetEstablished(*this, true);
    city->identity.DoGovernorChanged(world);
    if (events.signal) events.signal(Signal::assigned, *g, city, -1);
    report(*this, 0xcf9c73f1, g->type, city->key());
}

// Linux XP2 RVA 0x2b0bdc0
void Governors::UnassignGovernor(Instance& g, bool silent, bool removed) {
    g.SetEstablished(*this, false);
    if (auto* city = g.GetAssignedCity(*this)) {
        if (events.signal) events.signal(Signal::removed, g, city, -1);
        OnGovernorRemovedFromCity(g, *city);
        g.assigned = unassigned;
        sync();
        city->identity.DoGovernorChanged(world);
        if (!silent) {
            if (removed) report(*this, 0xfcfe6900, g.type, city->key());
            notify(*this, removed ? 0x8713648f : 0xef16ea65, city->key());
        }
    }
    notify(*this, 0x22508f03);
    SetTitleConsidered(false);
    report(*this, 0xcb6c9e05, g.type);
}

// Linux XP2 RVA 0x2b0c510
void Governors::RemoveGovernorFromCity(const Site& site) {
    for (auto& [slot, g] : instances)
        if (g.assigned == site.key()) UnassignGovernor(g, false, true);
}

// Linux XP2 RVA 0x2b0c920
bool Governors::HaveIdleGovernors() const {
    Int assigned_here = 0;
    Int envoy = -1;
    bool idle = false;
    for (const auto& [slot, g] : instances) {
        if (const auto* site = g.GetAssignedCity(*this)) {
            if (site->identity.owner == player.id) ++assigned_here;
        } else if (g.GetNeutralizedTurns(*this) <= 0) {
            idle = true;
            if (g.city_state) envoy = g.type;
        }
    }
    if (idle && owned_cities(*this) > assigned_here) return true;
    if (envoy == -1) return false;
    for (const auto& minor : world.alive) {
        if (!minor.minor || !contains(player.met, minor.id)) continue;
        for (const auto& city : cities)
            if (city.identity.owner == minor.id && city.can_receive_influence &&
                CanAssignGovernor(envoy, city.key())) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b0c240
Int Governors::GetTurnsToEstablish(Hash type) const {
    // Assignment passes an ordinal, EditTurnsOnSite the definition hash.
    auto it = type < rules.governors.size() ? rules.governors.begin() + type
        : std::ranges::find(rules.governors, type, &Definition::hash);
    if (it == rules.governors.end()) return -1;
    const Int numerator = static_cast<Int>(100u * rules.base_turns);
    const Int strength = it->transition_strength;
    if (!strength || (numerator == std::numeric_limits<Int>::min() && strength == -1))
        throw std::domain_error("invalid governor transition division");
    return numerator / strength;
}

// Linux XP2 RVA 0x2a370f0
Int Instance::GetTurnsOnSite(CityID city) const {
    if (!valid(city)) return 0;
    const auto it = turns.find(city);
    return it != turns.end() ? it->second : 0;
}

// Linux XP2 RVA 0x2a37160
void Instance::EditTurnsOnSite(Governors& m, CityID city, Int delta) {
    bool matched = false;
    for (auto it = turns.begin(); it != turns.end();) {
        auto& [key, count] = *it;
        if (key == city && valid(city)) {
            matched = true;
            if (!established) {
                count = add(count, delta);
                if (count >= m.GetTurnsToEstablish(m.rules.governors.at(type).hash))
                    SetEstablished(m, true);
            }
        } else if (count > 0) {
            count = add(count, negate(delta));
        } else {
            it = turns.erase(it);
            continue;
        }
        ++it;
    }
    // First insertion and the invalid unassigned key both bypass the threshold.
    if (!matched) turns[city] = add(turns[city], delta);
}

// Linux XP2 RVA 0x2a36e30
void Instance::SetEstablished(Governors& m, bool value) {
    if (established == value) return;
    established = value;
    m.sync();
    if (!value) return;
    auto* city = GetAssignedCity(m);
    if (!city) return;
    if (m.events.signal) m.events.signal(Signal::established, *this, city, -1);
    m.OnGovernorEstablished(*this, *city);
    report(m, 0xdb0807b6, type, city->key());
    notify(m, 0x348a9494, city->key());
}

// Linux XP2 RVA 0x2a37f80
bool Governors::GetNeutralizedIndefinitely() const {
    return indefinite > 0;
}

// Linux XP2 RVA 0x2b0cbe0
void Governors::ChangeNeutralizedIndefinitely(Int delta) {
    indefinite = add(indefinite, delta);
    for (const auto& [slot, g] : instances) report(*this, 0xcb6c9e05, g.type);
}

// Linux XP2 RVA 0x2a37430
Int Instance::GetNeutralizedTurns(const Governors& m) const {
    if (neutralized > 0) return neutralized;
    return m.GetNeutralizedIndefinitely() ? 99 : 0;
}

// Linux XP2 RVA 0x2a373f0
void Instance::ChangeNeutralizedTurns(Governors& m, Int delta) {
    neutralized = add(neutralized, delta);
    report(m, 0xcb6c9e05, type);
}

// Linux XP2 RVA 0x2b0c5e0
void Governors::NeutralizeGovernor(Instance* g, Int delta) {
    if (g) {
        if (!HasGovernor(g->type)) return;
        if (g->GetAssignedCity(*this)) UnassignGovernor(*g, false, true);
        g->ChangeNeutralizedTurns(*this, delta);
    } else if (delta < 0) {
        for (auto& [slot, other] : instances) UnassignGovernor(other, false, true);
    }
}

// Linux XP2 RVA 0x2b09aa0
void Governors::DoTurn() {
    for (auto& [slot, g] : instances) {
        g.EditTurnsOnSite(*this, g.assigned, 1);
        if (g.GetNeutralizedTurns(*this) > 0) {
            g.ChangeNeutralizedTurns(*this, -1);
            if (g.GetNeutralizedTurns(*this) == 0) notify(*this, 0xfd35b59b);
        }
        report(*this, 0xcb6c9e05, g.type);
    }
}

namespace {

void pressure_change(const AdjustGovernorIdentityPressure& effect, Governors& m, Instance& g, Int amount) {
    if (effect.domestic) {
        if (effect.once_per_city) g.EditIdentityPressureDomesticOncePerCity(m, amount);
        else g.EditIdentityPressureDomestic(m, amount);
    } else if (effect.foreign) {
        if (effect.once_per_city) g.EditIdentityPressureForeignOncePerCity(m, amount);
        else g.EditIdentityPressureForeign(m, amount);
    }
}

} // namespace

bool ApplyGovernorRow(Governors& m, Instance& g, Site* city, std::size_t index, bool remove) {
    const auto& effect = m.rules.modifiers.at(index).effect;
    return std::visit([&](const auto& row) {
        using Effect = std::decay_t<decltype(row)>;
        if constexpr (std::is_same_v<Effect, AdjustCityYieldModifier> ||
                      std::is_same_v<Effect, AdjustCityCanPurchaseDistricts>) {
            if (!city) return false;
            return remove ? row.Remove(m, *city) : row.Apply(m, *city);
        } else {
            return remove ? row.Remove(m, g) : row.Apply(m, g);
        }
    }, effect);
}

namespace {
void attach(Governors& m, Instance& g, Site* city, Int promotion) {
    for (std::size_t i = 0; i < m.rules.modifiers.size(); ++i) {
        const Int p = m.rules.modifiers[i].promotion;
        if (p == -1 || (promotion != -1 && p != promotion) || !g.HasPromotion(p)) continue;
        if (m.game_effects) {
            m.game_effects->Attach(g, i);
        } else {
            g.attached.push_back(i);
            ApplyGovernorRow(m, g, city, i, false);
        }
    }
}

} // namespace

// Linux XP2 RVA 0x23a5350
bool AdjustGovernorIdentityPressure::Apply(Governors& m, Instance& g) const {
    pressure_change(*this, m, g, amount);
    return true;
}

// Linux XP2 RVA 0x23a53b0
bool AdjustGovernorIdentityPressure::Remove(Governors& m, Instance& g) const {
    pressure_change(*this, m, g, negate(amount));
    return true;
}

// Linux XP2 RVA 0x23adec0
bool GovernorAdjustIdentityPerTitle::Apply(Governors& m, Instance& g) const {
    g.ChangeIdentityPerTitle(m, amount);
    return true;
}

// Linux XP2 RVA 0x23adee0
bool GovernorAdjustIdentityPerTitle::Remove(Governors& m, Instance& g) const {
    g.ChangeIdentityPerTitle(m, negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d1b70
bool AdjustIgnoreIdentityPressure::Apply(Governors& m, Instance& g) const {
    g.ChangeIgnoreIdentityPressure(m, enabled ? 1 : -1);
    return true;
}

// Linux XP2 RVA 0x23d1ba0
bool AdjustIgnoreIdentityPressure::Remove(Governors& m, Instance& g) const {
    g.ChangeIgnoreIdentityPressure(m, enabled ? -1 : 1);
    return true;
}

// Linux XP2 RVA 0x23a7760
bool AdjustPlayerGovernorPoints::Apply(Governors& m) const {
    m.ChangeGovernorPoints(amount);
    return true;
}

// Linux XP2 RVA 0x23a7780
bool AdjustPlayerGovernorPoints::Remove(Governors& m) const {
    m.ChangeGovernorPoints(negate(amount));
    return true;
}

// Linux XP2 RVA 0x28974c0
void Site::ChangeYieldModifier(Governors& m, Int yield, Int delta) {
    if (!yields) throw std::logic_error("governor yield modifier needs CityYields");
    auto& percent = yields->effects.at(yield).modifier_percent;
    percent = add(percent, delta);
    if (m.events.report) m.events.report(0xef1e2348, identity.owner, yield, -1, key());
}

// Linux XP2 RVA 0x2349350
bool AdjustCityYieldModifier::Apply(Governors& m, Site& city) const {
    for (std::size_t i = 0; i < yields.size() && i < amounts.size(); ++i)
        city.ChangeYieldModifier(m, yields[i], amounts[i]);
    return true;
}

// Linux XP2 RVA 0x23493e0
bool AdjustCityYieldModifier::Remove(Governors& m, Site& city) const {
    for (std::size_t i = 0; i < yields.size() && i < amounts.size(); ++i)
        city.ChangeYieldModifier(m, yields[i], negate(amounts[i]));
    return true;
}

// The caller supplies resolved promotion rows in definition order.
// Linux XP2 RVA 0x23e5ae0
void Governors::OnGovernorEstablished(Instance& g, Site& city) {
    if (static_cast<Hash>(g.type) < rules.governors.size()) attach(*this, g, &city, -1);
}

// Linux XP2 RVA 0x23e60e0
void Governors::OnGovernorPromoted(Instance& g, Int promotion) {
    if (promotion == -1 || static_cast<Hash>(g.type) >= rules.governors.size()) return;
    if (g.established || rules.governors[g.type].cannot_assign)
        attach(*this, g, g.GetAssignedCity(*this), promotion);
}

// Linux XP2 RVA 0x23e5ee0
void Governors::OnGovernorRemovedFromCity(Instance& g, Site& city) {
    if (game_effects) game_effects->Detach(g);
    for (auto index : g.attached) ApplyGovernorRow(*this, g, &city, index, true);
    g.attached.clear();
}

} // namespace c6::governors
