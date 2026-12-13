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

// Linux XP2 RVA 0x20e9850
const Definition* Rules::At(std::uint32_t index) const {
    return index < governors.size() ? &governors[index] : nullptr;
}

// Linux XP2 RVA 0x20e9880
const Definition* Rules::FindGovernor(Hash type) const {
    if (type < governors.size()) return &governors[type];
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
    for (Int i = 0; i < static_cast<Int>(rules.governors.size()); ++i)
        if (HasGovernor(i)) ++owned;
    return owned < static_cast<Int>(rules.governors.size()) && owned <= rules.max_appointments;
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
    if (static_cast<Hash>(type) >= rules.governors.size()) return true;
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
    if (!CanAppointGovernor(type) || static_cast<Hash>(type) >= rules.governors.size()) return false;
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
    if (!CanPromote() || static_cast<Hash>(type) >= rules.governors.size()) return false;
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
    throw "TODO: reconstruct 0x2246bd0";
}
// XP2 pending 0x2249070
c6::governors::Rules::~DefinitionCollectionWithTypeIndex() {
    throw "TODO: reconstruct 0x2249070";
}
// XP2 pending 0x22a1240
void c6::governors::Rules::clear() {
    throw "TODO: reconstruct 0x22a1240";
}
// XP2 pending 0x22d4040
void c6::governors::Rules::reserve(uint32_t count) {
    throw "TODO: reconstruct 0x22d4040";
}
// XP2 pending 0x22d4080
void c6::governors::Rules::push_back(GameCore::Definition::Governor * value) {
    throw "TODO: reconstruct 0x22d4080";
}
// XP2 pending 0x2294f10
c6::governors::Rules::iterator c6::governors::Rules::begin() {
    throw "TODO: reconstruct 0x2294f10";
}
// XP2 pending 0x2104320
c6::governors::Rules::const_iterator c6::governors::Rules::begin() const {
    throw "TODO: reconstruct 0x2104320";
}
// XP2 pending 0x2294f20
c6::governors::Rules::iterator c6::governors::Rules::end() {
    throw "TODO: reconstruct 0x2294f20";
}
// XP2 pending 0x2104330
c6::governors::Rules::const_iterator c6::governors::Rules::end() const {
    throw "TODO: reconstruct 0x2104330";
}
// XP2 pending 0x2295660
const GameCore::Definition::Governor * c6::governors::Rules::AtRow(int32_t rowid) const {
    throw "TODO: reconstruct 0x2295660";
}
// XP2 pending 0x20e98f0
uint32_t c6::governors::Rules::size() const {
    throw "TODO: reconstruct 0x20e98f0";
}
// XP2 pending 0x20e9840
uint32_t c6::governors::Rules::GetCount() const {
    throw "TODO: reconstruct 0x20e9840";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Governor
// XP2 pending 0x2236850
c6::governors::Definition::Definition() {
    throw "TODO: reconstruct 0x2236850";
}
// XP2 pending 0x227c760
c6::governors::Definition::~Definition() {
    throw "TODO: reconstruct 0x227c760";
}
// XP2 pending 0x227c7d0
c6::governors::Definition::~Definition() {
    throw "TODO: reconstruct 0x227c7d0";
}
// XP2 pending 0x2294f30
int32 c6::governors::Definition::GetDatabaseRowId() const {
    throw "TODO: reconstruct 0x2294f30";
}
// XP2 pending 0x2236960
void c6::governors::Definition::SetDatabaseRowId(int32 rowId) {
    throw "TODO: reconstruct 0x2236960";
}
// XP2 pending 0x22d4070
void c6::governors::Definition::SetCollectionIndex(uint32 index) {
    throw "TODO: reconstruct 0x22d4070";
}
// XP2 pending 0x231c4d0
const char * c6::governors::Definition::GetTypeName() const {
    throw "TODO: reconstruct 0x231c4d0";
}
// XP2 pending 0x2236970
void c6::governors::Definition::SetIsAssignCityState(bool assignCityState) {
    throw "TODO: reconstruct 0x2236970";
}
// XP2 pending 0x21fb3e0
void c6::governors::Definition::SetDescription(const char * description) {
    throw "TODO: reconstruct 0x21fb3e0";
}
// XP2 pending 0x2104340
const char * c6::governors::Definition::GetGovernorType() const {
    throw "TODO: reconstruct 0x2104340";
}
// XP2 pending 0x21fb400
void c6::governors::Definition::SetGovernorType(const char * governorType) {
    throw "TODO: reconstruct 0x21fb400";
}
// XP2 pending 0x2236980
void c6::governors::Definition::SetIdentityPressure(int32 identityPressure) {
    throw "TODO: reconstruct 0x2236980";
}
// XP2 pending 0x21fb440
void c6::governors::Definition::SetImage(const char * image) {
    throw "TODO: reconstruct 0x21fb440";
}
// XP2 pending 0x295d3d0
const char * c6::governors::Definition::GetName() const {
    throw "TODO: reconstruct 0x295d3d0";
}
// XP2 pending 0x21fb460
void c6::governors::Definition::SetName(const char * name) {
    throw "TODO: reconstruct 0x21fb460";
}
// XP2 pending 0x21fb480
void c6::governors::Definition::SetShortTitle(const char * shortTitle) {
    throw "TODO: reconstruct 0x21fb480";
}
// XP2 pending 0x21fb4a0
void c6::governors::Definition::SetTitle(const char * title) {
    throw "TODO: reconstruct 0x21fb4a0";
}
// XP2 pending 0x21fb4c0
void c6::governors::Definition::SetTraitType(const char * traitType) {
    throw "TODO: reconstruct 0x21fb4c0";
}
// XP2 pending 0x2236990
void c6::governors::Definition::SetTransitionStrength(int32 transitionStrength) {
    throw "TODO: reconstruct 0x2236990";
}
// XP2 pending 0x2295210
void c6::governors::Definition::SetPromotionCollection(GameCore::Definition::GovernorPromotionReferenceCollection && promotionCollection) {
    throw "TODO: reconstruct 0x2295210";
}
// XP2 pending 0x2118eb0
const GameCore::Definition::SecretSocietyReferenceCollection & c6::governors::Definition::GetSecretSocietyCollection() const {
    throw "TODO: reconstruct 0x2118eb0";
}
// XP2 pending 0x2295590
void c6::governors::Definition::SetSecretSocietyCollection(GameCore::Definition::SecretSocietyReferenceCollection && secretSocietyCollection) {
    throw "TODO: reconstruct 0x2295590";
}
// XP2 pending 0x231c4a0
void c6::governors::Definition::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    throw "TODO: reconstruct 0x231c4a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GovernorCannotAssign
// XP2 pending 0x2236c00
c6::governors::GovernorCannotAssign::GovernorCannotAssign() {
    throw "TODO: reconstruct 0x2236c00";
}
// XP2 pending 0x227c850
c6::governors::GovernorCannotAssign::~GovernorCannotAssign() {
    throw "TODO: reconstruct 0x227c850";
}
// XP2 pending 0x227c880
c6::governors::GovernorCannotAssign::~GovernorCannotAssign() {
    throw "TODO: reconstruct 0x227c880";
}
// XP2 pending 0x2236c40
void c6::governors::GovernorCannotAssign::SetDatabaseRowId(int32 rowId) {
    throw "TODO: reconstruct 0x2236c40";
}
// XP2 pending 0x22d50b0
void c6::governors::GovernorCannotAssign::SetCollectionIndex(uint32 index) {
    throw "TODO: reconstruct 0x22d50b0";
}
// XP2 pending 0x21d7130
uint32 c6::governors::GovernorCannotAssign::GetTypeHash() const {
    throw "TODO: reconstruct 0x21d7130";
}
// XP2 pending 0x231c590
const char * c6::governors::GovernorCannotAssign::GetTypeName() const {
    throw "TODO: reconstruct 0x231c590";
}
// XP2 pending 0x2236c50
void c6::governors::GovernorCannotAssign::SetIsCannotAssign(bool cannotAssign) {
    throw "TODO: reconstruct 0x2236c50";
}
// XP2 pending 0x21fb740
void c6::governors::GovernorCannotAssign::SetGovernorType(const char * governorType) {
    throw "TODO: reconstruct 0x21fb740";
}
// XP2 pending 0x231c560
void c6::governors::GovernorCannotAssign::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    throw "TODO: reconstruct 0x231c560";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Governor::Instance
// XP2 pending 0x2a37710
AutoVariableString c6::governors::Instance::toString() const {
    throw "TODO: reconstruct 0x2a37710";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Governors
// XP2 pending 0x2b09560
GameCore::Player::Governors * c6::governors::Governors::Create() {
    throw "TODO: reconstruct 0x2b09560";
}
// XP2 pending 0x2b095d0
c6::governors::Governors::Governors() {
    throw "TODO: reconstruct 0x2b095d0";
}
// XP2 pending 0x2b09880
c6::governors::Governors::~Governors() {
    throw "TODO: reconstruct 0x2b09880";
}
// XP2 pending 0x2b09900
c6::governors::Governors::~Governors() {
    throw "TODO: reconstruct 0x2b09900";
}
// XP2 pending 0x2b0b100
const bool c6::governors::Governors::CanEverEarnPromotion(GameCore::GovernorTypes eGovernor, GameCore::GovernorPromotionTypes ePromotion) const {
    throw "TODO: reconstruct 0x2b0b100";
}
// XP2 pending 0x2b0c910
bool c6::governors::Governors::IsGovernorEstablished(GameCore::Governor::Instance * pkGovernor) {
    throw "TODO: reconstruct 0x2b0c910";
}
// XP2 pending 0x242bd00
void c6::governors::Governors::SetTargetGovernor(GameCore::GovernorTypes eGovernor) {
    throw "TODO: reconstruct 0x242bd00";
}
// XP2 pending 0x242bd30
void c6::governors::Governors::ChangeDiplomaticFavor(int iDelta) {
    throw "TODO: reconstruct 0x242bd30";
}
// XP2 pending 0x2b0ae20
void c6::governors::Governors::HandleLogging(String::Basic sEventType, GameCore::Governor::Instance * pkGovernor, GameCore::City::Instance * pkCity) {
    throw "TODO: reconstruct 0x2b0ae20";
}
// XP2 pending 0x2b0ccb0
AutoVariableString c6::governors::Governors::toString() const {
    throw "TODO: reconstruct 0x2b0ccb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCanFaithPurchaseDistricts
// XP2 pending 0x2437550
c6::governors::AdjustCanFaithPurchaseDistricts::~AdjustCanFaithPurchaseDistricts() {
    throw "TODO: reconstruct 0x2437550";
}
// XP2 pending 0x25e84a0
c6::governors::AdjustCanFaithPurchaseDistricts::AdjustCanFaithPurchaseDistricts() {
    throw "TODO: reconstruct 0x25e84a0";
}
// XP2 pending 0x23ce440
const char * c6::governors::AdjustCanFaithPurchaseDistricts::GetTypeName() {
    throw "TODO: reconstruct 0x23ce440";
}
// XP2 pending 0x23ce450
void c6::governors::AdjustCanFaithPurchaseDistricts::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23ce450";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustChangeResourcePowerProvidedGovernor
// XP2 pending 0x2437570
c6::governors::AdjustChangeResourcePowerProvidedGovernor::~AdjustChangeResourcePowerProvidedGovernor() {
    throw "TODO: reconstruct 0x2437570";
}
// XP2 pending 0x25e8a00
c6::governors::AdjustChangeResourcePowerProvidedGovernor::AdjustChangeResourcePowerProvidedGovernor() {
    throw "TODO: reconstruct 0x25e8a00";
}
// XP2 pending 0x23ce520
const char * c6::governors::AdjustChangeResourcePowerProvidedGovernor::GetTypeName() {
    throw "TODO: reconstruct 0x23ce520";
}
// XP2 pending 0x23ce530
void c6::governors::AdjustChangeResourcePowerProvidedGovernor::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23ce530";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityAmenitiesFromGovernors
// XP2 pending 0x2435a10
c6::governors::AdjustCityAmenitiesFromGovernors::~AdjustCityAmenitiesFromGovernors() {
    throw "TODO: reconstruct 0x2435a10";
}
// XP2 pending 0x2578210
c6::governors::AdjustCityAmenitiesFromGovernors::AdjustCityAmenitiesFromGovernors() {
    throw "TODO: reconstruct 0x2578210";
}
// XP2 pending 0x23a29a0
const char * c6::governors::AdjustCityAmenitiesFromGovernors::GetTypeName() {
    throw "TODO: reconstruct 0x23a29a0";
}
// XP2 pending 0x23a29b0
void c6::governors::AdjustCityAmenitiesFromGovernors::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a29b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityCanPurchaseDistricts
// XP2 pending 0x2435a50
c6::governors::AdjustCityCanPurchaseDistricts::~AdjustCityCanPurchaseDistricts() {
    throw "TODO: reconstruct 0x2435a50";
}
// XP2 pending 0x2578cd0
c6::governors::AdjustCityCanPurchaseDistricts::AdjustCityCanPurchaseDistricts() {
    throw "TODO: reconstruct 0x2578cd0";
}
// XP2 pending 0x23a2ba0
const char * c6::governors::AdjustCityCanPurchaseDistricts::GetTypeName() {
    throw "TODO: reconstruct 0x23a2ba0";
}
// XP2 pending 0x23a2bb0
void c6::governors::AdjustCityCanPurchaseDistricts::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a2bb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityYieldModifier
// XP2 pending 0x24316b0
c6::governors::AdjustCityYieldModifier::~AdjustCityYieldModifier() {
    throw "TODO: reconstruct 0x24316b0";
}
// XP2 pending 0x24316e0
c6::governors::AdjustCityYieldModifier::~AdjustCityYieldModifier() {
    throw "TODO: reconstruct 0x24316e0";
}
// XP2 pending 0x247dc90
c6::governors::AdjustCityYieldModifier::AdjustCityYieldModifier() {
    throw "TODO: reconstruct 0x247dc90";
}
// XP2 pending 0x23491d0
const char * c6::governors::AdjustCityYieldModifier::GetTypeName() {
    throw "TODO: reconstruct 0x23491d0";
}
// XP2 pending 0x23491e0
void c6::governors::AdjustCityYieldModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23491e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityYieldModifierPerGovernorTitle
// XP2 pending 0x2435cb0
c6::governors::AdjustCityYieldModifierPerGovernorTitle::~AdjustCityYieldModifierPerGovernorTitle() {
    throw "TODO: reconstruct 0x2435cb0";
}
// XP2 pending 0x257f360
c6::governors::AdjustCityYieldModifierPerGovernorTitle::AdjustCityYieldModifierPerGovernorTitle() {
    throw "TODO: reconstruct 0x257f360";
}
// XP2 pending 0x23a3ec0
const char * c6::governors::AdjustCityYieldModifierPerGovernorTitle::GetTypeName() {
    throw "TODO: reconstruct 0x23a3ec0";
}
// XP2 pending 0x23a3ed0
void c6::governors::AdjustCityYieldModifierPerGovernorTitle::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a3ed0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustExtraHealGovernor
// XP2 pending 0x24378f0
c6::governors::AdjustExtraHealGovernor::~AdjustExtraHealGovernor() {
    throw "TODO: reconstruct 0x24378f0";
}
// XP2 pending 0x25f2040
c6::governors::AdjustExtraHealGovernor::AdjustExtraHealGovernor() {
    throw "TODO: reconstruct 0x25f2040";
}
// XP2 pending 0x23d02e0
const char * c6::governors::AdjustExtraHealGovernor::GetTypeName() {
    throw "TODO: reconstruct 0x23d02e0";
}
// XP2 pending 0x23d02f0
void c6::governors::AdjustExtraHealGovernor::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d02f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustFeatureNoImprovementAppealGovernor
// XP2 pending 0x2437910
c6::governors::AdjustFeatureNoImprovementAppealGovernor::~AdjustFeatureNoImprovementAppealGovernor() {
    throw "TODO: reconstruct 0x2437910";
}
// XP2 pending 0x25f25a0
c6::governors::AdjustFeatureNoImprovementAppealGovernor::AdjustFeatureNoImprovementAppealGovernor() {
    throw "TODO: reconstruct 0x25f25a0";
}
// XP2 pending 0x23d03c0
const char * c6::governors::AdjustFeatureNoImprovementAppealGovernor::GetTypeName() {
    throw "TODO: reconstruct 0x23d03c0";
}
// XP2 pending 0x23d03d0
void c6::governors::AdjustFeatureNoImprovementAppealGovernor::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d03d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGovernorAlliancePoints
// XP2 pending 0x24379e0
c6::governors::AdjustGovernorAlliancePoints::~AdjustGovernorAlliancePoints() {
    throw "TODO: reconstruct 0x24379e0";
}
// XP2 pending 0x25f42f0
c6::governors::AdjustGovernorAlliancePoints::AdjustGovernorAlliancePoints() {
    throw "TODO: reconstruct 0x25f42f0";
}
// XP2 pending 0x23d0d70
const char * c6::governors::AdjustGovernorAlliancePoints::GetTypeName() {
    throw "TODO: reconstruct 0x23d0d70";
}
// XP2 pending 0x23d0d80
void c6::governors::AdjustGovernorAlliancePoints::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d0d80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGovernorGrievenceScore
// XP2 pending 0x2437a00
c6::governors::AdjustGovernorGrievenceScore::~AdjustGovernorGrievenceScore() {
    throw "TODO: reconstruct 0x2437a00";
}
// XP2 pending 0x25f4850
c6::governors::AdjustGovernorGrievenceScore::AdjustGovernorGrievenceScore() {
    throw "TODO: reconstruct 0x25f4850";
}
// XP2 pending 0x23d0e50
const char * c6::governors::AdjustGovernorGrievenceScore::GetTypeName() {
    throw "TODO: reconstruct 0x23d0e50";
}
// XP2 pending 0x23d0e60
void c6::governors::AdjustGovernorGrievenceScore::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d0e60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGovernorIdentityPressure
// XP2 pending 0x2435e90
c6::governors::AdjustGovernorIdentityPressure::~AdjustGovernorIdentityPressure() {
    throw "TODO: reconstruct 0x2435e90";
}
// XP2 pending 0x25834d0
c6::governors::AdjustGovernorIdentityPressure::AdjustGovernorIdentityPressure() {
    throw "TODO: reconstruct 0x25834d0";
}
// XP2 pending 0x23a5120
const char * c6::governors::AdjustGovernorIdentityPressure::GetTypeName() {
    throw "TODO: reconstruct 0x23a5120";
}
// XP2 pending 0x23a5130
void c6::governors::AdjustGovernorIdentityPressure::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a5130";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustIgnoreIdentityPressure
// XP2 pending 0x2437b00
c6::governors::AdjustIgnoreIdentityPressure::~AdjustIgnoreIdentityPressure() {
    throw "TODO: reconstruct 0x2437b00";
}
// XP2 pending 0x25f73d0
c6::governors::AdjustIgnoreIdentityPressure::AdjustIgnoreIdentityPressure() {
    throw "TODO: reconstruct 0x25f73d0";
}
// XP2 pending 0x23d1af0
const char * c6::governors::AdjustIgnoreIdentityPressure::GetTypeName() {
    throw "TODO: reconstruct 0x23d1af0";
}
// XP2 pending 0x23d1b00
void c6::governors::AdjustIgnoreIdentityPressure::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d1b00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerGovernorPoints
// XP2 pending 0x2436290
c6::governors::AdjustPlayerGovernorPoints::~AdjustPlayerGovernorPoints() {
    throw "TODO: reconstruct 0x2436290";
}
// XP2 pending 0x258e110
c6::governors::AdjustPlayerGovernorPoints::AdjustPlayerGovernorPoints() {
    throw "TODO: reconstruct 0x258e110";
}
// XP2 pending 0x23a76c0
const char * c6::governors::AdjustPlayerGovernorPoints::GetTypeName() {
    throw "TODO: reconstruct 0x23a76c0";
}
// XP2 pending 0x23a76d0
void c6::governors::AdjustPlayerGovernorPoints::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a76d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPreventStructuralDamage
// XP2 pending 0x24381e0
c6::governors::AdjustPreventStructuralDamage::~AdjustPreventStructuralDamage() {
    throw "TODO: reconstruct 0x24381e0";
}
// XP2 pending 0x2609760
c6::governors::AdjustPreventStructuralDamage::AdjustPreventStructuralDamage() {
    throw "TODO: reconstruct 0x2609760";
}
// XP2 pending 0x23d61d0
const char * c6::governors::AdjustPreventStructuralDamage::GetTypeName() {
    throw "TODO: reconstruct 0x23d61d0";
}
// XP2 pending 0x23d61e0
void c6::governors::AdjustPreventStructuralDamage::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d61e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport
// XP2 pending 0x2436c80
c6::governors::GovernorAdjustCityCopyLuxuriesForImport::~GovernorAdjustCityCopyLuxuriesForImport() {
    throw "TODO: reconstruct 0x2436c80";
}
// XP2 pending 0x259f430
c6::governors::GovernorAdjustCityCopyLuxuriesForImport::GovernorAdjustCityCopyLuxuriesForImport() {
    throw "TODO: reconstruct 0x259f430";
}
// XP2 pending 0x23ad9d0
const char * c6::governors::GovernorAdjustCityCopyLuxuriesForImport::GetTypeName() {
    throw "TODO: reconstruct 0x23ad9d0";
}
// XP2 pending 0x23ad9e0
void c6::governors::GovernorAdjustCityCopyLuxuriesForImport::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23ad9e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport
// XP2 pending 0x2438b40
c6::governors::GovernorAdjustCityCopyStrategicsForImport::~GovernorAdjustCityCopyStrategicsForImport() {
    throw "TODO: reconstruct 0x2438b40";
}
// XP2 pending 0x261e500
c6::governors::GovernorAdjustCityCopyStrategicsForImport::GovernorAdjustCityCopyStrategicsForImport() {
    throw "TODO: reconstruct 0x261e500";
}
// XP2 pending 0x23dca40
const char * c6::governors::GovernorAdjustCityCopyStrategicsForImport::GetTypeName() {
    throw "TODO: reconstruct 0x23dca40";
}
// XP2 pending 0x23dca50
void c6::governors::GovernorAdjustCityCopyStrategicsForImport::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23dca50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GovernorAdjustCityTokensGranted
// XP2 pending 0x2436ca0
c6::governors::GovernorAdjustCityTokensGranted::~GovernorAdjustCityTokensGranted() {
    throw "TODO: reconstruct 0x2436ca0";
}
// XP2 pending 0x259f990
c6::governors::GovernorAdjustCityTokensGranted::GovernorAdjustCityTokensGranted() {
    throw "TODO: reconstruct 0x259f990";
}
// XP2 pending 0x23adae0
const char * c6::governors::GovernorAdjustCityTokensGranted::GetTypeName() {
    throw "TODO: reconstruct 0x23adae0";
}
// XP2 pending 0x23adaf0
void c6::governors::GovernorAdjustCityTokensGranted::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23adaf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier
// XP2 pending 0x2436cc0
c6::governors::GovernorAdjustCityTokensGrantedModifier::~GovernorAdjustCityTokensGrantedModifier() {
    throw "TODO: reconstruct 0x2436cc0";
}
// XP2 pending 0x259fef0
c6::governors::GovernorAdjustCityTokensGrantedModifier::GovernorAdjustCityTokensGrantedModifier() {
    throw "TODO: reconstruct 0x259fef0";
}
// XP2 pending 0x23adc80
const char * c6::governors::GovernorAdjustCityTokensGrantedModifier::GetTypeName() {
    throw "TODO: reconstruct 0x23adc80";
}
// XP2 pending 0x23adc90
void c6::governors::GovernorAdjustCityTokensGrantedModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23adc90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GovernorAdjustIdentityPerTitle
// XP2 pending 0x2436ce0
c6::governors::GovernorAdjustIdentityPerTitle::~GovernorAdjustIdentityPerTitle() {
    throw "TODO: reconstruct 0x2436ce0";
}
// XP2 pending 0x25a0450
c6::governors::GovernorAdjustIdentityPerTitle::GovernorAdjustIdentityPerTitle() {
    throw "TODO: reconstruct 0x25a0450";
}
// XP2 pending 0x23ade20
const char * c6::governors::GovernorAdjustIdentityPerTitle::GetTypeName() {
    throw "TODO: reconstruct 0x23ade20";
}
// XP2 pending 0x23ade30
void c6::governors::GovernorAdjustIdentityPerTitle::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23ade30";
}
#endif // XP2 scaffold
