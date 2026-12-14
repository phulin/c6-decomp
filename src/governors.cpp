#include "c6/governors.hpp"

#include "c6/city_yield.hpp"
#include "c6/governor_effects.hpp"
#include "c6/secret_societies.hpp"
#include "c6/player_events.hpp"
#include "c6/envoy_orders.hpp"
#include "c6/relations.hpp"
#include "c6/visibility.hpp"

#include <algorithm>
#include <limits>
#include <stdexcept>
#include <type_traits>

namespace c6::governors {

initialization::Initializer* Governors::game() const {
    if (societies && societies->EditParent()) return societies->EditParent();
    if (game_eras) return &game_eras->game;
    return player.parent ? player.parent->game : nullptr;
}

// Linux XP2 RVA 0x2b094f0
void Governors::Register(components::PlayerManager& manager, const char* name, components::Factory create) {
    manager.governors_index = manager.RegisterComponent(name, std::move(create));
}

// Linux XP2 RVA 0x2b09410
const Governors* Governors::Get(const components::PlayerManager& manager, Int id) {
    return Get(manager, manager.roster.at(id));
}

// Linux XP2 RVA 0x2b09440
const Governors* Governors::Get(const components::PlayerManager& manager, const components::PlayerComponents* owner) {
    return Get(manager, *owner);
}

// Linux XP2 RVA 0x2b09460
const Governors* Governors::Get(const components::PlayerManager& manager, const components::PlayerComponents& owner) {
    const auto* slot = dynamic_cast<const GovernorComponent*>(owner.GetComponentByIndex(manager.governors_index));
    return slot ? &slot->state : nullptr;
}

// Linux XP2 RVA 0x2b09480
Governors* Governors::Edit(components::PlayerManager& manager, Int id) {
    return Edit(manager, manager.roster.at(id));
}

// Linux XP2 RVA 0x2b094b0
Governors* Governors::Edit(components::PlayerManager& manager, components::PlayerComponents* owner) {
    return Edit(manager, *owner);
}

// Linux XP2 RVA 0x2b094d0
Governors* Governors::Edit(components::PlayerManager& manager, components::PlayerComponents& owner) {
    auto* slot = dynamic_cast<GovernorComponent*>(owner.EditComponentByIndex(manager.governors_index));
    return slot ? &slot->state : nullptr;
}

namespace {

Int add(Int a, Int b) { return static_cast<Int>(static_cast<Hash>(a) + b); }
Int negate(Int a) { return static_cast<Int>(0u - a); }
bool valid(CityID id) { return id.owner != -1 && id.id != unassigned.id; }

template<class T>
bool contains(const std::vector<T>& values, T value) {
    return std::ranges::find(values, value) != values.end();
}

initialization::GameSignals* game_signals(const Governors& roster) {
    auto* game = roster.game();
    return game ? &game->GetSignals() : nullptr;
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
    if (m.GetTargetGovernor() != g.type || !m.GetDiplomaticFavor()) return;
    if (!m.events.change_favor) throw std::logic_error("governor needs Congress::ChangeDiplomaticFavor");
    m.events.change_favor(m.GetDiplomaticFavor(), true);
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
            g.GetIdentityPressureDomestic(), g.GetIdentityPressureForeign(),
            g.GetIdentityPressureDomesticOncePerCity(), g.GetIdentityPressureForeignOncePerCity()});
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

// Linux XP2 RVA 0x2b09920
void Governors::Initialize() {
    // The player is bound by reference when the manager is constructed.
    Reset();
}

// Linux XP2 RVA 0x2b099e0
void Governors::Uninitialize() {}

// Linux XP2 RVA 0x2428070
const std::map<Hash, Instance>& Governors::GetGovernors() const { return instances; }

// Linux XP2 RVA 0x211e090
std::map<Hash, Instance>::const_iterator Governors::begin() const { return instances.begin(); }

// Linux XP2 RVA 0x211e0a0
std::map<Hash, Instance>::const_iterator Governors::end() const { return instances.end(); }

// Linux XP2 RVA 0x29077a0
Int Governors::GetNumGovernors() const { return static_cast<Int>(instances.size()); }

// Linux XP2 RVA 0x27d80d0
Int Governors::GetGovernorPoints() const { return points; }

// Linux XP2 RVA 0x27d8170
bool Governors::HasTitleBeenConsidered() const { return considered; }

// Linux XP2 RVA 0x2b0d860
Int Governors::GetTargetGovernor() const { return target; }

// Linux XP2 RVA 0x2b0d870
Int Governors::GetDiplomaticFavor() const { return favor; }

// Linux XP2 RVA 0x2b0a7c0
bool Governors::IsAwareOfSecretSociety(Int type) const {
    return societies ? societies->IsAware(player.id, type) : contains(aware, type);
}

// Linux XP2 RVA 0x2b0a800
Int Governors::GetSecretSociety() const {
    return societies ? societies->GetSocietyMembership(player.id) : society;
}

// Linux XP2 RVA 0x2b099f0
void Governors::Reset() {
    if (game_effects) game_effects->Clear();
    points = 0;
    ClearInstances();
    indefinite = 0;
    considered = false;
    target = -1;
    favor = 0;
    maximum = static_cast<Int>(rules.promotions.size());
    sync();
}

// Linux XP2 RVA 0x2b0d3b0
void Governors::ClearInstances() {
    instances.clear();
    free_slots.clear();
    for (Hash i = 0; i < capacity; ++i) free_slots.push_back(i);
    generation = 0;
}

// Linux XP2 RVA 0x2b0de20
void Governors::DestroyInstances() {
    ClearInstances();
    free_slots.clear();
    capacity = 0;
}

// Linux XP2 RVA 0x2b0de80
void Governors::Reserve(Hash count) {
    if (count > 0x10000u) throw std::length_error("governor capacity exceeds 16 bits");
    while (capacity < count) AddBlock();
}

// Linux XP2 RVA 0x2b0dee0
Instance* Governors::AddAt(Hash id) {
    const Hash slot = id & 0xffffu;
    Reserve(slot + 1);
    if (auto it = instances.find(slot); it != instances.end()) return &it->second;
    const auto vacant = std::ranges::find(free_slots, slot);
    if (vacant == free_slots.end()) throw std::logic_error("missing free governor slot");
    free_slots.erase(vacant);
    return &instances.try_emplace(slot, rules).first->second;
}

// Linux XP2 RVA 0x2b0e190
void Governors::AddBlock() {
    if (capacity > 0xffffu) return;
    for (Hash i = 0; i < 8; ++i) free_slots.push_back(capacity++);
}

// Linux XP2 RVA 0x2a36c30
void Instance::Initialize(const Rules& rules) {
    promotions.assign(rules.promotions.size(), false);
    promotion_count = static_cast<Hash>(promotions.size());
    grievances.clear();
}

// Linux XP2 RVA 0x2a36cc0
void Instance::Uninitialize() {
    turns.clear();
    promotions.clear();
    grievances.clear();
}

// Linux XP2 RVA 0x2a36b30
Instance::Instance(const Rules& rules) {
    Initialize(rules);
}

// Linux XP2 RVA 0x2b0d610
Instance* Governors::Add() {
    if (free_slots.empty()) AddBlock();
    if (free_slots.empty()) return nullptr;
    const Hash slot = free_slots.front();
    free_slots.pop_front();
    auto& g = instances.try_emplace(slot, rules).first->second;
    generation += 0x10000;
    // Fold the caller's SetID into the pointer-returning allocation helper.
    g.SetID(generation | slot);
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

// Linux XP2 RVA 0x2b0c430
Instance* Governors::EditAssignedGovernor(const Site& site) {
    for (auto& [slot, g] : instances)
        if (g.GetAssignedCityID() == site.key()) return &g;
    return nullptr;
}

// Linux XP2 RVA 0x20e9f30
std::uint32_t Definition::GetCollectionIndex() const { return collection_index; }

// Linux XP2 RVA 0x20e9870
Hash Definition::GetTypeHash() const { return hash; }

// Linux XP2 RVA 0x2118f20
bool Definition::IsAssignCityState() const { return city_state; }

// Linux XP2 RVA 0x21d5ca0
Int Definition::GetIdentityPressure() const { return pressure; }

// Linux XP2 RVA 0x29e1300
const char* Definition::GetShortTitle() const { return short_title.c_str(); }

// Linux XP2 RVA 0x2b0d540
const char* Definition::GetTitle() const { return title.c_str(); }

// Linux XP2 RVA 0x2b0d5d0
const char* Definition::GetTraitType() const {
    return trait_type ? trait_type->c_str() : nullptr;
}

// Linux XP2 RVA 0x2b0d600
Hash Definition::GetTraitTypeHash() const { return trait.value_or(0); }

// Linux XP2 RVA 0x27d8130
Int Definition::GetTransitionStrength() const { return transition_strength; }

// Linux XP2 RVA 0x21192f0
const std::vector<Int>& Definition::GetPromotionCollection() const { return promotions; }

// Linux XP2 RVA 0x2104340
const char* Definition::GetGovernorType() const { return governor_type.c_str(); }

// Linux XP2 RVA 0x20e98f0
std::uint32_t Rules::size() const { return static_cast<std::uint32_t>(governors.size()); }

// Linux XP2 RVA 0x20e9840
std::uint32_t Rules::GetCount() const { return size(); }

// Linux XP2 RVA 0x20e9850
const Definition* Rules::At(std::uint32_t index) const {
    return index < size() ? &governors[index] : nullptr;
}

// Linux XP2 RVA 0x20e9880
const Definition* Rules::FindGovernor(Hash type) const {
    if (type < size()) return &governors[type];
    const auto it = std::ranges::find(governors, type, &Definition::GetTypeHash);
    return it == governors.end() ? nullptr : &*it;
}

// Linux XP2 RVA 0x21d5c80
Hash Definition::GetGovernorTypeHash() const { return hash; }

// Linux XP2 RVA 0x242fac0
Hash GovernorCannotAssign::GetGovernorTypeHash() const { return hash; }

// Linux XP2 RVA 0x21d5c90
bool GovernorCannotAssign::IsCannotAssign() const { return disabled; }

// Linux XP2 RVA 0x2b0d770
void Instance::SetID(Hash value) { id = value; }

// Linux XP2 RVA 0x2b0d780
void Instance::SetOwner(Int value) { owner = value; }

// Linux XP2 RVA 0x2b0d790
void Instance::SetType(Int value) { type = value; }

// Linux XP2 RVA 0x2b0d7a0
void Instance::SetName(std::string value) { name = std::move(value); }

// Linux XP2 RVA 0x242fdd0
std::string Instance::GetName() const { return name; }

// Linux XP2 RVA 0x2b0d7b0
void Instance::SetGovernCityState(bool value) { city_state = value; }

// Linux XP2 RVA 0x2b0d830
void Instance::SetAssignToMajorCiv(bool value) { foreign_major = value; }

// Linux XP2 RVA 0x24294d0
Int Instance::GetOwner() const { return owner; }

// Linux XP2 RVA 0x2a37320
const Definition* Instance::GetDefinition(const Rules& rules) const {
    return rules.At(static_cast<std::uint32_t>(GetType()));
}

// Linux XP2 RVA 0x276d080
bool Instance::IsGovernCityState() const { return city_state; }

// Linux XP2 RVA 0x276d090
bool Instance::CanAssignToMajorCiv() const { return foreign_major; }

// Linux XP2 RVA 0x21d71f0
CityID Instance::GetAssignedCityID() const { return assigned; }

// Linux XP2 RVA 0x2b0da10
void Instance::SetAssignedCityID(CityID city) { assigned = city; }

// Linux XP2 RVA 0x2b0da20
void Instance::ClearAssignedCityID() { assigned = unassigned; }

// Linux XP2 RVA 0x2a36d50
Site* Instance::EditAssignedCity(Governors& m) {
    return assigned.owner == -1 ? nullptr : m.find(assigned);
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

// Linux XP2 RVA 0x2879470
Int Instance::GetIdentityPressureDomesticOncePerCity() const { return domestic_once; }

// Linux XP2 RVA 0x2879480
Int Instance::GetIdentityPressureForeignOncePerCity() const { return foreign_once; }

// Linux XP2 RVA 0x2879490
Int Instance::GetIdentityPressureDomestic() const { return domestic; }

// Linux XP2 RVA 0x28794a0
Int Instance::GetIdentityPressureForeign() const { return foreign; }

// Linux XP2 RVA 0x2a37ca0
Int Instance::GetIdentityPerTitle() const { return per_title; }

// Linux XP2 RVA 0x2a36db0
Int Instance::GetIdentityPressure() const {
    return add(pressure, static_cast<Int>(static_cast<Hash>(GetIdentityPerTitle()) * GetNumTitles()));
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

// Linux XP2 RVA 0x242bbe0
void Instance::ChangeAlliancePoints(Int delta) {
    alliance_points = add(alliance_points, delta);
}

// Linux XP2 RVA 0x29887d0
Int Instance::GetAlliancePoints() const { return alliance_points; }

// Linux XP2 RVA 0x242cb10
void Instance::ChangePreventStructuralDamage(Int delta) {
    prevent_structural_damage = add(prevent_structural_damage, delta);
}

// Linux XP2 RVA 0x2a137d0
bool Instance::GetPreventStructuralDamage() const { return prevent_structural_damage > 0; }

// Linux XP2 RVA 0x2a375f0
void Instance::AddModifiedGrievancePoints(Int score, Int turns) {
    grievances.emplace_back(score, turns);
}

// Linux XP2 RVA 0x2a37610
void Instance::RemoveModifiedGrievancePoints(Int score, Int turns) {
    // XP2 rebuilds the sequence, dropping every exact match.
    std::erase(grievances, std::pair{score, turns});
}

// Linux XP2 RVA 0x2a376b0
Int Instance::GetModifiedGrievancePointsCalculated(Int turn) const {
    Int total = 0;
    for (const auto& [score, turns] : grievances) {
        if (turns == 0) throw std::invalid_argument("zero governor grievance interval");
        if (turns == -1 && turn == std::numeric_limits<Int>::min())
            throw std::overflow_error("governor grievance division overflow");
        if (turn % turns == 0) total = add(total, score);
    }
    return total;
}

// Linux XP2 RVA 0x2d2cee0
bool Governors::AppointmentExpired(bool human) const {
    return !human || GetGovernorPoints() <= GetGovernorPointsSpent() || HasTitleBeenConsidered();
}

// Linux XP2 RVA 0x2b0a240
Int Governors::GetGovernorPointsSpent() const {
    Int spent = 0;
    for (const auto& [slot, g] : GetGovernors()) spent = add(spent, g.GetNumTitles());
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
    if (!promote && GetNumGovernors() >= owned_cities(*this)) return;
    notify(*this, promote ? 0x66b458a0 : 0x77af5297);
    if (events.update_blocking) events.update_blocking();
}

// Linux XP2 RVA 0x2b0a180
bool Governors::CanAppoint() const {
    if (GetGovernorPointsSpent() >= GetGovernorPoints()) return false;
    Int owned = 0;
    for (Int i = 0; i < static_cast<Int>(rules.GetCount()); ++i)
        if (HasGovernor(i)) ++owned;
    return owned < static_cast<Int>(rules.GetCount()) && owned <= rules.max_appointments;
}

// Linux XP2 RVA 0x2b0a300
bool Governors::CanPromote() const {
    if (GetGovernorPointsSpent() >= GetGovernorPoints() || GetGovernorPointsSpent() >= maximum) return false;
    for (const auto& [slot, g] : instances)
        for (Int promotion : rules.governors.at(g.type).GetPromotionCollection())
            if (!g.HasPromotion(promotion)) return true;
    return false;
}

// Linux XP2 RVA 0x2b0a470
bool Governors::CanEverAppointGovernor(Int type) const {
    // The native missing-definition branch returns true. Appoint checks Find separately.
    if (static_cast<Hash>(type) >= rules.GetCount()) return true;
    const auto& def = rules.governors[type];
    for (Int s : def.societies)
        if (!IsAwareOfSecretSociety(s) || (GetSecretSociety() != -1 && GetSecretSociety() != s)) return false;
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
    if (!CanAppointGovernor(type) || static_cast<Hash>(type) >= rules.GetCount()) return false;
    const auto& def = rules.governors[type];
    Instance* g = Add();
    if (!g) throw std::overflow_error("governor slots exhausted");
    g->SetOwner(player.id);
    g->SetType(type);
    g->SetName(def.name);
    g->EditIdentityPressure(*this, def.GetIdentityPressure());
    g->SetGovernCityState(def.IsAssignCityState());
    g->SetAssignToMajorCiv(def.foreign_major);
    for (Int promotion : def.GetPromotionCollection())
        if (rules.promotions.at(promotion).base) PromoteGovernor(type, promotion);
    grant_favor(*this, *g);
    report(*this, 0x69356374, type);
    if (auto* signals = game_signals(*this)) signals->governor_appointed.Emit(g);
    if (events.signal) events.signal(Signal::appointed, *g, nullptr, -1);
    notify(*this, 0x22508f03);
    SetTitleConsidered(false);
    return true;
}

// Linux XP2 RVA 0x2b0af80
bool Governors::CanPromoteGovernor(Int type) const {
    if (!CanPromote() || static_cast<Hash>(type) >= rules.GetCount()) return false;
    for (Int p : rules.governors[type].GetPromotionCollection())
        if (CanEarnPromotion(type, p)) return true;
    return false;
}

// Linux XP2 RVA 0x2b0b020
bool Governors::CanEarnPromotion(Int type, Int promotion) const {
    return type != -1 && promotion != -1 && CanEarnPromotion(GetGovernor(type), promotion);
}

// Linux XP2 RVA 0x2b0b180
bool Governors::CanEarnPromotion(const Instance* g, Int promotion) const {
    if (!g || promotion == -1 || GetGovernorPointsSpent() >= GetGovernorPoints() ||
        static_cast<Hash>(promotion) >= rules.promotions.size() || g->HasPromotion(promotion))
        return false;
    if (!contains(rules.governors.at(g->type).GetPromotionCollection(), promotion)) return false;
    const auto& def = rules.promotions[promotion];
    // The accumulator starts false, including for an empty prerequisite list.
    bool allowed = std::ranges::any_of(def.prerequisites, [&](Int p) { return g->HasPromotion(p); });
    for (Int earliest : def.earliest_eras) {
        const Int current = game_eras ? game_eras->GetCurrentEra() : era;
        if (earliest == current) continue;
        const Int later = max_era ? max_era(earliest, current) : std::max(earliest, current);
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
        if (auto* signals = game_signals(*this)) signals->governor_promoted.Emit(&g, promotion);
        if (events.signal) events.signal(Signal::promoted, g, nullptr, promotion);
        if (auto* signals = game_signals(*this); signals && !signals->governor_promoted_effect.Empty())
            signals->governor_promoted_effect.Emit(*this, &g, promotion);
        else OnGovernorPromoted(g, promotion);
        report(*this, 0x8c6b2399, type, unassigned, promotion);
        return true;
    }
    return false;
}

namespace {

bool prevents_assignment(const GovernorCannotAssign& rule, const Definition& def) {
    return def.GetGovernorTypeHash() == rule.GetGovernorTypeHash() && rule.IsCannotAssign();
}

bool met(const Governors& m, Int other) {
    if (!m.envoys) return contains(m.player.met, other);
    const auto& relations = m.envoys->relations;
    return relations.player(m.player.id).HasMet(other, relations);
}

bool can_give_tokens(const Governors& m, const Site& city) {
    if (!m.envoys) return city.can_give_tokens;
    const auto owner = city.identity.owner;
    const auto from = m.player.id;
    return influence::CanGiveTokensToPlayer(m.envoys->Target(from, owner).player,
                                            m.envoys->Target(owner, from));
}

} // namespace

// Linux XP2 RVA 0x2b0b3b0
bool Governors::CanAssignGovernor(Int type, CityID id, AssignmentReasons* reasons) const {
    if (type == -1 || !valid(id)) return false;
    const auto* city = find(id);
    if (!city) return false;
    const auto* governor = GetGovernor(type);
    return governor && CanAssignGovernor(governor, city, reasons);
}

// Linux XP2 RVA 0x2b0b4a0
bool Governors::CanAssignGovernor(const Instance* g, const Site* city, AssignmentReasons* reasons) const {
    if (!g || !city) return false;
    const auto* def = rules.FindGovernor(static_cast<Hash>(g->GetType()));
    if (!def) return false;
    bool allowed = !def->cannot_assign;
    for (const auto& row : rules.assignment_rules)
        if (row && prevents_assignment(*row, *def)) allowed = false;
    if (!allowed || g->GetNeutralizedTurns(*this) > 0) return false;
    if (!(visibility ? visibility->IsRevealed(city->identity.location) : city->revealed)) {
        if (reasons) (*reasons)[0x87150719] = "LOC_GOVERNOR_CANNOT_ASSIGN_TO_UNREVEALED_CITY";
        return false;
    }
    if (g->GetAssignedCityID() == city->key()) return false;
    const Int owner = city->identity.owner;
    auto at_war = [&] {
        return envoys ? envoys->relations.IsAtWar(player.id, owner) : city->at_war;
    };
    if (g->IsGovernCityState() && city->identity.city_state && met(*this, owner) &&
        can_give_tokens(*this, *city)) {
        if (!at_war()) return true;
        if (reasons) (*reasons)[0x87150719] = "LOC_DIPLOMACY_AT_WAR_WITH_CS";
    }
    if (g->CanAssignToMajorCiv() && !city->identity.city_state && owner != player.id && owner != -1) {
        if (!at_war()) return true;
        if (reasons) (*reasons)[0x87150719] = "LOC_DIPLOMACY_AT_WAR_WITH_CIVILIZATION";
    }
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
    g->SetAssignedCityID(city->key());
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
        if (auto* signals = game_signals(*this); signals && !signals->governor_removed_effect.Empty())
            signals->governor_removed_effect.Emit(*this, &g, city);
        else OnGovernorRemovedFromCity(g, *city);
        g.ClearAssignedCityID();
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
        if (!minor.minor || !met(*this, minor.id)) continue;
        for (const auto& city : cities) {
            if (city.identity.owner != minor.id) continue;
            const bool receives = envoys
                ? influence::CanReceiveInfluence(envoys->Target(minor.id, player.id).player)
                : city.can_receive_influence;
            if (receives && CanAssignGovernor(envoy, city.key())) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2b0cbd0
Int Governors::GetBaseTurnsUntilEstablished() const { return rules.base_turns; }

// Linux XP2 RVA 0x2b0c240
Int Governors::GetTurnsToEstablish(Hash type) const {
    // Assignment passes an ordinal, EditTurnsOnSite the definition hash.
    const auto* def = rules.FindGovernor(type);
    if (!def) return -1;
    const Int numerator = static_cast<Int>(100u * GetBaseTurnsUntilEstablished());
    const Int strength = def->GetTransitionStrength();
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

// Linux XP2 RVA 0x2a37340
void Instance::ResetTurnsOnSite(CityID city) {
    if (valid(city)) turns[city] = 0;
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
                if (count >= m.GetTurnsToEstablish(m.rules.governors.at(type).GetTypeHash()))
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
    if (auto* signals = game_signals(m); signals && !signals->governor_established_effect.Empty())
        signals->governor_established_effect.Emit(m, this, city);
    else m.OnGovernorEstablished(*this, *city);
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
                      std::is_same_v<Effect, AdjustCityYieldModifierPerGovernorTitle> ||
                      std::is_same_v<Effect, AdjustCityAmenitiesFromGovernors> ||
                      std::is_same_v<Effect, AdjustCityCanPurchaseDistricts>) {
            if (!city) return false;
            return remove ? row.Remove(m, *city) : row.Apply(m, *city);
        } else {
            return remove ? row.Remove(m, g) : row.Apply(m, g);
        }
    }, effect);
}

namespace {
void attach(Governors& m, Instance& g, Int promotion) {
    // Freeze the selection before any activation can change promotion or library state.
    std::vector<std::size_t> rows;
    rows.reserve(m.rules.modifiers.size());
    for (std::size_t i = 0; i < m.rules.modifiers.size(); ++i) {
        const Int p = m.rules.modifiers[i].promotion;
        if (static_cast<Hash>(p) >= g.promotions.size() || !g.HasPromotion(p)) continue;
        if (promotion == -1 || promotion == p) rows.push_back(i);
    }
    if (m.game_effects) return m.game_effects->Attach(g, rows);
    for (auto row : rows) {
        g.attached.push_back(row);
        ApplyGovernorRow(m, g, g.EditAssignedCity(m), row, false);
    }
}

} // namespace

// Linux XP2 RVA 0x23a5250
bool AdjustGovernorIdentityPressure::Initialize(std::optional<Int> amount_q8,
        std::optional<bool> domestic_cities, std::optional<bool> foreign_cities, std::optional<bool> once) {
    amount = amount_q8.value_or(0) >> 8;
    domestic = domestic_cities.value_or(false);
    foreign = foreign_cities.value_or(false);
    once_per_city = once.value_or(false);
    return true;
}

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

// Linux XP2 RVA 0x23ade40
bool GovernorAdjustIdentityPerTitle::Initialize(std::optional<Int> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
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

// Linux XP2 RVA 0x23d1b10
bool AdjustIgnoreIdentityPressure::Initialize(std::optional<bool> ignore) {
    enabled = ignore.value_or(false);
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

// Linux XP2 RVA 0x23d0d90
bool AdjustGovernorAlliancePoints::Initialize(std::optional<Int> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23d0e10
bool AdjustGovernorAlliancePoints::Apply(Governors&, Instance& g) const {
    g.ChangeAlliancePoints(amount);
    return true;
}

// Linux XP2 RVA 0x23d0e30
bool AdjustGovernorAlliancePoints::Remove(Governors&, Instance& g) const {
    g.ChangeAlliancePoints(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d0e70
bool AdjustGovernorGrievenceScore::Initialize(std::optional<Int> score_q8, std::optional<Int> turns_q8) {
    score = score_q8.value_or(0) >> 8;
    turns = turns_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23d0f40
bool AdjustGovernorGrievenceScore::Apply(Governors&, Instance& g) const {
    g.AddModifiedGrievancePoints(score, turns);
    return true;
}

// Linux XP2 RVA 0x23d0f60
bool AdjustGovernorGrievenceScore::Remove(Governors&, Instance& g) const {
    g.RemoveModifiedGrievancePoints(score, turns);
    return true;
}

// Linux XP2 RVA 0x23d61f0
bool AdjustPreventStructuralDamage::Initialize(std::optional<bool> value) {
    prevent = value.value_or(false);
    return true;
}

// Linux XP2 RVA 0x23d6250
bool AdjustPreventStructuralDamage::Apply(Governors&, Instance& g) const {
    g.ChangePreventStructuralDamage(prevent ? 1 : -1);
    return true;
}

// Linux XP2 RVA 0x23d6280
bool AdjustPreventStructuralDamage::Remove(Governors&, Instance& g) const {
    g.ChangePreventStructuralDamage(prevent ? -1 : 1);
    return true;
}

// Linux XP2 RVA 0x23a76e0
bool AdjustPlayerGovernorPoints::Initialize(std::optional<Int> delta_q8) {
    amount = delta_q8.value_or(0) >> 8;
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

// Linux XP2 RVA 0x23491f0
bool AdjustCityYieldModifier::Initialize(std::span<const Int> yield_types, std::span<const Int> amounts_q8) {
    yields.clear();
    amounts.clear();
    yields.reserve(32);
    amounts.reserve(32);
    for (Int yield : yield_types.first(std::min<std::size_t>(32, yield_types.size())))
        yields.push_back(yield);
    for (Int value : amounts_q8.first(std::min<std::size_t>(32, amounts_q8.size())))
        amounts.push_back(value >> 8);
    return true;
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

// Linux XP2 RVA 0x2897650
void Site::ChangeYieldModifierPerGovernorTitle(Governors& m, Int yield, Int delta_q8) {
    if (!yields) throw std::logic_error("governor title modifier needs CityYields");
    auto& percent = yields->effects.at(yield).per_title_percent_q8;
    percent = add(percent, delta_q8);
    if (m.events.report) m.events.report(0xef1e2348, identity.owner, yield, -1, key());
}

// Linux XP2 RVA 0x289c200
Int Site::GetYieldModifierPerGovernorTitle(Int yield) const {
    if (!yields) throw std::logic_error("governor title modifier needs CityYields");
    return yields->effects.at(yield).per_title_percent_q8;
}

// Linux XP2 RVA 0x23a3ee0
bool AdjustCityYieldModifierPerGovernorTitle::Initialize(std::optional<Int> yield_type,
                                                         std::optional<Int> amount) {
    yield = yield_type.value_or(-1);
    amount_q8 = static_cast<Int>(static_cast<Hash>(amount.value_or(0) >> 8) << 8);
    return true;
}

// Linux XP2 RVA 0x23a3fb0
bool AdjustCityYieldModifierPerGovernorTitle::Apply(Governors& m, Site& site) const {
    site.ChangeYieldModifierPerGovernorTitle(m, yield, amount_q8);
    return true;
}

// Linux XP2 RVA 0x23a3ff0
bool AdjustCityYieldModifierPerGovernorTitle::Remove(Governors& m, Site& site) const {
    site.ChangeYieldModifierPerGovernorTitle(m, yield, negate(amount_q8));
    return true;
}

// Linux XP2 RVA 0x23a29c0
bool AdjustCityAmenitiesFromGovernors::Initialize(std::optional<Int> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23a2a40
bool AdjustCityAmenitiesFromGovernors::Apply(Governors&, Site& site) const {
    if (!site.amenities) throw std::logic_error("governor amenities need AmenitySources");
    site.amenities->ChangeAmenitiesFromGovernors(amount);
    return true;
}

// Linux XP2 RVA 0x23a2a60
bool AdjustCityAmenitiesFromGovernors::Remove(Governors&, Site& site) const {
    if (!site.amenities) throw std::logic_error("governor amenities need AmenitySources");
    site.amenities->ChangeAmenitiesFromGovernors(negate(amount));
    return true;
}

namespace {

std::optional<Int> recipient(Governors& m, Instance& g) {
    const auto* city = g.EditAssignedCity(m);
    if (!city) return {};
    if (!m.envoys) throw std::logic_error("governor influence effect needs EnvoyOrders");
    const auto owner = city->identity.owner;
    if (!influence::CanReceiveInfluenceFrom(m.envoys->Target(owner, g.GetOwner()), g.GetOwner()))
        return {};
    return owner;
}

} // namespace

// Linux XP2 RVA 0x23adb00
bool GovernorAdjustCityTokensGranted::Initialize(std::optional<Int> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23adb80
bool GovernorAdjustCityTokensGranted::Apply(Governors& m, Instance& g) const {
    if (auto city = recipient(m, g))
        m.envoys->ChangeVirtualTokensReceived(*city, g.GetOwner(), amount);
    return true;
}

// Linux XP2 RVA 0x23adc00
bool GovernorAdjustCityTokensGranted::Remove(Governors& m, Instance& g) const {
    if (auto city = recipient(m, g))
        m.envoys->ChangeVirtualTokensReceived(*city, g.GetOwner(), negate(amount));
    return true;
}

// Linux XP2 RVA 0x23adca0
bool GovernorAdjustCityTokensGrantedModifier::Initialize(std::optional<Int> percent_q8) {
    percent = percent_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23add20
bool GovernorAdjustCityTokensGrantedModifier::Apply(Governors& m, Instance& g) const {
    if (auto city = recipient(m, g))
        m.envoys->ChangeTokensReceivedModifier(*city, g.GetOwner(), percent);
    return true;
}

// Linux XP2 RVA 0x23adda0
bool GovernorAdjustCityTokensGrantedModifier::Remove(Governors& m, Instance& g) const {
    if (auto city = recipient(m, g))
        m.envoys->ChangeTokensReceivedModifier(*city, g.GetOwner(), negate(percent));
    return true;
}

// Linux XP2 RVA 0x23ad9f0
bool GovernorAdjustCityCopyLuxuriesForImport::Initialize() { return true; }

// Linux XP2 RVA 0x23ada00
bool GovernorAdjustCityCopyLuxuriesForImport::Apply(Governors& m, Instance& g) const {
    if (auto city = recipient(m, g))
        m.envoys->IncrementCopyLuxuriesCount(*city, g.GetOwner());
    return true;
}

// Linux XP2 RVA 0x23ada70
bool GovernorAdjustCityCopyLuxuriesForImport::Remove(Governors& m, Instance& g) const {
    if (auto city = recipient(m, g))
        m.envoys->DecrementCopyLuxuriesCount(*city, g.GetOwner());
    return true;
}

// Linux XP2 RVA 0x23dca60
bool GovernorAdjustCityCopyStrategicsForImport::Initialize() { return true; }

// Linux XP2 RVA 0x23dca70
bool GovernorAdjustCityCopyStrategicsForImport::Apply(Governors& m, Instance& g) const {
    if (auto city = recipient(m, g))
        m.envoys->IncrementCopyStrategicsCount(*city, g.GetOwner());
    return true;
}

// Linux XP2 RVA 0x23dcae0
bool GovernorAdjustCityCopyStrategicsForImport::Remove(Governors& m, Instance& g) const {
    if (auto city = recipient(m, g))
        m.envoys->DecrementCopyStrategicsCount(*city, g.GetOwner());
    return true;
}

// Linux XP2 RVA 0x23e5ae0
void Governors::OnGovernorEstablished(Instance* g, Site* city) {
    if (!g || !city || g->GetType() == -1 || !g->GetDefinition(rules)) return;
    attach(*this, *g, -1);
}

// Linux XP2 RVA 0x23e60e0
void Governors::OnGovernorPromoted(Instance* g, Int promotion) {
    if (!g || promotion == -1 || g->GetType() == -1) return;
    const auto* def = g->GetDefinition(rules);
    if (!def) return;
    const bool established = g->IsEstablished();
    bool disabled = def->cannot_assign;
    for (const auto& row : rules.assignment_rules) {
        if (row && prevents_assignment(*row, *def)) {
            disabled = true;
            break;
        }
    }
    if (established || disabled) attach(*this, *g, promotion);
}

// Linux XP2 RVA 0x23e5ee0
void Governors::OnGovernorRemovedFromCity(Instance* g, Site* city) {
    if (!g || !city) return;
    if (game_effects) game_effects->Detach(*g);
    for (auto index : std::exchange(g->attached, {}))
        ApplyGovernorRow(*this, *g, g->EditAssignedCity(*this), index, true);
}

} // namespace c6::governors

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>
// XP2 pending 0x2246bd0
c6::governors::Rules::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2246bd0: xorps  xmm0,xmm0
    0x2246bd3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2246bd7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2246bdb: movups XMMWORD PTR [rdi],xmm0
    0x2246bde: ret
    */
    throw "TODO: reconstruct 0x2246bd0";
}
// XP2 pending 0x2249070
c6::governors::Rules::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2249070: push   rbx
    0x2249071: mov    rbx,rdi
    0x2249074: call   1e06b80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>::clear()@plt>
    0x2249079: lea    rdi,[rbx+0x18]
    0x224907d: call   1e08c40 <std::__1::__vector_base<GameCore::Definition::Governor*, std::__1::allocator<GameCore::Definition::Governor*> >::~__vector_base()@plt>
    0x2249082: mov    rdi,rbx
    0x2249085: pop    rbx
    0x2249086: jmp    1e08c40 <std::__1::__vector_base<GameCore::Definition::Governor*, std::__1::allocator<GameCore::Definition::Governor*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2249070";
}
// XP2 pending 0x22a1240
void c6::governors::Rules::clear() {
    /* XP2 assembly
    0x22a1240: push   r15
    0x22a1242: push   r14
    0x22a1244: push   rbx
    0x22a1245: mov    r14,rdi
    0x22a1248: mov    rbx,QWORD PTR [r14]
    0x22a124b: mov    r15,QWORD PTR [r14+0x8]
    0x22a124f: cmp    rbx,r15
    0x22a1252: je     22a1277
    0x22a1254: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a1260: mov    rdi,QWORD PTR [rbx]
    0x22a1263: test   rdi,rdi
    0x22a1266: je     22a126e
    0x22a1268: mov    rax,QWORD PTR [rdi]
    0x22a126b: call   QWORD PTR [rax+0x8]
    0x22a126e: add    rbx,0x8
    0x22a1272: cmp    r15,rbx
    0x22a1275: jne    22a1260
    0x22a1277: mov    rax,QWORD PTR [r14]
    0x22a127a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a127e: mov    QWORD PTR [r14+0x8],rax
    0x22a1282: mov    QWORD PTR [r14+0x20],rcx
    0x22a1286: pop    rbx
    0x22a1287: pop    r14
    0x22a1289: pop    r15
    0x22a128b: ret
    */
    throw "TODO: reconstruct 0x22a1240";
}
// XP2 pending 0x22d4040
void c6::governors::Rules::reserve(uint32_t count) {
    /* XP2 assembly
    0x22d4040: push   r14
    0x22d4042: push   rbx
    0x22d4043: push   rax
    0x22d4044: mov    rbx,rdi
    0x22d4047: mov    r14d,esi
    0x22d404a: mov    rsi,r14
    0x22d404d: call   1f2af00 <std::__1::vector<GameCore::Definition::Governor*, std::__1::allocator<GameCore::Definition::Governor*> >::reserve(unsigned long)@plt>
    0x22d4052: add    rbx,0x18
    0x22d4056: mov    rdi,rbx
    0x22d4059: mov    rsi,r14
    0x22d405c: add    rsp,0x8
    0x22d4060: pop    rbx
    0x22d4061: pop    r14
    0x22d4063: jmp    1f2af00 <std::__1::vector<GameCore::Definition::Governor*, std::__1::allocator<GameCore::Definition::Governor*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22d4040";
}
// XP2 pending 0x22d4080
void c6::governors::Rules::push_back(GameCore::Definition::Governor * value) {
    /* XP2 assembly
    0x22d4080: push   r14
    0x22d4082: push   rbx
    0x22d4083: push   rax
    0x22d4084: mov    rbx,rdi
    0x22d4087: mov    QWORD PTR [rsp],rsi
    0x22d408b: test   rsi,rsi
    0x22d408e: je     22d40d8
    0x22d4090: mov    rax,QWORD PTR [rbx+0x8]
    0x22d4094: cmp    rax,QWORD PTR [rbx+0x10]
    0x22d4098: jae    22d40a8
    0x22d409a: mov    rcx,QWORD PTR [rsp]
    0x22d409e: mov    QWORD PTR [rax],rcx
    0x22d40a1: add    QWORD PTR [rbx+0x8],0x8
    0x22d40a6: jmp    22d40b3
    0x22d40a8: mov    rsi,rsp
    0x22d40ab: mov    rdi,rbx
    0x22d40ae: call   1f03410 <void std::__1::vector<GameCore::Definition::Governor*, std::__1::allocator<GameCore::Definition::Governor*> >::__emplace_back_slow_path<GameCore::Definition::Governor*&>(GameCore::Definition::Governor*&)@plt>
    0x22d40b3: mov    rdi,QWORD PTR [rbx+0x18]
    0x22d40b7: mov    rsi,QWORD PTR [rbx+0x20]
    0x22d40bb: lea    rbx,[rbx+0x18]
    0x22d40bf: mov    r14,rsp
    0x22d40c2: mov    rdx,r14
    0x22d40c5: call   1e68a80 <std::__1::__wrap_iter<GameCore::Definition::Governor**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Governor**>, GameCore::Definition::Governor*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>::push_back(GameCore::Definition::Governor*)::{lambda(GameCore::Definition::Governor const*, GameCore::Definition::Governor const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Governor**>, std::__1::__wrap_iter<GameCore::Definition::Governor**>, GameCore::Definition::Governor* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>::push_back(GameCore::Definition::Governor*)::{lambda(GameCore::Definition::Governor const*, GameCore::Definition::Governor const*)#1})@plt>
    0x22d40ca: mov    rdi,rbx
    0x22d40cd: mov    rsi,rax
    0x22d40d0: mov    rdx,r14
    0x22d40d3: call   1f33cd0 <std::__1::__wrap_iter<GameCore::Definition::Governor**> std::__1::vector<GameCore::Definition::Governor*, std::__1::allocator<GameCore::Definition::Governor*> >::emplace<GameCore::Definition::Governor*&>(std::__1::__wrap_iter<GameCore::Definition::Governor* const*>, GameCore::Definition::Governor*&)@plt>
    0x22d40d8: add    rsp,0x8
    0x22d40dc: pop    rbx
    0x22d40dd: pop    r14
    0x22d40df: ret
    */
    throw "TODO: reconstruct 0x22d4080";
}
// XP2 pending 0x2294f10
c6::governors::Rules::iterator c6::governors::Rules::begin() {
    /* XP2 assembly
    0x2294f10: mov    rax,QWORD PTR [rdi]
    0x2294f13: ret
    */
    throw "TODO: reconstruct 0x2294f10";
}
// XP2 pending 0x2104320
c6::governors::Rules::const_iterator c6::governors::Rules::begin() const {
    /* XP2 assembly
    0x2104320: mov    rax,QWORD PTR [rdi]
    0x2104323: ret
    */
    throw "TODO: reconstruct 0x2104320";
}
// XP2 pending 0x2294f20
c6::governors::Rules::iterator c6::governors::Rules::end() {
    /* XP2 assembly
    0x2294f20: mov    rax,QWORD PTR [rdi+0x8]
    0x2294f24: ret
    */
    throw "TODO: reconstruct 0x2294f20";
}
// XP2 pending 0x2104330
c6::governors::Rules::const_iterator c6::governors::Rules::end() const {
    /* XP2 assembly
    0x2104330: mov    rax,QWORD PTR [rdi+0x8]
    0x2104334: ret
    */
    throw "TODO: reconstruct 0x2104330";
}
// XP2 pending 0x2295660
const GameCore::Definition::Governor * c6::governors::Rules::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2295660: push   rbp
    0x2295661: push   r15
    0x2295663: push   r14
    0x2295665: push   rbx
    0x2295666: push   rax
    0x2295667: mov    r15d,esi
    0x229566a: mov    rbx,QWORD PTR [rdi]
    0x229566d: mov    rbp,QWORD PTR [rdi+0x8]
    0x2295671: xor    r14d,r14d
    0x2295674: cmp    rbx,rbp
    0x2295677: je     229569b
    0x2295679: nop    DWORD PTR [rax+0x0]
    0x2295680: mov    rdi,QWORD PTR [rbx]
    0x2295683: call   1f0b180 <GameCore::Definition::Governor::GetDatabaseRowId() const@plt>
    0x2295688: cmp    eax,r15d
    0x229568b: je     2295698
    0x229568d: add    rbx,0x8
    0x2295691: cmp    rbp,rbx
    0x2295694: jne    2295680
    0x2295696: jmp    229569b
    0x2295698: mov    r14,QWORD PTR [rbx]
    0x229569b: mov    rax,r14
    0x229569e: add    rsp,0x8
    0x22956a2: pop    rbx
    0x22956a3: pop    r14
    0x22956a5: pop    r15
    0x22956a7: pop    rbp
    0x22956a8: ret
    */
    throw "TODO: reconstruct 0x2295660";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Governor
// XP2 pending 0x2236850
c6::governors::Definition::Definition() {
    /* XP2 assembly
    0x2236850: push   rbp
    0x2236851: push   r15
    0x2236853: push   r14
    0x2236855: push   r13
    0x2236857: push   r12
    0x2236859: push   rbx
    0x223685a: sub    rsp,0x18
    0x223685e: mov    rbx,rdi
    0x2236861: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2236866: mov    rax,QWORD PTR [rip+0x18d3943]        # 3b0a1b0 <vtable for GameCore::Definition::Governor+0xe4e08>
    0x223686d: add    rax,0x10
    0x2236871: mov    QWORD PTR [rbx],rax
    0x2236874: lea    r14,[rbx+0x28]
    0x2236878: mov    rdi,r14
    0x223687b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2236880: lea    rbp,[rbx+0x30]
    0x2236884: mov    rdi,rbp
    0x2236887: mov    QWORD PTR [rsp+0x10],r14
    0x223688c: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2236891: lea    r12,[rbx+0x38]
    0x2236895: mov    rdi,r12
    0x2236898: mov    QWORD PTR [rsp+0x8],rbp
    0x223689d: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22368a2: lea    r15,[rbx+0x50]
    0x22368a6: mov    rdi,r15
    0x22368a9: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22368ae: lea    r13,[rbx+0x58]
    0x22368b2: mov    rdi,r13
    0x22368b5: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22368ba: lea    r14,[rbx+0x60]
    0x22368be: mov    rdi,r14
    0x22368c1: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22368c6: lea    rdi,[rbx+0x68]
    0x22368ca: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22368cf: lea    rdi,[rbx+0x70]
    0x22368d3: call   1e7bc40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GovernorPromotion>::DefinitionReferenceCollection()@plt>
    0x22368d8: add    rbx,0x88
    0x22368df: mov    rdi,rbx
    0x22368e2: add    rsp,0x18
    0x22368e6: pop    rbx
    0x22368e7: pop    r12
    0x22368e9: pop    r13
    0x22368eb: pop    r14
    0x22368ed: pop    r15
    0x22368ef: pop    rbp
    0x22368f0: jmp    1e78720 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::SecretSociety>::DefinitionReferenceCollection()@plt>
    0x22368f5: mov    rbp,rax
    0x22368f8: mov    rdi,r14
    0x22368fb: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2236900: jmp    2236905
    0x2236902: mov    rbp,rax
    0x2236905: mov    rdi,r13
    0x2236908: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223690d: jmp    2236912
    0x223690f: mov    rbp,rax
    0x2236912: mov    rdi,r15
    0x2236915: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223691a: jmp    223691f
    0x223691c: mov    rbp,rax
    0x223691f: mov    rdi,r12
    0x2236922: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2236927: jmp    223692c
    0x2236929: mov    rbp,rax
    0x223692c: mov    rdi,QWORD PTR [rsp+0x8]
    0x2236931: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2236936: mov    rdi,QWORD PTR [rsp+0x10]
    0x223693b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2236940: mov    rdi,rbx
    0x2236943: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2236948: mov    rdi,rbp
    0x223694b: call   1f76d40 <_Unwind_Resume@plt>
    0x2236950: mov    rbp,rax
    0x2236953: jmp    2236936
    0x2236955: mov    rbp,rax
    0x2236958: jmp    2236940
    */
    throw "TODO: reconstruct 0x2236850";
}
// XP2 pending 0x227c760
c6::governors::Definition::~Definition() {
    /* XP2 assembly
    0x227c760: push   rbx
    0x227c761: mov    rbx,rdi
    0x227c764: mov    rax,QWORD PTR [rip+0x188da45]        # 3b0a1b0 <vtable for GameCore::Definition::Governor+0xe4e08>
    0x227c76b: add    rax,0x10
    0x227c76f: mov    QWORD PTR [rbx],rax
    0x227c772: lea    rdi,[rbx+0x88]
    0x227c779: call   1eeb6e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::SecretSociety>::~DefinitionReferenceCollection()@plt>
    0x227c77e: lea    rdi,[rbx+0x70]
    0x227c782: call   1ed7670 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GovernorPromotion>::~DefinitionReferenceCollection()@plt>
    0x227c787: lea    rdi,[rbx+0x68]
    0x227c78b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c790: lea    rdi,[rbx+0x60]
    0x227c794: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c799: lea    rdi,[rbx+0x58]
    0x227c79d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c7a2: lea    rdi,[rbx+0x50]
    0x227c7a6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c7ab: lea    rdi,[rbx+0x38]
    0x227c7af: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227c7b4: lea    rdi,[rbx+0x30]
    0x227c7b8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c7bd: lea    rdi,[rbx+0x28]
    0x227c7c1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c7c6: mov    rdi,rbx
    0x227c7c9: pop    rbx
    0x227c7ca: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227c760";
}
// XP2 pending 0x227c7d0
c6::governors::Definition::~Definition() {
    /* XP2 assembly
    0x227c7d0: push   rbx
    0x227c7d1: mov    rbx,rdi
    0x227c7d4: call   1e46b10 <GameCore::Definition::Governor::~Governor()@plt>
    0x227c7d9: mov    rdi,rbx
    0x227c7dc: pop    rbx
    0x227c7dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227c7d0";
}
// XP2 pending 0x2294f30
int32 c6::governors::Definition::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2294f30: mov    eax,DWORD PTR [rdi+0x10]
    0x2294f33: ret
    */
    throw "TODO: reconstruct 0x2294f30";
}
// XP2 pending 0x2236960
void c6::governors::Definition::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2236960: mov    DWORD PTR [rdi+0x10],esi
    0x2236963: ret
    */
    throw "TODO: reconstruct 0x2236960";
}
// XP2 pending 0x22d4070
void c6::governors::Definition::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22d4070: mov    DWORD PTR [rdi+0x14],esi
    0x22d4073: ret
    */
    throw "TODO: reconstruct 0x22d4070";
}
// XP2 pending 0x231c4d0
const char * c6::governors::Definition::GetTypeName() const {
    /* XP2 assembly
    0x231c4d0: add    rdi,0x28
    0x231c4d4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231c4d0";
}
// XP2 pending 0x2236970
void c6::governors::Definition::SetIsAssignCityState(bool assignCityState) {
    /* XP2 assembly
    0x2236970: mov    al,BYTE PTR [rdi+0x48]
    0x2236973: and    al,0xfe
    0x2236975: or     al,sil
    0x2236978: mov    BYTE PTR [rdi+0x48],al
    0x223697b: ret
    */
    throw "TODO: reconstruct 0x2236970";
}
// XP2 pending 0x21fb3e0
void c6::governors::Definition::SetDescription(const char * description) {
    /* XP2 assembly
    0x21fb3e0: add    rdi,0x50
    0x21fb3e4: test   rsi,rsi
    0x21fb3e7: je     21fb3ee
    0x21fb3e9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fb3ee: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21fb3e0";
}
// XP2 pending 0x21fb400
void c6::governors::Definition::SetGovernorType(const char * governorType) {
    /* XP2 assembly
    0x21fb400: push   r14
    0x21fb402: push   rbx
    0x21fb403: push   rax
    0x21fb404: mov    rbx,rsi
    0x21fb407: mov    r14,rdi
    0x21fb40a: lea    rdi,[r14+0x28]
    0x21fb40e: test   rbx,rbx
    0x21fb411: je     21fb425
    0x21fb413: mov    rsi,rbx
    0x21fb416: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fb41b: mov    rdi,rbx
    0x21fb41e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fb423: jmp    21fb42c
    0x21fb425: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21fb42a: xor    eax,eax
    0x21fb42c: mov    DWORD PTR [r14+0x18],eax
    0x21fb430: add    rsp,0x8
    0x21fb434: pop    rbx
    0x21fb435: pop    r14
    0x21fb437: ret
    */
    throw "TODO: reconstruct 0x21fb400";
}
// XP2 pending 0x2236980
void c6::governors::Definition::SetIdentityPressure(int32 identityPressure) {
    /* XP2 assembly
    0x2236980: mov    DWORD PTR [rdi+0x20],esi
    0x2236983: ret
    */
    throw "TODO: reconstruct 0x2236980";
}
// XP2 pending 0x21fb440
void c6::governors::Definition::SetImage(const char * image) {
    /* XP2 assembly
    0x21fb440: add    rdi,0x30
    0x21fb444: test   rsi,rsi
    0x21fb447: je     21fb44e
    0x21fb449: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fb44e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21fb440";
}
// XP2 pending 0x295d3d0
const char * c6::governors::Definition::GetName() const {
    /* XP2 assembly
    0x295d3d0: add    rdi,0x58
    0x295d3d4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x295d3d0";
}
// XP2 pending 0x21fb460
void c6::governors::Definition::SetName(const char * name) {
    /* XP2 assembly
    0x21fb460: add    rdi,0x58
    0x21fb464: test   rsi,rsi
    0x21fb467: je     21fb46e
    0x21fb469: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fb46e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21fb460";
}
// XP2 pending 0x21fb480
void c6::governors::Definition::SetShortTitle(const char * shortTitle) {
    /* XP2 assembly
    0x21fb480: add    rdi,0x60
    0x21fb484: test   rsi,rsi
    0x21fb487: je     21fb48e
    0x21fb489: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fb48e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21fb480";
}
// XP2 pending 0x21fb4a0
void c6::governors::Definition::SetTitle(const char * title) {
    /* XP2 assembly
    0x21fb4a0: add    rdi,0x68
    0x21fb4a4: test   rsi,rsi
    0x21fb4a7: je     21fb4ae
    0x21fb4a9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fb4ae: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21fb4a0";
}
// XP2 pending 0x21fb4c0
void c6::governors::Definition::SetTraitType(const char * traitType) {
    /* XP2 assembly
    0x21fb4c0: push   r15
    0x21fb4c2: push   r14
    0x21fb4c4: push   rbx
    0x21fb4c5: sub    rsp,0x10
    0x21fb4c9: mov    rbx,rsi
    0x21fb4cc: mov    r14,rdi
    0x21fb4cf: test   rbx,rbx
    0x21fb4d2: je     21fb504
    0x21fb4d4: lea    r15,[rsp+0x8]
    0x21fb4d9: mov    rdi,r15
    0x21fb4dc: mov    rsi,rbx
    0x21fb4df: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21fb4e4: lea    rdi,[r14+0x38]
    0x21fb4e8: mov    rsi,r15
    0x21fb4eb: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21fb4f0: lea    rdi,[rsp+0x8]
    0x21fb4f5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fb4fa: mov    rdi,rbx
    0x21fb4fd: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fb502: jmp    21fb50f
    0x21fb504: lea    rdi,[r14+0x38]
    0x21fb508: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21fb50d: xor    eax,eax
    0x21fb50f: mov    DWORD PTR [r14+0x1c],eax
    0x21fb513: add    rsp,0x10
    0x21fb517: pop    rbx
    0x21fb518: pop    r14
    0x21fb51a: pop    r15
    0x21fb51c: ret
    0x21fb51d: mov    rbx,rax
    0x21fb520: lea    rdi,[rsp+0x8]
    0x21fb525: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fb52a: mov    rdi,rbx
    0x21fb52d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21fb4c0";
}
// XP2 pending 0x2236990
void c6::governors::Definition::SetTransitionStrength(int32 transitionStrength) {
    /* XP2 assembly
    0x2236990: mov    DWORD PTR [rdi+0x24],esi
    0x2236993: ret
    */
    throw "TODO: reconstruct 0x2236990";
}
// XP2 pending 0x2295210
void c6::governors::Definition::SetPromotionCollection(GameCore::Definition::GovernorPromotionReferenceCollection && promotionCollection) {
    /* XP2 assembly
    0x2295210: add    rdi,0x70
    0x2295214: jmp    1fb0db0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GovernorPromotion>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GovernorPromotion>&&)@plt>
    */
    throw "TODO: reconstruct 0x2295210";
}
// XP2 pending 0x2118eb0
const GameCore::Definition::SecretSocietyReferenceCollection & c6::governors::Definition::GetSecretSocietyCollection() const {
    /* XP2 assembly
    0x2118eb0: lea    rax,[rdi+0x88]
    0x2118eb7: ret
    */
    throw "TODO: reconstruct 0x2118eb0";
}
// XP2 pending 0x2295590
void c6::governors::Definition::SetSecretSocietyCollection(GameCore::Definition::SecretSocietyReferenceCollection && secretSocietyCollection) {
    /* XP2 assembly
    0x2295590: add    rdi,0x88
    0x2295597: jmp    1f84860 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::SecretSociety>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::SecretSociety>&&)@plt>
    */
    throw "TODO: reconstruct 0x2295590";
}
// XP2 pending 0x231c4a0
void c6::governors::Definition::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231c4a0: push   r14
    0x231c4a2: push   rbx
    0x231c4a3: push   rax
    0x231c4a4: mov    r14,rsi
    0x231c4a7: mov    rbx,rdi
    0x231c4aa: call   1f26430 <GameCore::Definition::Governor::GetTypeName() const@plt>
    0x231c4af: mov    rdi,rbx
    0x231c4b2: mov    rsi,r14
    0x231c4b5: mov    rdx,rax
    0x231c4b8: add    rsp,0x8
    0x231c4bc: pop    rbx
    0x231c4bd: pop    r14
    0x231c4bf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231c4a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GovernorCannotAssign
// XP2 pending 0x2236c00
c6::governors::GovernorCannotAssign::GovernorCannotAssign() {
    /* XP2 assembly
    0x2236c00: push   r14
    0x2236c02: push   rbx
    0x2236c03: push   rax
    0x2236c04: mov    rbx,rdi
    0x2236c07: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2236c0c: mov    rax,QWORD PTR [rip+0x18e9f7d]        # 3b20b90 <vtable for GameCore::Definition::GovernorCannotAssign+0xfb7a8>
    0x2236c13: add    rax,0x10
    0x2236c17: mov    QWORD PTR [rbx],rax
    0x2236c1a: lea    rdi,[rbx+0x20]
    0x2236c1e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2236c23: add    rsp,0x8
    0x2236c27: pop    rbx
    0x2236c28: pop    r14
    0x2236c2a: ret
    0x2236c2b: mov    r14,rax
    0x2236c2e: mov    rdi,rbx
    0x2236c31: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2236c36: mov    rdi,r14
    0x2236c39: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2236c00";
}
// XP2 pending 0x227c850
c6::governors::GovernorCannotAssign::~GovernorCannotAssign() {
    /* XP2 assembly
    0x227c850: push   rbx
    0x227c851: mov    rbx,rdi
    0x227c854: mov    rax,QWORD PTR [rip+0x18a4335]        # 3b20b90 <vtable for GameCore::Definition::GovernorCannotAssign+0xfb7a8>
    0x227c85b: add    rax,0x10
    0x227c85f: mov    QWORD PTR [rbx],rax
    0x227c862: lea    rdi,[rbx+0x20]
    0x227c866: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c86b: mov    rdi,rbx
    0x227c86e: pop    rbx
    0x227c86f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x227c850";
}
// XP2 pending 0x227c880
c6::governors::GovernorCannotAssign::~GovernorCannotAssign() {
    /* XP2 assembly
    0x227c880: push   rbx
    0x227c881: mov    rbx,rdi
    0x227c884: call   1ef1820 <GameCore::Definition::GovernorCannotAssign::~GovernorCannotAssign()@plt>
    0x227c889: mov    rdi,rbx
    0x227c88c: pop    rbx
    0x227c88d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227c880";
}
// XP2 pending 0x2236c40
void c6::governors::GovernorCannotAssign::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2236c40: mov    DWORD PTR [rdi+0x10],esi
    0x2236c43: ret
    */
    throw "TODO: reconstruct 0x2236c40";
}
// XP2 pending 0x22d50b0
void c6::governors::GovernorCannotAssign::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22d50b0: mov    DWORD PTR [rdi+0x14],esi
    0x22d50b3: ret
    */
    throw "TODO: reconstruct 0x22d50b0";
}
// XP2 pending 0x21d7130
uint32 c6::governors::GovernorCannotAssign::GetTypeHash() const {
    /* XP2 assembly
    0x21d7130: mov    eax,DWORD PTR [rdi+0x18]
    0x21d7133: ret
    */
    throw "TODO: reconstruct 0x21d7130";
}
// XP2 pending 0x231c590
const char * c6::governors::GovernorCannotAssign::GetTypeName() const {
    /* XP2 assembly
    0x231c590: add    rdi,0x20
    0x231c594: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231c590";
}
// XP2 pending 0x2236c50
void c6::governors::GovernorCannotAssign::SetIsCannotAssign(bool cannotAssign) {
    /* XP2 assembly
    0x2236c50: mov    al,BYTE PTR [rdi+0x28]
    0x2236c53: and    al,0xfe
    0x2236c55: or     al,sil
    0x2236c58: mov    BYTE PTR [rdi+0x28],al
    0x2236c5b: ret
    */
    throw "TODO: reconstruct 0x2236c50";
}
// XP2 pending 0x21fb740
void c6::governors::GovernorCannotAssign::SetGovernorType(const char * governorType) {
    /* XP2 assembly
    0x21fb740: push   r14
    0x21fb742: push   rbx
    0x21fb743: push   rax
    0x21fb744: mov    rbx,rsi
    0x21fb747: mov    r14,rdi
    0x21fb74a: lea    rdi,[r14+0x20]
    0x21fb74e: test   rbx,rbx
    0x21fb751: je     21fb765
    0x21fb753: mov    rsi,rbx
    0x21fb756: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fb75b: mov    rdi,rbx
    0x21fb75e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fb763: jmp    21fb76c
    0x21fb765: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21fb76a: xor    eax,eax
    0x21fb76c: mov    DWORD PTR [r14+0x18],eax
    0x21fb770: add    rsp,0x8
    0x21fb774: pop    rbx
    0x21fb775: pop    r14
    0x21fb777: ret
    */
    throw "TODO: reconstruct 0x21fb740";
}
// XP2 pending 0x231c560
void c6::governors::GovernorCannotAssign::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231c560: push   r14
    0x231c562: push   rbx
    0x231c563: push   rax
    0x231c564: mov    r14,rsi
    0x231c567: mov    rbx,rdi
    0x231c56a: call   1ef1fa0 <GameCore::Definition::GovernorCannotAssign::GetTypeName() const@plt>
    0x231c56f: mov    rdi,rbx
    0x231c572: mov    rsi,r14
    0x231c575: mov    rdx,rax
    0x231c578: add    rsp,0x8
    0x231c57c: pop    rbx
    0x231c57d: pop    r14
    0x231c57f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231c560";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Governor::Instance
// XP2 pending 0x2a37710
AutoVariableString c6::governors::Instance::toString() const {
    /* XP2 assembly
    0x2a37710: push   rbp
    0x2a37711: push   r15
    0x2a37713: push   r14
    0x2a37715: push   r13
    0x2a37717: push   r12
    0x2a37719: push   rbx
    0x2a3771a: sub    rsp,0x78
    0x2a3771e: mov    rbx,rsi
    0x2a37721: mov    r14,rdi
    0x2a37724: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2a37729: mov    esi,0x40
    0x2a3772e: mov    rdi,r14
    0x2a37731: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2a37736: mov    eax,DWORD PTR [rbx+0x4]
    0x2a37739: mov    DWORD PTR [rsp+0x4],eax
    0x2a3773d: mov    eax,DWORD PTR [rbx+0x1c]
    0x2a37740: mov    DWORD PTR [rsp],eax
    0x2a37743: lea    rdi,[rbx+0x8]
    0x2a37747: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2a3774c: mov    QWORD PTR [rsp+0x10],rax
    0x2a37751: lea    rdi,[rbx+0x10]
    0x2a37755: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2a3775a: mov    ebp,eax
    0x2a3775c: mov    eax,DWORD PTR [rbx+0x18]
    0x2a3775f: mov    QWORD PTR [rsp+0x70],rax
    0x2a37764: mov    eax,DWORD PTR [rbx+0x1c]
    0x2a37767: mov    QWORD PTR [rsp+0x68],rax
    0x2a3776c: mov    eax,DWORD PTR [rbx+0x20]
    0x2a3776f: mov    QWORD PTR [rsp+0x60],rax
    0x2a37774: mov    eax,DWORD PTR [rbx+0x24]
    0x2a37777: mov    QWORD PTR [rsp+0x58],rax
    0x2a3777c: mov    eax,DWORD PTR [rbx+0x28]
    0x2a3777f: mov    QWORD PTR [rsp+0x50],rax
    0x2a37784: mov    eax,DWORD PTR [rbx+0x2c]
    0x2a37787: mov    QWORD PTR [rsp+0x48],rax
    0x2a3778c: mov    eax,DWORD PTR [rbx+0x30]
    0x2a3778f: mov    QWORD PTR [rsp+0x40],rax
    0x2a37794: movzx  eax,BYTE PTR [rbx+0x34]
    0x2a37798: mov    QWORD PTR [rsp+0x38],rax
    0x2a3779d: mov    eax,DWORD PTR [rbx+0x88]
    0x2a377a3: mov    QWORD PTR [rsp+0x30],rax
    0x2a377a8: mov    eax,DWORD PTR [rbx+0x8c]
    0x2a377ae: mov    QWORD PTR [rsp+0x28],rax
    0x2a377b3: mov    eax,DWORD PTR [rbx+0x90]
    0x2a377b9: mov    QWORD PTR [rsp+0x20],rax
    0x2a377be: mov    eax,DWORD PTR [rbx+0x94]
    0x2a377c4: mov    QWORD PTR [rsp+0x18],rax
    0x2a377c9: mov    eax,DWORD PTR [rbx+0xc0]
    0x2a377cf: mov    QWORD PTR [rsp+0x8],rax
    0x2a377d4: mov    r15d,DWORD PTR [rbx+0xc4]
    0x2a377db: mov    r12d,DWORD PTR [rbx+0xc8]
    0x2a377e2: mov    r11d,DWORD PTR [rbx+0xcc]
    0x2a377e9: mov    r13d,DWORD PTR [rbx+0xd0]
    0x2a377f0: mov    r10d,DWORD PTR [rbx+0xd4]
    0x2a377f7: movzx  ebx,BYTE PTR [rbx+0x98]
    0x2a377fe: sub    rsp,0x8
    0x2a37802: lea    rsi,[rip+0x51da4c]        # 2f55255 <Serialization::CurrentGrievenceScoreModifierListVersion+0x85>
    0x2a37809: mov    eax,0x0
    0x2a3780e: mov    rdi,r14
    0x2a37811: mov    edx,DWORD PTR [rsp+0x8]
    0x2a37815: mov    ecx,DWORD PTR [rsp+0xc]
    0x2a37819: mov    r8,QWORD PTR [rsp+0x18]
    0x2a3781e: mov    r9d,ebp
    0x2a37821: push   rbx
    0x2a37822: push   r10
    0x2a37824: push   r13
    0x2a37826: push   r11
    0x2a37828: push   r12
    0x2a3782a: push   r15
    0x2a3782c: push   QWORD PTR [rsp+0x40]
    0x2a37830: push   QWORD PTR [rsp+0x58]
    0x2a37834: push   QWORD PTR [rsp+0x68]
    0x2a37838: push   QWORD PTR [rsp+0x78]
    0x2a3783c: push   QWORD PTR [rsp+0x88]
    0x2a37843: push   QWORD PTR [rsp+0x98]
    0x2a3784a: push   QWORD PTR [rsp+0xa8]
    0x2a37851: push   QWORD PTR [rsp+0xb8]
    0x2a37858: push   QWORD PTR [rsp+0xc8]
    0x2a3785f: push   QWORD PTR [rsp+0xd8]
    0x2a37866: push   QWORD PTR [rsp+0xe8]
    0x2a3786d: push   QWORD PTR [rsp+0xf8]
    0x2a37874: push   QWORD PTR [rsp+0x108]
    0x2a3787b: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2a37880: add    rsp,0xa0
    0x2a37887: mov    rax,r14
    0x2a3788a: add    rsp,0x78
    0x2a3788e: pop    rbx
    0x2a3788f: pop    r12
    0x2a37891: pop    r13
    0x2a37893: pop    r14
    0x2a37895: pop    r15
    0x2a37897: pop    rbp
    0x2a37898: ret
    0x2a37899: mov    rbx,rax
    0x2a3789c: mov    rdi,r14
    0x2a3789f: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a378a4: mov    rdi,rbx
    0x2a378a7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2a37710";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Governors
// XP2 pending 0x2b09560
GameCore::Player::Governors * c6::governors::Governors::Create() {
    /* XP2 assembly
    0x2b09560: push   rbp
    0x2b09561: push   r14
    0x2b09563: push   rbx
    0x2b09564: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2b09569: mov    ebp,eax
    0x2b0956b: lea    rdx,[rip+0x457df2]        # 2f61364 <RecycledIDContainerVersion_Current+0x4>
    0x2b09572: mov    edi,0x180
    0x2b09577: mov    ecx,0x7f
    0x2b0957c: mov    r8d,0x33
    0x2b09582: xor    r9d,r9d
    0x2b09585: mov    esi,ebp
    0x2b09587: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2b0958c: mov    rbx,rax
    0x2b0958f: mov    rdi,rbx
    0x2b09592: call   1f26040 <GameCore::Player::Governors::Governors()@plt>
    0x2b09597: mov    rax,rbx
    0x2b0959a: pop    rbx
    0x2b0959b: pop    r14
    0x2b0959d: pop    rbp
    0x2b0959e: ret
    0x2b0959f: mov    r14,rax
    0x2b095a2: lea    rdx,[rip+0x457dbb]        # 2f61364 <RecycledIDContainerVersion_Current+0x4>
    0x2b095a9: mov    ecx,0x7f
    0x2b095ae: mov    r8d,0x33
    0x2b095b4: xor    r9d,r9d
    0x2b095b7: mov    rdi,rbx
    0x2b095ba: mov    esi,ebp
    0x2b095bc: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2b095c1: mov    rdi,r14
    0x2b095c4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2b09560";
}
// XP2 pending 0x2b095d0
c6::governors::Governors::Governors() {
    /* XP2 assembly
    0x2b095d0: push   rbp
    0x2b095d1: push   r15
    0x2b095d3: push   r14
    0x2b095d5: push   r13
    0x2b095d7: push   r12
    0x2b095d9: push   rbx
    0x2b095da: sub    rsp,0x48
    0x2b095de: mov    rbx,rdi
    0x2b095e1: call   1ea9d10 <GameCore::Player::Component::IInstance::IInstance()@plt>
    0x2b095e6: mov    rax,QWORD PTR [rip+0xffe193]        # 3b07780 <vtable for GameCore::Player::Governors+0x2c0d0>
    0x2b095ed: add    rax,0x10
    0x2b095f1: mov    QWORD PTR [rbx],rax
    0x2b095f4: mov    DWORD PTR [rbx+0x14],0x0
    0x2b095fb: lea    r14,[rbx+0x18]
    0x2b095ff: mov    rdi,r14
    0x2b09602: call   1e51fc0 <RecycledIDContainer<GameCore::Governor::Instance, 8u, 16u>::RecycledIDContainer()@plt>
    0x2b09607: lea    rdi,[rbx+0x68]
    0x2b0960b: mov    QWORD PTR [rsp+0x38],rdi
    0x2b09610: call   1efd710 <GameCore::ParentPtr<GameCore::Player::Instance>::ParentPtr()@plt>
    0x2b09615: lea    rsi,[rip+0x457d94]        # 2f613b0 <RecycledIDContainerVersion_Current+0x50>
    0x2b0961c: lea    rdi,[rsp+0x10]
    0x2b09621: mov    QWORD PTR [rsp+0x40],r14
    0x2b09626: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2b0962b: call   1e06a60 <AutoVariable::GetSyncManager()@plt>
    0x2b09630: lea    r12,[rbx+0x70]
    0x2b09634: lea    rdx,[rsp+0x10]
    0x2b09639: mov    rdi,r12
    0x2b0963c: mov    rsi,rbx
    0x2b0963f: mov    rcx,rax
    0x2b09642: call   1e6d2f0 <FAutoArchiveClassContainer<GameCore::Player::Governors>::FAutoArchiveClassContainer(GameCore::Player::Governors&, AutoVariableString const&, FGameSyncInterface*)@plt>
    0x2b09647: lea    rdi,[rsp+0x10]
    0x2b0964c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2b09651: lea    rsi,[rip+0x457d6a]        # 2f613c2 <RecycledIDContainerVersion_Current+0x62>
    0x2b09658: lea    rdi,[rsp+0x10]
    0x2b0965d: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2b09662: lea    rbp,[rbx+0x108]
    0x2b09669: mov    DWORD PTR [rsp+0xc],0x0
    0x2b09671: lea    rsi,[rsp+0x10]
    0x2b09676: lea    rcx,[rsp+0xc]
    0x2b0967b: xor    r8d,r8d
    0x2b0967e: mov    rdi,rbp
    0x2b09681: mov    rdx,r12
    0x2b09684: call   1f4f370 <FAutoVariable<int, GameCore::Player::Governors>::FAutoVariable(AutoVariableString const&, FAutoArchive&, int&&, bool)@plt>
    0x2b09689: lea    rdi,[rsp+0x10]
    0x2b0968e: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2b09693: lea    rsi,[rip+0x457d3a]        # 2f613d4 <RecycledIDContainerVersion_Current+0x74>
    0x2b0969a: lea    rdi,[rsp+0x10]
    0x2b0969f: mov    QWORD PTR [rsp+0x30],rbp
    0x2b096a4: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2b096a9: lea    r13,[rbx+0x120]
    0x2b096b0: mov    DWORD PTR [rsp+0xc],0x0
    0x2b096b8: lea    rsi,[rsp+0x10]
    0x2b096bd: lea    rcx,[rsp+0xc]
    0x2b096c2: xor    r8d,r8d
    0x2b096c5: mov    rdi,r13
    0x2b096c8: mov    rdx,r12
    0x2b096cb: call   1f4f370 <FAutoVariable<int, GameCore::Player::Governors>::FAutoVariable(AutoVariableString const&, FAutoArchive&, int&&, bool)@plt>
    0x2b096d0: lea    rdi,[rsp+0x10]
    0x2b096d5: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2b096da: lea    rsi,[rip+0x457d0e]        # 2f613ef <RecycledIDContainerVersion_Current+0x8f>
    0x2b096e1: lea    rdi,[rsp+0x10]
    0x2b096e6: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2b096eb: lea    r14,[rbx+0x138]
    0x2b096f2: mov    BYTE PTR [rsp+0xc],0x0
    0x2b096f7: lea    rsi,[rsp+0x10]
    0x2b096fc: lea    rcx,[rsp+0xc]
    0x2b09701: xor    r8d,r8d
    0x2b09704: mov    rdi,r14
    0x2b09707: mov    rdx,r12
    0x2b0970a: call   1f07670 <FAutoVariable<bool, GameCore::Player::Governors>::FAutoVariable(AutoVariableString const&, FAutoArchive&, bool&&, bool)@plt>
    0x2b0970f: lea    rdi,[rsp+0x10]
    0x2b09714: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2b09719: lea    rsi,[rip+0x457ce2]        # 2f61402 <RecycledIDContainerVersion_Current+0xa2>
    0x2b09720: lea    rdi,[rsp+0x10]
    0x2b09725: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2b0972a: lea    r15,[rbx+0x150]
    0x2b09731: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x2b09739: lea    rsi,[rsp+0x10]
    0x2b0973e: lea    rcx,[rsp+0xc]
    0x2b09743: xor    r8d,r8d
    0x2b09746: mov    rdi,r15
    0x2b09749: mov    rdx,r12
    0x2b0974c: call   1e0c380 <FAutoVariable<GameCore::GovernorTypes, GameCore::Player::Governors>::FAutoVariable(AutoVariableString const&, FAutoArchive&, GameCore::GovernorTypes&&, bool)@plt>
    0x2b09751: lea    rdi,[rsp+0x10]
    0x2b09756: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2b0975b: lea    rsi,[rip+0x457cb3]        # 2f61415 <RecycledIDContainerVersion_Current+0xb5>
    0x2b09762: lea    rdi,[rsp+0x10]
    0x2b09767: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2b0976c: lea    rdi,[rbx+0x168]
    0x2b09773: mov    DWORD PTR [rsp+0xc],0x0
    0x2b0977b: lea    rsi,[rsp+0x10]
    0x2b09780: lea    rcx,[rsp+0xc]
    0x2b09785: xor    r8d,r8d
    0x2b09788: mov    rdx,r12
    0x2b0978b: call   1f4f370 <FAutoVariable<int, GameCore::Player::Governors>::FAutoVariable(AutoVariableString const&, FAutoArchive&, int&&, bool)@plt>
    0x2b09790: lea    rdi,[rsp+0x10]
    0x2b09795: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2b0979a: add    rsp,0x48
    0x2b0979e: pop    rbx
    0x2b0979f: pop    r12
    0x2b097a1: pop    r13
    0x2b097a3: pop    r14
    0x2b097a5: pop    r15
    0x2b097a7: pop    rbp
    0x2b097a8: ret
    0x2b097a9: mov    rbp,rax
    0x2b097ac: lea    rdi,[rsp+0x10]
    0x2b097b1: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2b097b6: jmp    2b097bb
    0x2b097b8: mov    rbp,rax
    0x2b097bb: mov    rdi,r15
    0x2b097be: call   1e5cae0 <FAutoVariable<GameCore::GovernorTypes, GameCore::Player::Governors>::~FAutoVariable()@plt>
    0x2b097c3: jmp    2b097d7
    0x2b097c5: mov    rbp,rax
    0x2b097c8: lea    rdi,[rsp+0x10]
    0x2b097cd: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2b097d2: jmp    2b097d7
    0x2b097d4: mov    rbp,rax
    0x2b097d7: mov    rdi,r14
    0x2b097da: call   1ecf2a0 <FAutoVariable<bool, GameCore::Player::Governors>::~FAutoVariable()@plt>
    0x2b097df: jmp    2b097f3
    0x2b097e1: mov    rbp,rax
    0x2b097e4: lea    rdi,[rsp+0x10]
    0x2b097e9: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2b097ee: jmp    2b097f3
    0x2b097f0: mov    rbp,rax
    0x2b097f3: mov    rdi,r13
    0x2b097f6: call   1e714e0 <FAutoVariable<int, GameCore::Player::Governors>::~FAutoVariable()@plt>
    0x2b097fb: mov    rdi,QWORD PTR [rsp+0x30]
    0x2b09800: call   1e714e0 <FAutoVariable<int, GameCore::Player::Governors>::~FAutoVariable()@plt>
    0x2b09805: mov    rdi,r12
    0x2b09808: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2b0980d: mov    rdi,QWORD PTR [rsp+0x38]
    0x2b09812: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x2b09817: mov    rdi,QWORD PTR [rsp+0x40]
    0x2b0981c: call   1e84ac0 <RecycledIDContainer<GameCore::Governor::Instance, 8u, 16u>::~RecycledIDContainer()@plt>
    0x2b09821: mov    rdi,rbx
    0x2b09824: call   1e51380 <GameCore::Player::Component::IInstance::~IInstance()@plt>
    0x2b09829: mov    rdi,rbp
    0x2b0982c: call   1f76d40 <_Unwind_Resume@plt>
    0x2b09831: mov    rbp,rax
    0x2b09834: lea    rdi,[rsp+0x10]
    0x2b09839: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2b0983e: jmp    2b097fb
    0x2b09840: mov    rbp,rax
    0x2b09843: jmp    2b097fb
    0x2b09845: mov    rbp,rax
    0x2b09848: lea    rdi,[rsp+0x10]
    0x2b0984d: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2b09852: jmp    2b09805
    0x2b09854: mov    rbp,rax
    0x2b09857: jmp    2b09805
    0x2b09859: mov    rbp,rax
    0x2b0985c: jmp    2b0980d
    0x2b0985e: mov    rbp,rax
    0x2b09861: jmp    2b09821
    0x2b09863: mov    rbp,rax
    0x2b09866: lea    rdi,[rsp+0x10]
    0x2b0986b: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2b09870: jmp    2b0980d
    */
    throw "TODO: reconstruct 0x2b095d0";
}
// XP2 pending 0x2b09880
c6::governors::Governors::~Governors() {
    /* XP2 assembly
    0x2b09880: push   rbx
    0x2b09881: mov    rbx,rdi
    0x2b09884: mov    rax,QWORD PTR [rip+0xffdef5]        # 3b07780 <vtable for GameCore::Player::Governors+0x2c0d0>
    0x2b0988b: add    rax,0x10
    0x2b0988f: mov    QWORD PTR [rbx],rax
    0x2b09892: lea    rdi,[rbx+0x168]
    0x2b09899: call   1e714e0 <FAutoVariable<int, GameCore::Player::Governors>::~FAutoVariable()@plt>
    0x2b0989e: lea    rdi,[rbx+0x150]
    0x2b098a5: call   1e5cae0 <FAutoVariable<GameCore::GovernorTypes, GameCore::Player::Governors>::~FAutoVariable()@plt>
    0x2b098aa: lea    rdi,[rbx+0x138]
    0x2b098b1: call   1ecf2a0 <FAutoVariable<bool, GameCore::Player::Governors>::~FAutoVariable()@plt>
    0x2b098b6: lea    rdi,[rbx+0x120]
    0x2b098bd: call   1e714e0 <FAutoVariable<int, GameCore::Player::Governors>::~FAutoVariable()@plt>
    0x2b098c2: lea    rdi,[rbx+0x108]
    0x2b098c9: call   1e714e0 <FAutoVariable<int, GameCore::Player::Governors>::~FAutoVariable()@plt>
    0x2b098ce: lea    rdi,[rbx+0x70]
    0x2b098d2: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2b098d7: lea    rdi,[rbx+0x68]
    0x2b098db: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x2b098e0: lea    rdi,[rbx+0x18]
    0x2b098e4: call   1e84ac0 <RecycledIDContainer<GameCore::Governor::Instance, 8u, 16u>::~RecycledIDContainer()@plt>
    0x2b098e9: mov    rdi,rbx
    0x2b098ec: pop    rbx
    0x2b098ed: jmp    1e51380 <GameCore::Player::Component::IInstance::~IInstance()@plt>
    */
    throw "TODO: reconstruct 0x2b09880";
}
// XP2 pending 0x2b09900
c6::governors::Governors::~Governors() {
    /* XP2 assembly
    0x2b09900: push   rbx
    0x2b09901: mov    rbx,rdi
    0x2b09904: call   1efcbe0 <GameCore::Player::Governors::~Governors()@plt>
    0x2b09909: mov    rdi,rbx
    0x2b0990c: pop    rbx
    0x2b0990d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2b09900";
}
// XP2 pending 0x2b0b100
const bool c6::governors::Governors::CanEverEarnPromotion(GameCore::GovernorTypes eGovernor, GameCore::GovernorPromotionTypes ePromotion) const {
    /* XP2 assembly
    0x2b0b100: push   rbp
    0x2b0b101: push   r14
    0x2b0b103: push   rbx
    0x2b0b104: mov    ebx,edx
    0x2b0b106: mov    r14d,esi
    0x2b0b109: xor    eax,eax
    0x2b0b10b: cmp    r14d,0xffffffff
    0x2b0b10f: je     2b0b16c
    0x2b0b111: cmp    ebx,0xffffffff
    0x2b0b114: je     2b0b16c
    0x2b0b116: call   1e47910 <GameCore::Definitions::GetGovernorPromotionDefinitions()@plt>
    0x2b0b11b: mov    rdi,rax
    0x2b0b11e: mov    esi,ebx
    0x2b0b120: call   1f1e470 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>::At(unsigned int) const@plt>
    0x2b0b125: mov    rdi,rax
    0x2b0b128: call   1f499b0 <GameCore::Definition::GovernorPromotion::GetGovernorCollection() const@plt>
    0x2b0b12d: mov    rbp,rax
    0x2b0b130: mov    rdi,rbp
    0x2b0b133: call   1ed9aa0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Governor>::begin() const@plt>
    0x2b0b138: mov    rbx,rax
    0x2b0b13b: mov    rdi,rbp
    0x2b0b13e: call   1f641e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Governor>::end() const@plt>
    0x2b0b143: mov    rbp,rax
    0x2b0b146: cmp    rbx,rbp
    0x2b0b149: je     2b0b166
    0x2b0b14b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2b0b150: mov    rdi,QWORD PTR [rbx]
    0x2b0b153: call   1f3e4f0 <GameCore::Definition::Governor::GetCollectionIndex() const@plt>
    0x2b0b158: cmp    eax,r14d
    0x2b0b15b: je     2b0b16a
    0x2b0b15d: add    rbx,0x8
    0x2b0b161: cmp    rbp,rbx
    0x2b0b164: jne    2b0b150
    0x2b0b166: xor    eax,eax
    0x2b0b168: jmp    2b0b16c
    0x2b0b16a: mov    al,0x1
    0x2b0b16c: pop    rbx
    0x2b0b16d: pop    r14
    0x2b0b16f: pop    rbp
    0x2b0b170: ret
    */
    throw "TODO: reconstruct 0x2b0b100";
}
// XP2 pending 0x2b0c910
bool c6::governors::Governors::IsGovernorEstablished(GameCore::Governor::Instance * pkGovernor) {
    /* XP2 assembly
    0x2b0c910: test   rsi,rsi
    0x2b0c913: je     2b0c91d
    0x2b0c915: mov    rdi,rsi
    0x2b0c918: jmp    1e0e080 <GameCore::Governor::Instance::IsEstablished() const@plt>
    0x2b0c91d: xor    eax,eax
    0x2b0c91f: ret
    */
    throw "TODO: reconstruct 0x2b0c910";
}
// XP2 pending 0x242bd00
void c6::governors::Governors::SetTargetGovernor(GameCore::GovernorTypes eGovernor) {
    /* XP2 assembly
    0x242bd00: push   rax
    0x242bd01: mov    DWORD PTR [rsp+0x4],esi
    0x242bd05: add    rdi,0x150
    0x242bd0c: lea    rsi,[rsp+0x4]
    0x242bd11: call   1e86560 <void CopyAssignment<GameCore::GovernorTypes, FAutoVariable<GameCore::GovernorTypes, GameCore::Player::Governors> >(FAutoVariable<GameCore::GovernorTypes, GameCore::Player::Governors>&, GameCore::GovernorTypes const&)@plt>
    0x242bd16: pop    rax
    0x242bd17: ret
    */
    throw "TODO: reconstruct 0x242bd00";
}
// XP2 pending 0x242bd30
void c6::governors::Governors::ChangeDiplomaticFavor(int iDelta) {
    /* XP2 assembly
    0x242bd30: push   rax
    0x242bd31: add    esi,DWORD PTR [rdi+0x178]
    0x242bd37: add    rdi,0x168
    0x242bd3e: mov    DWORD PTR [rsp+0x4],esi
    0x242bd42: lea    rsi,[rsp+0x4]
    0x242bd47: call   1e97fd0 <FAutoVariable<int, GameCore::Player::Governors>::operator=(int&&)@plt>
    0x242bd4c: pop    rax
    0x242bd4d: ret
    */
    throw "TODO: reconstruct 0x242bd30";
}
// XP2 pending 0x2b0ae20
void c6::governors::Governors::HandleLogging(String::Basic sEventType, GameCore::Governor::Instance * pkGovernor, GameCore::City::Instance * pkCity) {
    /* XP2 assembly
    0x2b0ae20: push   rbp
    0x2b0ae21: push   r15
    0x2b0ae23: push   r14
    0x2b0ae25: push   r13
    0x2b0ae27: push   r12
    0x2b0ae29: push   rbx
    0x2b0ae2a: sub    rsp,0x28
    0x2b0ae2e: mov    rbp,rcx
    0x2b0ae31: mov    r14,rdx
    0x2b0ae34: mov    r13,rsi
    0x2b0ae37: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2b0ae3c: mov    rcx,QWORD PTR [rax]
    0x2b0ae3f: mov    esi,0x6599adae
    0x2b0ae44: mov    rdi,rax
    0x2b0ae47: call   QWORD PTR [rcx+0x48]
    0x2b0ae4a: mov    rbx,rax
    0x2b0ae4d: test   rbx,rbx
    0x2b0ae50: je     2b0af12
    0x2b0ae56: mov    rax,QWORD PTR [rbx]
    0x2b0ae59: mov    rdi,rbx
    0x2b0ae5c: call   QWORD PTR [rax+0x38]
    0x2b0ae5f: test   al,al
    0x2b0ae61: je     2b0af12
    0x2b0ae67: test   rbp,rbp
    0x2b0ae6a: je     2b0ae78
    0x2b0ae6c: mov    rax,QWORD PTR [rbp+0x0]
    0x2b0ae70: mov    rdi,rbp
    0x2b0ae73: call   QWORD PTR [rax+0x30]
    0x2b0ae76: jmp    2b0ae7f
    0x2b0ae78: lea    rax,[rip+0x456817]        # 2f61696 <RecycledIDContainerVersion_Current+0x336>
    0x2b0ae7f: mov    QWORD PTR [rsp+0x10],rax
    0x2b0ae84: mov    rax,QWORD PTR [rbx]
    0x2b0ae87: mov    rax,QWORD PTR [rax+0x10]
    0x2b0ae8b: mov    QWORD PTR [rsp+0x20],rax
    0x2b0ae90: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2b0ae95: mov    rdi,rax
    0x2b0ae98: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2b0ae9d: mov    r12d,eax
    0x2b0aea0: mov    rdi,r13
    0x2b0aea3: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2b0aea8: mov    r13,rax
    0x2b0aeab: lea    rbp,[rsp+0x18]
    0x2b0aeb0: mov    rdi,rbp
    0x2b0aeb3: mov    rsi,r14
    0x2b0aeb6: call   1f3e150 <GameCore::Governor::Instance::GetName() const@plt>
    0x2b0aebb: mov    rdi,rbp
    0x2b0aebe: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2b0aec3: mov    r15,rax
    0x2b0aec6: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2b0aecb: mov    rbp,rax
    0x2b0aece: mov    rdi,r14
    0x2b0aed1: call   1e1e550 <GameCore::Governor::Instance::GetOwner() const@plt>
    0x2b0aed6: mov    rdi,rbp
    0x2b0aed9: mov    esi,eax
    0x2b0aedb: call   1ee6e10 <GameCore::Player::Manager::GetCivilizationName(GameCore::PlayerTypes) const@plt>
    0x2b0aee0: mov    rbp,rax
    0x2b0aee3: mov    rax,QWORD PTR [rsp+0x10]
    0x2b0aee8: mov    QWORD PTR [rsp],rax
    0x2b0aeec: lea    rsi,[rip+0x2f1d88]        # 2dfcc7b <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x4ab>
    0x2b0aef3: xor    eax,eax
    0x2b0aef5: mov    rdi,rbx
    0x2b0aef8: mov    edx,r12d
    0x2b0aefb: mov    rcx,r13
    0x2b0aefe: mov    r8,r15
    0x2b0af01: mov    r9,rbp
    0x2b0af04: call   QWORD PTR [rsp+0x20]
    0x2b0af08: lea    rdi,[rsp+0x18]
    0x2b0af0d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2b0af12: add    rsp,0x28
    0x2b0af16: pop    rbx
    0x2b0af17: pop    r12
    0x2b0af19: pop    r13
    0x2b0af1b: pop    r14
    0x2b0af1d: pop    r15
    0x2b0af1f: pop    rbp
    0x2b0af20: ret
    0x2b0af21: mov    rbx,rax
    0x2b0af24: lea    rdi,[rsp+0x18]
    0x2b0af29: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2b0af2e: mov    rdi,rbx
    0x2b0af31: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2b0ae20";
}
// XP2 pending 0x2b0ccb0
AutoVariableString c6::governors::Governors::toString() const {
    /* XP2 assembly
    0x2b0ccb0: push   rbx
    0x2b0ccb1: mov    rbx,rdi
    0x2b0ccb4: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2b0ccb9: mov    rax,rbx
    0x2b0ccbc: pop    rbx
    0x2b0ccbd: ret
    */
    throw "TODO: reconstruct 0x2b0ccb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCanFaithPurchaseDistricts
// XP2 pending 0x2437550
c6::governors::AdjustCanFaithPurchaseDistricts::~AdjustCanFaithPurchaseDistricts() {
    /* XP2 assembly
    0x2437550: push   rbx
    0x2437551: mov    rbx,rdi
    0x2437554: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437559: mov    rdi,rbx
    0x243755c: pop    rbx
    0x243755d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437550";
}
// XP2 pending 0x25e84a0
c6::governors::AdjustCanFaithPurchaseDistricts::AdjustCanFaithPurchaseDistricts() {
    /* XP2 assembly
    0x25e84a0: push   rbx
    0x25e84a1: mov    rbx,rdi
    0x25e84a4: call   1f7ee20 <GameEffects::Effects::GovernorEffect::GovernorEffect()@plt>
    0x25e84a9: mov    rax,QWORD PTR [rip+0x15248e8]        # 3b0cd98 <vtable for GameEffects::Effects::AdjustCanFaithPurchaseDistricts+0xb46d0>
    0x25e84b0: add    rax,0x10
    0x25e84b4: mov    QWORD PTR [rbx],rax
    0x25e84b7: pop    rbx
    0x25e84b8: ret
    */
    throw "TODO: reconstruct 0x25e84a0";
}
// XP2 pending 0x23ce440
const char * c6::governors::AdjustCanFaithPurchaseDistricts::GetTypeName() {
    /* XP2 assembly
    0x23ce440: lea    rax,[rip+0xad3dbc]        # 2ea2203 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcad3>
    0x23ce447: ret
    */
    throw "TODO: reconstruct 0x23ce440";
}
// XP2 pending 0x23ce450
void c6::governors::AdjustCanFaithPurchaseDistricts::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23ce450: ret
    */
    throw "TODO: reconstruct 0x23ce450";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustChangeResourcePowerProvidedGovernor
// XP2 pending 0x2437570
c6::governors::AdjustChangeResourcePowerProvidedGovernor::~AdjustChangeResourcePowerProvidedGovernor() {
    /* XP2 assembly
    0x2437570: push   rbx
    0x2437571: mov    rbx,rdi
    0x2437574: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437579: mov    rdi,rbx
    0x243757c: pop    rbx
    0x243757d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437570";
}
// XP2 pending 0x25e8a00
c6::governors::AdjustChangeResourcePowerProvidedGovernor::AdjustChangeResourcePowerProvidedGovernor() {
    /* XP2 assembly
    0x25e8a00: push   rbx
    0x25e8a01: mov    rbx,rdi
    0x25e8a04: call   1f7ee20 <GameEffects::Effects::GovernorEffect::GovernorEffect()@plt>
    0x25e8a09: mov    rax,QWORD PTR [rip+0x152c8f0]        # 3b15300 <vtable for GameEffects::Effects::AdjustChangeResourcePowerProvidedGovernor+0xbcb98>
    0x25e8a10: add    rax,0x10
    0x25e8a14: mov    QWORD PTR [rbx],rax
    0x25e8a17: pop    rbx
    0x25e8a18: ret
    */
    throw "TODO: reconstruct 0x25e8a00";
}
// XP2 pending 0x23ce520
const char * c6::governors::AdjustChangeResourcePowerProvidedGovernor::GetTypeName() {
    /* XP2 assembly
    0x23ce520: lea    rax,[rip+0xa44949]        # 2e12e70 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x13c0>
    0x23ce527: ret
    */
    throw "TODO: reconstruct 0x23ce520";
}
// XP2 pending 0x23ce530
void c6::governors::AdjustChangeResourcePowerProvidedGovernor::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23ce530: ret
    */
    throw "TODO: reconstruct 0x23ce530";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityAmenitiesFromGovernors
// XP2 pending 0x2435a10
c6::governors::AdjustCityAmenitiesFromGovernors::~AdjustCityAmenitiesFromGovernors() {
    /* XP2 assembly
    0x2435a10: push   rbx
    0x2435a11: mov    rbx,rdi
    0x2435a14: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435a19: mov    rdi,rbx
    0x2435a1c: pop    rbx
    0x2435a1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435a10";
}
// XP2 pending 0x2578210
c6::governors::AdjustCityAmenitiesFromGovernors::AdjustCityAmenitiesFromGovernors() {
    /* XP2 assembly
    0x2578210: push   rbx
    0x2578211: mov    rbx,rdi
    0x2578214: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2578219: mov    rax,QWORD PTR [rip+0x15a1200]        # 3b19420 <vtable for GameEffects::Effects::AdjustCityAmenitiesFromGovernors+0xc8da8>
    0x2578220: add    rax,0x10
    0x2578224: mov    QWORD PTR [rbx],rax
    0x2578227: pop    rbx
    0x2578228: ret
    */
    throw "TODO: reconstruct 0x2578210";
}
// XP2 pending 0x23a29a0
const char * c6::governors::AdjustCityAmenitiesFromGovernors::GetTypeName() {
    /* XP2 assembly
    0x23a29a0: lea    rax,[rip+0xa6f3cd]        # 2e11d74 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2c4>
    0x23a29a7: ret
    */
    throw "TODO: reconstruct 0x23a29a0";
}
// XP2 pending 0x23a29b0
void c6::governors::AdjustCityAmenitiesFromGovernors::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a29b0: ret
    */
    throw "TODO: reconstruct 0x23a29b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityCanPurchaseDistricts
// XP2 pending 0x2435a50
c6::governors::AdjustCityCanPurchaseDistricts::~AdjustCityCanPurchaseDistricts() {
    /* XP2 assembly
    0x2435a50: push   rbx
    0x2435a51: mov    rbx,rdi
    0x2435a54: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435a59: mov    rdi,rbx
    0x2435a5c: pop    rbx
    0x2435a5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435a50";
}
// XP2 pending 0x2578cd0
c6::governors::AdjustCityCanPurchaseDistricts::AdjustCityCanPurchaseDistricts() {
    /* XP2 assembly
    0x2578cd0: push   rbx
    0x2578cd1: mov    rbx,rdi
    0x2578cd4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2578cd9: mov    rax,QWORD PTR [rip+0x15a1ba8]        # 3b1a888 <vtable for GameEffects::Effects::AdjustCityCanPurchaseDistricts+0xca0d0>
    0x2578ce0: add    rax,0x10
    0x2578ce4: mov    QWORD PTR [rbx],rax
    0x2578ce7: pop    rbx
    0x2578ce8: ret
    */
    throw "TODO: reconstruct 0x2578cd0";
}
// XP2 pending 0x23a2ba0
const char * c6::governors::AdjustCityCanPurchaseDistricts::GetTypeName() {
    /* XP2 assembly
    0x23a2ba0: lea    rax,[rip+0xafb2a2]        # 2e9de49 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8719>
    0x23a2ba7: ret
    */
    throw "TODO: reconstruct 0x23a2ba0";
}
// XP2 pending 0x23a2bb0
void c6::governors::AdjustCityCanPurchaseDistricts::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a2bb0: ret
    */
    throw "TODO: reconstruct 0x23a2bb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityYieldModifier
// XP2 pending 0x24316b0
c6::governors::AdjustCityYieldModifier::~AdjustCityYieldModifier() {
    /* XP2 assembly
    0x24316b0: push   rbx
    0x24316b1: mov    rbx,rdi
    0x24316b4: mov    rax,QWORD PTR [rip+0x16ee595]        # 3b1fc50 <vtable for GameEffects::Effects::AdjustCityYieldModifier+0xe3c58>
    0x24316bb: add    rax,0x10
    0x24316bf: mov    QWORD PTR [rbx],rax
    0x24316c2: lea    rdi,[rbx+0x20]
    0x24316c6: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x24316cb: lea    rdi,[rbx+0x8]
    0x24316cf: call   1fb8918 <Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x24316d4: mov    rdi,rbx
    0x24316d7: pop    rbx
    0x24316d8: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x24316b0";
}
// XP2 pending 0x24316e0
c6::governors::AdjustCityYieldModifier::~AdjustCityYieldModifier() {
    /* XP2 assembly
    0x24316e0: push   rbx
    0x24316e1: mov    rbx,rdi
    0x24316e4: call   1fb2220 <GameEffects::Effects::AdjustCityYieldModifier::~AdjustCityYieldModifier()@plt>
    0x24316e9: mov    rdi,rbx
    0x24316ec: pop    rbx
    0x24316ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24316e0";
}
// XP2 pending 0x247dc90
c6::governors::AdjustCityYieldModifier::AdjustCityYieldModifier() {
    /* XP2 assembly
    0x247dc90: push   r15
    0x247dc92: push   r14
    0x247dc94: push   rbx
    0x247dc95: mov    rbx,rdi
    0x247dc98: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x247dc9d: mov    rax,QWORD PTR [rip+0x16a1fac]        # 3b1fc50 <vtable for GameEffects::Effects::AdjustCityYieldModifier+0xe3c58>
    0x247dca4: add    rax,0x10
    0x247dca8: mov    QWORD PTR [rbx],rax
    0x247dcab: lea    r14,[rbx+0x8]
    0x247dcaf: mov    rdi,r14
    0x247dcb2: call   1e41870 <Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x247dcb7: lea    rdi,[rbx+0x20]
    0x247dcbb: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x247dcc0: pop    rbx
    0x247dcc1: pop    r14
    0x247dcc3: pop    r15
    0x247dcc5: ret
    0x247dcc6: mov    r15,rax
    0x247dcc9: mov    rdi,r14
    0x247dccc: call   1fb8918 <Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x247dcd1: jmp    247dcd6
    0x247dcd3: mov    r15,rax
    0x247dcd6: mov    rdi,rbx
    0x247dcd9: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x247dcde: mov    rdi,r15
    0x247dce1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x247dc90";
}
// XP2 pending 0x23491d0
const char * c6::governors::AdjustCityYieldModifier::GetTypeName() {
    /* XP2 assembly
    0x23491d0: lea    rax,[rip+0xac907a]        # 2e12251 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x7a1>
    0x23491d7: ret
    */
    throw "TODO: reconstruct 0x23491d0";
}
// XP2 pending 0x23491e0
void c6::governors::AdjustCityYieldModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23491e0: ret
    */
    throw "TODO: reconstruct 0x23491e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityYieldModifierPerGovernorTitle
// XP2 pending 0x2435cb0
c6::governors::AdjustCityYieldModifierPerGovernorTitle::~AdjustCityYieldModifierPerGovernorTitle() {
    /* XP2 assembly
    0x2435cb0: push   rbx
    0x2435cb1: mov    rbx,rdi
    0x2435cb4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435cb9: mov    rdi,rbx
    0x2435cbc: pop    rbx
    0x2435cbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435cb0";
}
// XP2 pending 0x257f360
c6::governors::AdjustCityYieldModifierPerGovernorTitle::AdjustCityYieldModifierPerGovernorTitle() {
    /* XP2 assembly
    0x257f360: push   rbx
    0x257f361: mov    rbx,rdi
    0x257f364: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x257f369: mov    rax,QWORD PTR [rip+0x15a13b0]        # 3b20720 <vtable for GameEffects::Effects::AdjustCityYieldModifierPerGovernorTitle+0xcf398>
    0x257f370: add    rax,0x10
    0x257f374: mov    QWORD PTR [rbx],rax
    0x257f377: add    rbx,0xc
    0x257f37b: mov    rdi,rbx
    0x257f37e: pop    rbx
    0x257f37f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x257f360";
}
// XP2 pending 0x23a3ec0
const char * c6::governors::AdjustCityYieldModifierPerGovernorTitle::GetTypeName() {
    /* XP2 assembly
    0x23a3ec0: lea    rax,[rip+0xafa174]        # 2e9e03b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x890b>
    0x23a3ec7: ret
    */
    throw "TODO: reconstruct 0x23a3ec0";
}
// XP2 pending 0x23a3ed0
void c6::governors::AdjustCityYieldModifierPerGovernorTitle::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a3ed0: ret
    */
    throw "TODO: reconstruct 0x23a3ed0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustExtraHealGovernor
// XP2 pending 0x24378f0
c6::governors::AdjustExtraHealGovernor::~AdjustExtraHealGovernor() {
    /* XP2 assembly
    0x24378f0: push   rbx
    0x24378f1: mov    rbx,rdi
    0x24378f4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24378f9: mov    rdi,rbx
    0x24378fc: pop    rbx
    0x24378fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24378f0";
}
// XP2 pending 0x25f2040
c6::governors::AdjustExtraHealGovernor::AdjustExtraHealGovernor() {
    /* XP2 assembly
    0x25f2040: push   rbx
    0x25f2041: mov    rbx,rdi
    0x25f2044: call   1f7ee20 <GameEffects::Effects::GovernorEffect::GovernorEffect()@plt>
    0x25f2049: mov    rax,QWORD PTR [rip+0x152adb8]        # 3b1ce08 <vtable for GameEffects::Effects::AdjustExtraHealGovernor+0xc3540>
    0x25f2050: add    rax,0x10
    0x25f2054: mov    QWORD PTR [rbx],rax
    0x25f2057: pop    rbx
    0x25f2058: ret
    */
    throw "TODO: reconstruct 0x25f2040";
}
// XP2 pending 0x23d02e0
const char * c6::governors::AdjustExtraHealGovernor::GetTypeName() {
    /* XP2 assembly
    0x23d02e0: lea    rax,[rip+0xad23a1]        # 2ea2688 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcf58>
    0x23d02e7: ret
    */
    throw "TODO: reconstruct 0x23d02e0";
}
// XP2 pending 0x23d02f0
void c6::governors::AdjustExtraHealGovernor::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d02f0: ret
    */
    throw "TODO: reconstruct 0x23d02f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustFeatureNoImprovementAppealGovernor
// XP2 pending 0x2437910
c6::governors::AdjustFeatureNoImprovementAppealGovernor::~AdjustFeatureNoImprovementAppealGovernor() {
    /* XP2 assembly
    0x2437910: push   rbx
    0x2437911: mov    rbx,rdi
    0x2437914: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437919: mov    rdi,rbx
    0x243791c: pop    rbx
    0x243791d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437910";
}
// XP2 pending 0x25f25a0
c6::governors::AdjustFeatureNoImprovementAppealGovernor::AdjustFeatureNoImprovementAppealGovernor() {
    /* XP2 assembly
    0x25f25a0: push   rbx
    0x25f25a1: mov    rbx,rdi
    0x25f25a4: call   1f7ee20 <GameEffects::Effects::GovernorEffect::GovernorEffect()@plt>
    0x25f25a9: mov    rax,QWORD PTR [rip+0x152d568]        # 3b1fb18 <vtable for GameEffects::Effects::AdjustFeatureNoImprovementAppealGovernor+0xc61b0>
    0x25f25b0: add    rax,0x10
    0x25f25b4: mov    QWORD PTR [rbx],rax
    0x25f25b7: pop    rbx
    0x25f25b8: ret
    */
    throw "TODO: reconstruct 0x25f25a0";
}
// XP2 pending 0x23d03c0
const char * c6::governors::AdjustFeatureNoImprovementAppealGovernor::GetTypeName() {
    /* XP2 assembly
    0x23d03c0: lea    rax,[rip+0xad22e3]        # 2ea26aa <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcf7a>
    0x23d03c7: ret
    */
    throw "TODO: reconstruct 0x23d03c0";
}
// XP2 pending 0x23d03d0
void c6::governors::AdjustFeatureNoImprovementAppealGovernor::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d03d0: ret
    */
    throw "TODO: reconstruct 0x23d03d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGovernorAlliancePoints
// XP2 pending 0x24379e0
c6::governors::AdjustGovernorAlliancePoints::~AdjustGovernorAlliancePoints() {
    /* XP2 assembly
    0x24379e0: push   rbx
    0x24379e1: mov    rbx,rdi
    0x24379e4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24379e9: mov    rdi,rbx
    0x24379ec: pop    rbx
    0x24379ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24379e0";
}
// XP2 pending 0x25f42f0
c6::governors::AdjustGovernorAlliancePoints::AdjustGovernorAlliancePoints() {
    /* XP2 assembly
    0x25f42f0: push   rbx
    0x25f42f1: mov    rbx,rdi
    0x25f42f4: call   1f7ee20 <GameEffects::Effects::GovernorEffect::GovernorEffect()@plt>
    0x25f42f9: mov    rax,QWORD PTR [rip+0x1527590]        # 3b1b890 <vtable for GameEffects::Effects::AdjustGovernorAlliancePoints+0xc1c08>
    0x25f4300: add    rax,0x10
    0x25f4304: mov    QWORD PTR [rbx],rax
    0x25f4307: pop    rbx
    0x25f4308: ret
    */
    throw "TODO: reconstruct 0x25f42f0";
}
// XP2 pending 0x23d0d70
const char * c6::governors::AdjustGovernorAlliancePoints::GetTypeName() {
    /* XP2 assembly
    0x23d0d70: lea    rax,[rip+0xad1beb]        # 2ea2962 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd232>
    0x23d0d77: ret
    */
    throw "TODO: reconstruct 0x23d0d70";
}
// XP2 pending 0x23d0d80
void c6::governors::AdjustGovernorAlliancePoints::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d0d80: ret
    */
    throw "TODO: reconstruct 0x23d0d80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGovernorGrievenceScore
// XP2 pending 0x2437a00
c6::governors::AdjustGovernorGrievenceScore::~AdjustGovernorGrievenceScore() {
    /* XP2 assembly
    0x2437a00: push   rbx
    0x2437a01: mov    rbx,rdi
    0x2437a04: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437a09: mov    rdi,rbx
    0x2437a0c: pop    rbx
    0x2437a0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437a00";
}
// XP2 pending 0x25f4850
c6::governors::AdjustGovernorGrievenceScore::AdjustGovernorGrievenceScore() {
    /* XP2 assembly
    0x25f4850: push   rbx
    0x25f4851: mov    rbx,rdi
    0x25f4854: call   1f7ee20 <GameEffects::Effects::GovernorEffect::GovernorEffect()@plt>
    0x25f4859: mov    rax,QWORD PTR [rip+0x15190d0]        # 3b0d930 <vtable for GameEffects::Effects::AdjustGovernorGrievenceScore+0xb3c08>
    0x25f4860: add    rax,0x10
    0x25f4864: mov    QWORD PTR [rbx],rax
    0x25f4867: pop    rbx
    0x25f4868: ret
    */
    throw "TODO: reconstruct 0x25f4850";
}
// XP2 pending 0x23d0e50
const char * c6::governors::AdjustGovernorGrievenceScore::GetTypeName() {
    /* XP2 assembly
    0x23d0e50: lea    rax,[rip+0xad1b32]        # 2ea2989 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd259>
    0x23d0e57: ret
    */
    throw "TODO: reconstruct 0x23d0e50";
}
// XP2 pending 0x23d0e60
void c6::governors::AdjustGovernorGrievenceScore::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d0e60: ret
    */
    throw "TODO: reconstruct 0x23d0e60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGovernorIdentityPressure
// XP2 pending 0x2435e90
c6::governors::AdjustGovernorIdentityPressure::~AdjustGovernorIdentityPressure() {
    /* XP2 assembly
    0x2435e90: push   rbx
    0x2435e91: mov    rbx,rdi
    0x2435e94: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435e99: mov    rdi,rbx
    0x2435e9c: pop    rbx
    0x2435e9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435e90";
}
// XP2 pending 0x25834d0
c6::governors::AdjustGovernorIdentityPressure::AdjustGovernorIdentityPressure() {
    /* XP2 assembly
    0x25834d0: push   rbx
    0x25834d1: mov    rbx,rdi
    0x25834d4: call   1f7ee20 <GameEffects::Effects::GovernorEffect::GovernorEffect()@plt>
    0x25834d9: mov    rax,QWORD PTR [rip+0x158aae8]        # 3b0dfc8 <vtable for GameEffects::Effects::AdjustGovernorIdentityPressure+0xbc4d0>
    0x25834e0: add    rax,0x10
    0x25834e4: mov    QWORD PTR [rbx],rax
    0x25834e7: pop    rbx
    0x25834e8: ret
    */
    throw "TODO: reconstruct 0x25834d0";
}
// XP2 pending 0x23a5120
const char * c6::governors::AdjustGovernorIdentityPressure::GetTypeName() {
    /* XP2 assembly
    0x23a5120: lea    rax,[rip+0xaf909f]        # 2e9e1c6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8a96>
    0x23a5127: ret
    */
    throw "TODO: reconstruct 0x23a5120";
}
// XP2 pending 0x23a5130
void c6::governors::AdjustGovernorIdentityPressure::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a5130: push   r15
    0x23a5132: push   r14
    0x23a5134: push   r12
    0x23a5136: push   rbx
    0x23a5137: push   rax
    0x23a5138: mov    rbx,rdi
    0x23a513b: lea    rsi,[rip+0xaf90ad]        # 2e9e1ef <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8abf>
    0x23a5142: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x23a5147: mov    rdi,rbx
    0x23a514a: call   1fb6dc0 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IGovernorInterface>()@plt>
    0x23a514f: lea    rsi,[rip+0xaf90b8]        # 2e9e20e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8ade>
    0x23a5156: mov    rdi,rbx
    0x23a5159: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x23a515e: lea    rsi,[rip+0xaf3a51]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x23a5165: mov    rdi,rbx
    0x23a5168: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23a516d: lea    rsi,[rip+0xaf9101]        # 2e9e275 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8b45>
    0x23a5174: mov    rdi,rax
    0x23a5177: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23a517c: lea    rsi,[rip+0xbdb369]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x23a5183: mov    rdi,rax
    0x23a5186: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23a518b: xor    esi,esi
    0x23a518d: mov    rdi,rax
    0x23a5190: call   1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    0x23a5195: lea    rsi,[rip+0xaf910e]        # 2e9e2aa <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8b7a>
    0x23a519c: mov    rdi,rbx
    0x23a519f: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23a51a4: lea    rsi,[rip+0xaf910e]        # 2e9e2b9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8b89>
    0x23a51ab: mov    rdi,rax
    0x23a51ae: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23a51b3: lea    r14,[rip+0xaf2e29]        # 2e97fe3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x28b3>
    0x23a51ba: mov    rdi,rax
    0x23a51bd: mov    rsi,r14
    0x23a51c0: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23a51c5: lea    r15,[rip+0xaf3f24]        # 2e990f0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x39c0>
    0x23a51cc: mov    rdi,rax
    0x23a51cf: mov    rsi,r15
    0x23a51d2: call   1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    0x23a51d7: lea    r12,[rip+0xaf9132]        # 2e9e310 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8be0>
    0x23a51de: mov    rdi,rbx
    0x23a51e1: mov    rsi,r12
    0x23a51e4: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23a51e9: lea    rsi,[rip+0xaf912e]        # 2e9e31e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8bee>
    0x23a51f0: mov    rdi,rax
    0x23a51f3: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23a51f8: mov    rdi,rax
    0x23a51fb: mov    rsi,r14
    0x23a51fe: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23a5203: mov    rdi,rax
    0x23a5206: mov    rsi,r15
    0x23a5209: call   1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    0x23a520e: mov    rdi,rbx
    0x23a5211: mov    rsi,r12
    0x23a5214: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23a5219: lea    rsi,[rip+0xaf9154]        # 2e9e374 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8c44>
    0x23a5220: mov    rdi,rax
    0x23a5223: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23a5228: mov    rdi,rax
    0x23a522b: mov    rsi,r14
    0x23a522e: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23a5233: mov    rdi,rax
    0x23a5236: mov    rsi,r15
    0x23a5239: add    rsp,0x8
    0x23a523d: pop    rbx
    0x23a523e: pop    r12
    0x23a5240: pop    r14
    0x23a5242: pop    r15
    0x23a5244: jmp    1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    */
    throw "TODO: reconstruct 0x23a5130";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustIgnoreIdentityPressure
// XP2 pending 0x2437b00
c6::governors::AdjustIgnoreIdentityPressure::~AdjustIgnoreIdentityPressure() {
    /* XP2 assembly
    0x2437b00: push   rbx
    0x2437b01: mov    rbx,rdi
    0x2437b04: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437b09: mov    rdi,rbx
    0x2437b0c: pop    rbx
    0x2437b0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437b00";
}
// XP2 pending 0x25f73d0
c6::governors::AdjustIgnoreIdentityPressure::AdjustIgnoreIdentityPressure() {
    /* XP2 assembly
    0x25f73d0: push   rbx
    0x25f73d1: mov    rbx,rdi
    0x25f73d4: call   1f7ee20 <GameEffects::Effects::GovernorEffect::GovernorEffect()@plt>
    0x25f73d9: mov    rax,QWORD PTR [rip+0x15260e8]        # 3b1d4c8 <vtable for GameEffects::Effects::AdjustIgnoreIdentityPressure+0xc32a0>
    0x25f73e0: add    rax,0x10
    0x25f73e4: mov    QWORD PTR [rbx],rax
    0x25f73e7: pop    rbx
    0x25f73e8: ret
    */
    throw "TODO: reconstruct 0x25f73d0";
}
// XP2 pending 0x23d1af0
const char * c6::governors::AdjustIgnoreIdentityPressure::GetTypeName() {
    /* XP2 assembly
    0x23d1af0: lea    rax,[rip+0xad1183]        # 2ea2c7a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd54a>
    0x23d1af7: ret
    */
    throw "TODO: reconstruct 0x23d1af0";
}
// XP2 pending 0x23d1b00
void c6::governors::AdjustIgnoreIdentityPressure::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d1b00: ret
    */
    throw "TODO: reconstruct 0x23d1b00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerGovernorPoints
// XP2 pending 0x2436290
c6::governors::AdjustPlayerGovernorPoints::~AdjustPlayerGovernorPoints() {
    /* XP2 assembly
    0x2436290: push   rbx
    0x2436291: mov    rbx,rdi
    0x2436294: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436299: mov    rdi,rbx
    0x243629c: pop    rbx
    0x243629d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2436290";
}
// XP2 pending 0x258e110
c6::governors::AdjustPlayerGovernorPoints::AdjustPlayerGovernorPoints() {
    /* XP2 assembly
    0x258e110: push   rbx
    0x258e111: mov    rbx,rdi
    0x258e114: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x258e119: mov    rax,QWORD PTR [rip+0x158a3f8]        # 3b18518 <vtable for GameEffects::Effects::AdjustPlayerGovernorPoints+0xc5600>
    0x258e120: add    rax,0x10
    0x258e124: mov    QWORD PTR [rbx],rax
    0x258e127: pop    rbx
    0x258e128: ret
    */
    throw "TODO: reconstruct 0x258e110";
}
// XP2 pending 0x23a76c0
const char * c6::governors::AdjustPlayerGovernorPoints::GetTypeName() {
    /* XP2 assembly
    0x23a76c0: lea    rax,[rip+0xa6b304]        # 2e129cb <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xf1b>
    0x23a76c7: ret
    */
    throw "TODO: reconstruct 0x23a76c0";
}
// XP2 pending 0x23a76d0
void c6::governors::AdjustPlayerGovernorPoints::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a76d0: ret
    */
    throw "TODO: reconstruct 0x23a76d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPreventStructuralDamage
// XP2 pending 0x24381e0
c6::governors::AdjustPreventStructuralDamage::~AdjustPreventStructuralDamage() {
    /* XP2 assembly
    0x24381e0: push   rbx
    0x24381e1: mov    rbx,rdi
    0x24381e4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24381e9: mov    rdi,rbx
    0x24381ec: pop    rbx
    0x24381ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24381e0";
}
// XP2 pending 0x2609760
c6::governors::AdjustPreventStructuralDamage::AdjustPreventStructuralDamage() {
    /* XP2 assembly
    0x2609760: push   rbx
    0x2609761: mov    rbx,rdi
    0x2609764: call   1f7ee20 <GameEffects::Effects::GovernorEffect::GovernorEffect()@plt>
    0x2609769: mov    rax,QWORD PTR [rip+0x1507f48]        # 3b116b8 <vtable for GameEffects::Effects::AdjustPreventStructuralDamage+0xb52b0>
    0x2609770: add    rax,0x10
    0x2609774: mov    QWORD PTR [rbx],rax
    0x2609777: pop    rbx
    0x2609778: ret
    */
    throw "TODO: reconstruct 0x2609760";
}
// XP2 pending 0x23d61d0
const char * c6::governors::AdjustPreventStructuralDamage::GetTypeName() {
    /* XP2 assembly
    0x23d61d0: lea    rax,[rip+0xacd62a]        # 2ea3801 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe0d1>
    0x23d61d7: ret
    */
    throw "TODO: reconstruct 0x23d61d0";
}
// XP2 pending 0x23d61e0
void c6::governors::AdjustPreventStructuralDamage::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d61e0: ret
    */
    throw "TODO: reconstruct 0x23d61e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport
// XP2 pending 0x2436c80
c6::governors::GovernorAdjustCityCopyLuxuriesForImport::~GovernorAdjustCityCopyLuxuriesForImport() {
    /* XP2 assembly
    0x2436c80: push   rbx
    0x2436c81: mov    rbx,rdi
    0x2436c84: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436c89: mov    rdi,rbx
    0x2436c8c: pop    rbx
    0x2436c8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2436c80";
}
// XP2 pending 0x259f430
c6::governors::GovernorAdjustCityCopyLuxuriesForImport::GovernorAdjustCityCopyLuxuriesForImport() {
    /* XP2 assembly
    0x259f430: push   rbx
    0x259f431: mov    rbx,rdi
    0x259f434: call   1f7ee20 <GameEffects::Effects::GovernorEffect::GovernorEffect()@plt>
    0x259f439: mov    rax,QWORD PTR [rip+0x156fa40]        # 3b0ee80 <vtable for GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport+0xb9ec8>
    0x259f440: add    rax,0x10
    0x259f444: mov    QWORD PTR [rbx],rax
    0x259f447: pop    rbx
    0x259f448: ret
    */
    throw "TODO: reconstruct 0x259f430";
}
// XP2 pending 0x23ad9d0
const char * c6::governors::GovernorAdjustCityCopyLuxuriesForImport::GetTypeName() {
    /* XP2 assembly
    0x23ad9d0: lea    rax,[rip+0xa65e2a]        # 2e13801 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1d51>
    0x23ad9d7: ret
    */
    throw "TODO: reconstruct 0x23ad9d0";
}
// XP2 pending 0x23ad9e0
void c6::governors::GovernorAdjustCityCopyLuxuriesForImport::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23ad9e0: ret
    */
    throw "TODO: reconstruct 0x23ad9e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport
// XP2 pending 0x2438b40
c6::governors::GovernorAdjustCityCopyStrategicsForImport::~GovernorAdjustCityCopyStrategicsForImport() {
    /* XP2 assembly
    0x2438b40: push   rbx
    0x2438b41: mov    rbx,rdi
    0x2438b44: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438b49: mov    rdi,rbx
    0x2438b4c: pop    rbx
    0x2438b4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2438b40";
}
// XP2 pending 0x261e500
c6::governors::GovernorAdjustCityCopyStrategicsForImport::GovernorAdjustCityCopyStrategicsForImport() {
    /* XP2 assembly
    0x261e500: push   rbx
    0x261e501: mov    rbx,rdi
    0x261e504: call   1f7ee20 <GameEffects::Effects::GovernorEffect::GovernorEffect()@plt>
    0x261e509: mov    rax,QWORD PTR [rip+0x1500e50]        # 3b1f360 <vtable for GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport+0xc07c8>
    0x261e510: add    rax,0x10
    0x261e514: mov    QWORD PTR [rbx],rax
    0x261e517: pop    rbx
    0x261e518: ret
    */
    throw "TODO: reconstruct 0x261e500";
}
// XP2 pending 0x23dca40
const char * c6::governors::GovernorAdjustCityCopyStrategicsForImport::GetTypeName() {
    /* XP2 assembly
    0x23dca40: lea    rax,[rip+0xa36def]        # 2e13836 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1d86>
    0x23dca47: ret
    */
    throw "TODO: reconstruct 0x23dca40";
}
// XP2 pending 0x23dca50
void c6::governors::GovernorAdjustCityCopyStrategicsForImport::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23dca50: ret
    */
    throw "TODO: reconstruct 0x23dca50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GovernorAdjustCityTokensGranted
// XP2 pending 0x2436ca0
c6::governors::GovernorAdjustCityTokensGranted::~GovernorAdjustCityTokensGranted() {
    /* XP2 assembly
    0x2436ca0: push   rbx
    0x2436ca1: mov    rbx,rdi
    0x2436ca4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436ca9: mov    rdi,rbx
    0x2436cac: pop    rbx
    0x2436cad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2436ca0";
}
// XP2 pending 0x259f990
c6::governors::GovernorAdjustCityTokensGranted::GovernorAdjustCityTokensGranted() {
    /* XP2 assembly
    0x259f990: push   rbx
    0x259f991: mov    rbx,rdi
    0x259f994: call   1f7ee20 <GameEffects::Effects::GovernorEffect::GovernorEffect()@plt>
    0x259f999: mov    rax,QWORD PTR [rip+0x157c1d0]        # 3b1bb70 <vtable for GameEffects::Effects::GovernorAdjustCityTokensGranted+0xc6b18>
    0x259f9a0: add    rax,0x10
    0x259f9a4: mov    QWORD PTR [rbx],rax
    0x259f9a7: pop    rbx
    0x259f9a8: ret
    */
    throw "TODO: reconstruct 0x259f990";
}
// XP2 pending 0x23adae0
const char * c6::governors::GovernorAdjustCityTokensGranted::GetTypeName() {
    /* XP2 assembly
    0x23adae0: lea    rax,[rip+0xa65d86]        # 2e1386d <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1dbd>
    0x23adae7: ret
    */
    throw "TODO: reconstruct 0x23adae0";
}
// XP2 pending 0x23adaf0
void c6::governors::GovernorAdjustCityTokensGranted::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23adaf0: ret
    */
    throw "TODO: reconstruct 0x23adaf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier
// XP2 pending 0x2436cc0
c6::governors::GovernorAdjustCityTokensGrantedModifier::~GovernorAdjustCityTokensGrantedModifier() {
    /* XP2 assembly
    0x2436cc0: push   rbx
    0x2436cc1: mov    rbx,rdi
    0x2436cc4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436cc9: mov    rdi,rbx
    0x2436ccc: pop    rbx
    0x2436ccd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2436cc0";
}
// XP2 pending 0x259fef0
c6::governors::GovernorAdjustCityTokensGrantedModifier::GovernorAdjustCityTokensGrantedModifier() {
    /* XP2 assembly
    0x259fef0: push   rbx
    0x259fef1: mov    rbx,rdi
    0x259fef4: call   1f7ee20 <GameEffects::Effects::GovernorEffect::GovernorEffect()@plt>
    0x259fef9: mov    rax,QWORD PTR [rip+0x1577618]        # 3b17518 <vtable for GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier+0xc2420>
    0x259ff00: add    rax,0x10
    0x259ff04: mov    QWORD PTR [rbx],rax
    0x259ff07: pop    rbx
    0x259ff08: ret
    */
    throw "TODO: reconstruct 0x259fef0";
}
// XP2 pending 0x23adc80
const char * c6::governors::GovernorAdjustCityTokensGrantedModifier::GetTypeName() {
    /* XP2 assembly
    0x23adc80: lea    rax,[rip+0xa65c11]        # 2e13898 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1de8>
    0x23adc87: ret
    */
    throw "TODO: reconstruct 0x23adc80";
}
// XP2 pending 0x23adc90
void c6::governors::GovernorAdjustCityTokensGrantedModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23adc90: ret
    */
    throw "TODO: reconstruct 0x23adc90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GovernorAdjustIdentityPerTitle
// XP2 pending 0x2436ce0
c6::governors::GovernorAdjustIdentityPerTitle::~GovernorAdjustIdentityPerTitle() {
    /* XP2 assembly
    0x2436ce0: push   rbx
    0x2436ce1: mov    rbx,rdi
    0x2436ce4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436ce9: mov    rdi,rbx
    0x2436cec: pop    rbx
    0x2436ced: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2436ce0";
}
// XP2 pending 0x25a0450
c6::governors::GovernorAdjustIdentityPerTitle::GovernorAdjustIdentityPerTitle() {
    /* XP2 assembly
    0x25a0450: push   rbx
    0x25a0451: mov    rbx,rdi
    0x25a0454: call   1f7ee20 <GameEffects::Effects::GovernorEffect::GovernorEffect()@plt>
    0x25a0459: mov    rax,QWORD PTR [rip+0x157c228]        # 3b1c688 <vtable for GameEffects::Effects::GovernorAdjustIdentityPerTitle+0xc74f0>
    0x25a0460: add    rax,0x10
    0x25a0464: mov    QWORD PTR [rbx],rax
    0x25a0467: pop    rbx
    0x25a0468: ret
    */
    throw "TODO: reconstruct 0x25a0450";
}
// XP2 pending 0x23ade20
const char * c6::governors::GovernorAdjustIdentityPerTitle::GetTypeName() {
    /* XP2 assembly
    0x23ade20: lea    rax,[rip+0xaf1642]        # 2e9f469 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9d39>
    0x23ade27: ret
    */
    throw "TODO: reconstruct 0x23ade20";
}
// XP2 pending 0x23ade30
void c6::governors::GovernorAdjustIdentityPerTitle::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23ade30: ret
    */
    throw "TODO: reconstruct 0x23ade30";
}
#endif // XP2 scaffold
