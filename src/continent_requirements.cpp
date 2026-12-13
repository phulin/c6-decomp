#include "c6/continent_requirements.hpp"

#include "c6/congress.hpp"
#include "c6/found_city.hpp"
#include "c6/relations.hpp"
#include "c6/stats.hpp"

namespace c6::requirements {
namespace {
using Int = std::int32_t;

State CheckPercentage(Int count, Int total, CityPercentage rule) {
    const Int ratio = static_cast<Int>(100u * count) / total;
    const Int threshold = rule.percentage_q8 >> 8;
    return (rule.below ? ratio < threshold : ratio > threshold) ? Met : NotMet;
}
}

// Linux XP2 RVA 0x2a5af10
bool ContinentQueries::HasCityOnContinent(Int owner, Int continent) const {
    const auto& list = cities.players.at(owner).continents;
    return std::ranges::find(list, continent) != list.end();
}

const found_city::Player* ContinentRequirement::Cities(Int player) const {
    const auto& players = data_.cities.players;
    const auto it = players.find(player);
    return it == players.end() ? nullptr : &it->second;
}

Int ContinentRequirement::CapitalContinent(Int player) const {
    const auto* cities = Cities(player);
    return cities ? cities->home_continent : -1;
}

// Linux XP2 RVA 0x23bc810
bool PlayerHasCityOnEmergencyPlotContinent::OnInitialize(const Parameters&) {
    Disconnect();
    handles_[0] = world_.started.Subscribe(
        // Linux XP2 RVA 0x2413de0
        [this](const PlayerView* p) { OnPlayerTurnStart(p); });
    return true;
}

// Linux XP2 RVA 0x23bc940
State PlayerHasCityOnEmergencyPlotContinent::Test() {
    const auto* event = world_.emergency ? world_.emergency(GetContext()) : nullptr;
    const auto* subject = ResolvePlayer(GetSubject());
    if (!event || !subject) return NotMet;
    const Int id = subject->player.id;
    const auto* cities = Cities(id);
    if (!cities) return NotMet;
    for (auto index : event->GetData(0)) {
        const auto* p = data_.terrain.map.GetPlot(static_cast<Int>(index));
        if (p && data_.HasCityOnContinent(id, data_.cities.plots.at(p->index).continent)
              && !cities->cities.empty()) return Met;
    }
    return NotMet;
}

// Linux XP2 RVA 0x23bcaa0
void PlayerHasCityOnEmergencyPlotContinent::OnPlayerTurnStart(const PlayerView* p) {
    const auto* subject = ResolvePlayer(GetSubject());
    if (subject && p && p->player.id == subject->player.id) Invalidate();
}

// Linux XP2 RVA 0x23b7f30
bool PlayerAttackedContinent::OnInitialize(const Parameters&) {
    Disconnect();
    handles_[0] = world_.war.Subscribe(
        // Linux XP2 RVA 0x2411df0
        [this](View a, View b, Int type, bool) { OnWarDeclared(a, b, type); });
    return true;
}

// Linux XP2 RVA 0x23b8060
State PlayerAttackedContinent::Test() {
    const auto* a = ResolvePlayer(GetContext());
    const auto* b = ResolvePlayer(GetSubject());
    if (!a || !b || a->player.id == b->player.id) return NeverMet;
    const Int owner = a->player.id;
    const Int subject = b->player.id;
    const auto& game = world_.relations;
    for (Int other : data_.alive) {
        if (subject == other || !game.StartedWarWith(subject, other)) continue;
        if (game.GetJointWarTarget(subject, owner) == other) continue;
        const auto war = static_cast<std::uint32_t>(game.GetWarType(subject, other));
        if (war == 0xfb189687u || war == 0x01f4de45u) continue;
        if (CapitalContinent(owner) == CapitalContinent(other)) return Met;
    }
    return NotMet;
}

// Linux XP2 RVA 0x23b81d0
void PlayerAttackedContinent::OnWarDeclared(View a, View b, Int) {
    if (SubjectInPair(a, b)) Invalidate();
}

// Linux XP2 RVA 0x23c2500
bool PlayerPeacefulOnContinent::OnInitialize(const Parameters&) {
    Disconnect();
    handles_[0] = world_.peace.Subscribe(
        // Linux XP2 RVA 0x2416050
        [this](View a, View b) { OnPeaceDeclared(a, b); });
    return true;
}

// Linux XP2 RVA 0x23c2630
State PlayerPeacefulOnContinent::Test() {
    const auto* a = ResolvePlayer(GetContext());
    const auto* b = ResolvePlayer(GetSubject());
    if (!a || !b) return NotMet;
    const Int home = CapitalContinent(a->player.id);
    if (home == -1 || home != CapitalContinent(b->player.id)) return NotMet;
    for (Int id : data_.alive)
        if (world_.relations.StartedWarWith(b->player.id, id) && home == CapitalContinent(id)) return NotMet;
    return Met;
}

// Linux XP2 RVA 0x23c2780
void PlayerPeacefulOnContinent::OnPeaceDeclared(View a, View b) {
    if (SubjectInPair(a, b)) Invalidate();
}

// Linux XP2 RVA 0x23b84b0
bool PlayerCoastalCities::OnInitialize(const Parameters&) {
    Disconnect();
    auto& signals = queries_.signals;
    handles_[0] = signals.built.Subscribe(
        // Linux XP2 RVA 0x2411fb0
        [this](const WorkerCityID* city, bool) { OnCityBuilt(city); });
    // Linux XP2 RVA 0x2412090
    auto occupied = [this](Int old, const WorkerCityID* city) { OnCityConquered(old, city); };
    handles_[1] = signals.occupied.Subscribe(occupied);
    handles_[2] = signals.last_occupied.Subscribe(occupied);
    handles_[3] = signals.destroyed.Subscribe(
        // Linux XP2 RVA 0x2412170
        [this](const WorkerCityID* city) { OnCityDestroyed(city); });
    return true;
}

// Linux XP2 RVA 0x23b88e0
State PlayerCoastalCities::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return NotMet;
    const auto* empire = Cities(subject->player.id);
    if (!empire) return NotMet;
    const Int total = static_cast<Int>(empire->cities.size());
    if (total <= 0 || total < (rule_.minimum_q8 >> 8)) return NotMet;
    Int count = 0;
    for (const auto& [id, city] : empire->cities) {
        const auto* plot = data_.terrain.map.GetPlot(city.identity.location);
        if (plot && data_.cities.IsCoastalLand(*plot, -1)) ++count;
    }
    return CheckPercentage(count, total, rule_);
}

// Linux XP2 RVA 0x23b8a40
void PlayerCoastalCities::OnCityBuilt(const WorkerCityID* city) {
    if (city && Involves(city->owner)) Invalidate();
}

// Linux XP2 RVA 0x23b8ae0
void PlayerCoastalCities::OnCityConquered(Int, const WorkerCityID* city) {
    if (city && Involves(city->owner)) Invalidate();
}

// Linux XP2 RVA 0x23b8b80
void PlayerCoastalCities::OnCityDestroyed(const WorkerCityID* city) {
    if (city && Involves(city->owner)) Invalidate();
}

// Linux XP2 RVA 0x23c0e80
bool PlayerMountainCities::OnInitialize(const Parameters&) {
    Disconnect();
    auto& signals = queries_.signals;
    handles_[0] = signals.built.Subscribe(
        // Linux XP2 RVA 0x2415790
        [this](const WorkerCityID* city, bool) { OnCityBuilt(city); });
    // Linux XP2 RVA 0x2415870
    auto occupied = [this](Int old, const WorkerCityID* city) { OnCityConquered(old, city); };
    handles_[1] = signals.occupied.Subscribe(occupied);
    handles_[2] = signals.last_occupied.Subscribe(occupied);
    handles_[3] = signals.destroyed.Subscribe(
        // Linux XP2 RVA 0x2415950
        [this](const WorkerCityID* city) { OnCityDestroyed(city); });
    return true;
}

// Linux XP2 RVA 0x23c1310
State PlayerMountainCities::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return NotMet;
    const auto* empire = Cities(subject->player.id);
    if (!empire) return NotMet;
    const Int total = static_cast<Int>(empire->cities.size());
    if (total <= 0 || total < (rule_.minimum_q8 >> 8)) return NotMet;
    Int count = 0;
    for (const auto& [id, city] : empire->cities) {
        const auto* plot = data_.terrain.map.GetPlot(city.identity.location);
        if (plot && IsMountainWithinXTiles(*plot, rule_.distance_q8 >> 8)) ++count;
    }
    return CheckPercentage(count, total, rule_);
}

// Linux XP2 RVA 0x23c1470
bool PlayerMountainCities::IsMountainWithinXTiles(const Map::Plot& center, Int distance) const {
    if (distance < 0) return false;
    const auto& map = data_.terrain.map;
    for (Int dq = -distance; dq <= distance; ++dq) {
        for (Int dr = -distance; dr <= distance; ++dr) {
            const auto* p = map.GetPlotFromDeltaWithRangeCheck(center.location, dq, dr, distance);
            if (p && stats::IsMountain(data_.terrain.plots.at(p->index))) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x23c1520
void PlayerMountainCities::OnCityBuilt(const WorkerCityID* city) {
    if (city && Involves(city->owner)) Invalidate();
}

// Linux XP2 RVA 0x23c15c0
void PlayerMountainCities::OnCityConquered(Int, const WorkerCityID* city) {
    if (city && Involves(city->owner)) Invalidate();
}

// Linux XP2 RVA 0x23c1660
void PlayerMountainCities::OnCityDestroyed(const WorkerCityID* city) {
    if (city && Involves(city->owner)) Invalidate();
}

// Linux XP2 RVA 0x23c1e90
bool PlayerOnNonHomeContinent::OnInitialize(const Parameters&) {
    Disconnect();
    auto& signals = queries_.signals;
    handles_[0] = signals.built.Subscribe(
        // Linux XP2 RVA 0x2415db0
        [this](const WorkerCityID* city, bool) { OnCityBuilt(city); });
    // Linux XP2 RVA 0x2415e90
    auto occupied = [this](Int old, const WorkerCityID* city) { OnCityConquered(old, city); };
    handles_[1] = signals.occupied.Subscribe(occupied);
    handles_[2] = signals.last_occupied.Subscribe(occupied);
    handles_[3] = signals.destroyed.Subscribe(
        // Linux XP2 RVA 0x2415f70
        [this](const WorkerCityID* city) { OnCityDestroyed(city); });
    return true;
}

// Linux XP2 RVA 0x23c21c0
State PlayerOnNonHomeContinent::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return NotMet;
    if (context->player.id == subject->player.id) return NotMet;
    const Int home = CapitalContinent(context->player.id);
    const auto* empire = Cities(subject->player.id);
    if (!empire || home == -1) return NotMet;
    for (const auto& [id, city] : empire->cities) {
        const auto* plot = data_.terrain.map.GetPlot(city.identity.location);
        if (plot && data_.cities.plots.at(plot->index).continent != home) return Met;
    }
    return NotMet;
}

// Linux XP2 RVA 0x23c2300
void PlayerOnNonHomeContinent::OnCityBuilt(const WorkerCityID* city) {
    if (city && Involves(city->owner)) Invalidate();
}

// Linux XP2 RVA 0x23c23a0
void PlayerOnNonHomeContinent::OnCityConquered(Int, const WorkerCityID* city) {
    if (city && Involves(city->owner)) Invalidate();
}

// Linux XP2 RVA 0x23c2440
void PlayerOnNonHomeContinent::OnCityDestroyed(const WorkerCityID* city) {
    if (city && Involves(city->owner)) Invalidate();
}

// Linux XP2 RVA 0x23c2ef0
bool PlayerSharesHomeContinent::OnInitialize(const Parameters&) {
    Disconnect();
    auto& signals = queries_.signals;
    handles_[0] = signals.built.Subscribe(
        // Linux XP2 RVA 0x24163d0
        [this](const WorkerCityID* city, bool) { OnCityBuilt(city); });
    // Linux XP2 RVA 0x24164b0
    auto occupied = [this](Int old, const WorkerCityID* city) { OnCityConquered(old, city); };
    handles_[1] = signals.occupied.Subscribe(occupied);
    handles_[2] = signals.last_occupied.Subscribe(occupied);
    handles_[3] = signals.destroyed.Subscribe(
        // Linux XP2 RVA 0x2416590
        [this](const WorkerCityID* city) { OnCityDestroyed(city); });
    return true;
}

// Linux XP2 RVA 0x23c3220
State PlayerSharesHomeContinent::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return NotMet;
    if (context->player.id == subject->player.id) return NotMet;
    const Int home = CapitalContinent(context->player.id);
    return home == CapitalContinent(subject->player.id) && home != -1 ? Met : NotMet;
}

// Linux XP2 RVA 0x23c32c0
void PlayerSharesHomeContinent::OnCityBuilt(const WorkerCityID* city) {
    if (city && Involves(city->owner)) Invalidate();
}

// Linux XP2 RVA 0x23c3360
void PlayerSharesHomeContinent::OnCityConquered(Int, const WorkerCityID* city) {
    if (city && Involves(city->owner)) Invalidate();
}

// Linux XP2 RVA 0x23c3400
void PlayerSharesHomeContinent::OnCityDestroyed(const WorkerCityID* city) {
    if (city && Involves(city->owner)) Invalidate();
}

} // namespace c6::requirements

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerAttackedContinent
// XP2 pending 0x25bb390
c6::requirements::PlayerAttackedContinent::PlayerAttackedContinent() {
    throw "TODO: reconstruct 0x25bb390";
}
// XP2 pending 0x23b7fe0
c6::requirements::PlayerAttackedContinent::~PlayerAttackedContinent() {
    throw "TODO: reconstruct 0x23b7fe0";
}
// XP2 pending 0x23b8040
c6::requirements::PlayerAttackedContinent::~PlayerAttackedContinent() {
    throw "TODO: reconstruct 0x23b8040";
}
// XP2 pending 0x23b7f10
const char * c6::requirements::PlayerAttackedContinent::GetTypeName() {
    throw "TODO: reconstruct 0x23b7f10";
}
// XP2 pending 0x23b7f20
void c6::requirements::PlayerAttackedContinent::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23b7f20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerCoastalCities
// XP2 pending 0x25bc3e0
c6::requirements::PlayerCoastalCities::PlayerCoastalCities() {
    throw "TODO: reconstruct 0x25bc3e0";
}
// XP2 pending 0x23b87f0
c6::requirements::PlayerCoastalCities::~PlayerCoastalCities() {
    throw "TODO: reconstruct 0x23b87f0";
}
// XP2 pending 0x23b88c0
c6::requirements::PlayerCoastalCities::~PlayerCoastalCities() {
    throw "TODO: reconstruct 0x23b88c0";
}
// XP2 pending 0x23b8490
const char * c6::requirements::PlayerCoastalCities::GetTypeName() {
    throw "TODO: reconstruct 0x23b8490";
}
// XP2 pending 0x23b84a0
void c6::requirements::PlayerCoastalCities::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23b84a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasCityOnEmergencyPlotContinent
// XP2 pending 0x25c27a0
c6::requirements::PlayerHasCityOnEmergencyPlotContinent::PlayerHasCityOnEmergencyPlotContinent() {
    throw "TODO: reconstruct 0x25c27a0";
}
// XP2 pending 0x23bc8c0
c6::requirements::PlayerHasCityOnEmergencyPlotContinent::~PlayerHasCityOnEmergencyPlotContinent() {
    throw "TODO: reconstruct 0x23bc8c0";
}
// XP2 pending 0x23bc920
c6::requirements::PlayerHasCityOnEmergencyPlotContinent::~PlayerHasCityOnEmergencyPlotContinent() {
    throw "TODO: reconstruct 0x23bc920";
}
// XP2 pending 0x23bc7f0
const char * c6::requirements::PlayerHasCityOnEmergencyPlotContinent::GetTypeName() {
    throw "TODO: reconstruct 0x23bc7f0";
}
// XP2 pending 0x23bc800
void c6::requirements::PlayerHasCityOnEmergencyPlotContinent::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23bc800";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerMountainCities
// XP2 pending 0x25cd7b0
c6::requirements::PlayerMountainCities::PlayerMountainCities() {
    throw "TODO: reconstruct 0x25cd7b0";
}
// XP2 pending 0x23c1220
c6::requirements::PlayerMountainCities::~PlayerMountainCities() {
    throw "TODO: reconstruct 0x23c1220";
}
// XP2 pending 0x23c12f0
c6::requirements::PlayerMountainCities::~PlayerMountainCities() {
    throw "TODO: reconstruct 0x23c12f0";
}
// XP2 pending 0x23c0e60
const char * c6::requirements::PlayerMountainCities::GetTypeName() {
    throw "TODO: reconstruct 0x23c0e60";
}
// XP2 pending 0x23c0e70
void c6::requirements::PlayerMountainCities::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23c0e70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerOnNonHomeContinent
// XP2 pending 0x25cf0b0
c6::requirements::PlayerOnNonHomeContinent::PlayerOnNonHomeContinent() {
    throw "TODO: reconstruct 0x25cf0b0";
}
// XP2 pending 0x23c20d0
c6::requirements::PlayerOnNonHomeContinent::~PlayerOnNonHomeContinent() {
    throw "TODO: reconstruct 0x23c20d0";
}
// XP2 pending 0x23c21a0
c6::requirements::PlayerOnNonHomeContinent::~PlayerOnNonHomeContinent() {
    throw "TODO: reconstruct 0x23c21a0";
}
// XP2 pending 0x23c1e70
const char * c6::requirements::PlayerOnNonHomeContinent::GetTypeName() {
    throw "TODO: reconstruct 0x23c1e70";
}
// XP2 pending 0x23c1e80
void c6::requirements::PlayerOnNonHomeContinent::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23c1e80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerPeacefulOnContinent
// XP2 pending 0x25cf910
c6::requirements::PlayerPeacefulOnContinent::PlayerPeacefulOnContinent() {
    throw "TODO: reconstruct 0x25cf910";
}
// XP2 pending 0x23c25b0
c6::requirements::PlayerPeacefulOnContinent::~PlayerPeacefulOnContinent() {
    throw "TODO: reconstruct 0x23c25b0";
}
// XP2 pending 0x23c2610
c6::requirements::PlayerPeacefulOnContinent::~PlayerPeacefulOnContinent() {
    throw "TODO: reconstruct 0x23c2610";
}
// XP2 pending 0x23c24e0
const char * c6::requirements::PlayerPeacefulOnContinent::GetTypeName() {
    throw "TODO: reconstruct 0x23c24e0";
}
// XP2 pending 0x23c24f0
void c6::requirements::PlayerPeacefulOnContinent::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23c24f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerSharesHomeContinent
// XP2 pending 0x25d1160
c6::requirements::PlayerSharesHomeContinent::PlayerSharesHomeContinent() {
    throw "TODO: reconstruct 0x25d1160";
}
// XP2 pending 0x23c3130
c6::requirements::PlayerSharesHomeContinent::~PlayerSharesHomeContinent() {
    throw "TODO: reconstruct 0x23c3130";
}
// XP2 pending 0x23c3200
c6::requirements::PlayerSharesHomeContinent::~PlayerSharesHomeContinent() {
    throw "TODO: reconstruct 0x23c3200";
}
// XP2 pending 0x23c2ed0
const char * c6::requirements::PlayerSharesHomeContinent::GetTypeName() {
    throw "TODO: reconstruct 0x23c2ed0";
}
// XP2 pending 0x23c2ee0
void c6::requirements::PlayerSharesHomeContinent::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23c2ee0";
}
#endif // XP2 scaffold
