#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameEffects/Requirements/Continent.hpp"
#include "GameCore/Player/Instance.hpp"

#include "GameCore/Congress/Manager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Stats.hpp"

namespace Simulation::Requirements {

ContinentRequirement::ContinentRequirement(PlayerQueries queries, ContinentQueries& data)
    : RelationRequirement(std::move(queries), data.relations), data_(data) {}

namespace {
using Int = std::int32_t;

GameEffects::RequirementState CheckPercentage(Int count, Int total, CityPercentage rule) {
    const Int ratio = static_cast<Int>(100u * count) / total;
    const Int threshold = rule.percentage_q8 >> 8;
    return (rule.below ? ratio < threshold : ratio > threshold) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}
}

// Linux XP2 RVA 0x2a5af10
bool ContinentQueries::HasCityOnContinent(Int owner, Int continent) const {
    const auto& list = cities.players.at(owner).continents;
    return std::ranges::find(list, continent) != list.end();
}

const FoundCity::Player* ContinentRequirement::Cities(Int player) const {
    const auto& players = data_.cities.players;
    const auto it = players.find(player);
    return it == players.end() ? nullptr : &it->second;
}

Int ContinentRequirement::CapitalContinent(Int player) const {
    const auto* cities = Cities(player);
    return cities ? cities->home_continent : -1;
}

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x25c27a0
PlayerHasCityOnEmergencyPlotContinent::PlayerHasCityOnEmergencyPlotContinent(
    Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::ContinentQueries& data)
    : Simulation::Requirements::ContinentRequirement(std::move(queries), data) {}

// Linux XP2 RVA 0x25bb390
PlayerAttackedContinent::PlayerAttackedContinent(
    Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::ContinentQueries& data)
    : Simulation::Requirements::ContinentRequirement(std::move(queries), data) {}

// Linux XP2 RVA 0x25cf910
PlayerPeacefulOnContinent::PlayerPeacefulOnContinent(
    Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::ContinentQueries& data)
    : Simulation::Requirements::ContinentRequirement(std::move(queries), data) {}

// Linux XP2 RVA 0x25bc3e0
PlayerCoastalCities::PlayerCoastalCities(
    Simulation::Requirements::PlayerQueries queries,
    Simulation::Requirements::ContinentQueries& data,
    Simulation::Requirements::CityPercentage rule)
    : Simulation::Requirements::ContinentRequirement(std::move(queries), data), rule_(rule) {}

// Linux XP2 RVA 0x25cd7b0
PlayerMountainCities::PlayerMountainCities(
    Simulation::Requirements::PlayerQueries queries,
    Simulation::Requirements::ContinentQueries& data,
    Simulation::Requirements::CityPercentage rule)
    : Simulation::Requirements::ContinentRequirement(std::move(queries), data), rule_(rule) {}

// Linux XP2 RVA 0x25cf0b0
PlayerOnNonHomeContinent::PlayerOnNonHomeContinent(
    Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::ContinentQueries& data)
    : Simulation::Requirements::ContinentRequirement(std::move(queries), data) {}

// Linux XP2 RVA 0x25d1160
PlayerSharesHomeContinent::PlayerSharesHomeContinent(
    Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::ContinentQueries& data)
    : Simulation::Requirements::ContinentRequirement(std::move(queries), data) {}

// Linux XP2 RVA 0x23bc810
bool PlayerHasCityOnEmergencyPlotContinent::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    handles_[0] = world_.started.Subscribe(
        // Linux XP2 RVA 0x2413de0
        [this](const Simulation::Requirements::PlayerView* p) { OnPlayerTurnStart(p); });
    return true;
}

// Linux XP2 RVA 0x23bc940
GameEffects::RequirementState PlayerHasCityOnEmergencyPlotContinent::Test() {
    const auto* event = world_.emergency ? world_.emergency(GetContext()) : nullptr;
    const auto* subject = ResolvePlayer(GetSubject());
    if (!event || !subject) return GameEffects::RequirementState::NotMet;
    const Int id = subject->player.id;
    const auto* cities = Cities(id);
    if (!cities) return GameEffects::RequirementState::NotMet;
    for (auto index : event->GetData(0)) {
        const auto* p = data_.terrain.map.GetPlot(static_cast<Int>(index));
        if (p && data_.HasCityOnContinent(id, data_.cities.plots.at(p->index).continent)
              && !cities->cities.empty()) return GameEffects::RequirementState::Met;
    }
    return GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23bcaa0
void PlayerHasCityOnEmergencyPlotContinent::OnPlayerTurnStart(const Simulation::Requirements::PlayerView* p) {
    const auto* subject = ResolvePlayer(GetSubject());
    if (subject && p && p->player.id == subject->player.id) Invalidate();
}

// Linux XP2 RVA 0x23b7f30
bool PlayerAttackedContinent::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    handles_[0] = world_.war.Subscribe(
        // Linux XP2 RVA 0x2411df0
        [this](View a, View b, Int type, bool) { OnWarDeclared(a, b, type); });
    return true;
}

// Linux XP2 RVA 0x23b8060
GameEffects::RequirementState PlayerAttackedContinent::Test() {
    const auto* a = ResolvePlayer(GetContext());
    const auto* b = ResolvePlayer(GetSubject());
    if (!a || !b || a->player.id == b->player.id) return GameEffects::RequirementState::NeverMet;
    const Int owner = a->player.id;
    const Int subject = b->player.id;
    const auto& game = world_.relations;
    for (Int other : data_.alive) {
        if (subject == other || !game.StartedWarWith(subject, other)) continue;
        if (game.GetJointWarTarget(subject, owner) == other) continue;
        const auto war = static_cast<std::uint32_t>(game.GetWarType(subject, other));
        if (war == 0xfb189687u || war == 0x01f4de45u) continue;
        if (CapitalContinent(owner) == CapitalContinent(other)) return GameEffects::RequirementState::Met;
    }
    return GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23b81d0
void PlayerAttackedContinent::OnWarDeclared(View a, View b, Int) {
    if (SubjectInPair(a, b)) Invalidate();
}

// Linux XP2 RVA 0x23c2500
bool PlayerPeacefulOnContinent::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    handles_[0] = world_.peace.Subscribe(
        // Linux XP2 RVA 0x2416050
        [this](View a, View b) { OnPeaceDeclared(a, b); });
    return true;
}

// Linux XP2 RVA 0x23c2630
GameEffects::RequirementState PlayerPeacefulOnContinent::Test() {
    const auto* a = ResolvePlayer(GetContext());
    const auto* b = ResolvePlayer(GetSubject());
    if (!a || !b) return GameEffects::RequirementState::NotMet;
    const Int home = CapitalContinent(a->player.id);
    if (home == -1 || home != CapitalContinent(b->player.id)) return GameEffects::RequirementState::NotMet;
    for (Int id : data_.alive)
        if (world_.relations.StartedWarWith(b->player.id, id) && home == CapitalContinent(id)) return GameEffects::RequirementState::NotMet;
    return GameEffects::RequirementState::Met;
}

// Linux XP2 RVA 0x23c2780
void PlayerPeacefulOnContinent::OnPeaceDeclared(View a, View b) {
    if (SubjectInPair(a, b)) Invalidate();
}

// Linux XP2 RVA 0x23b84b0
bool PlayerCoastalCities::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    auto& signals = queries_.signals;
    handles_[0] = signals.built.Subscribe(
        // Linux XP2 RVA 0x2411fb0
        [this](const Simulation::WorkerCityID* city, bool) { OnCityBuilt(city); });
    // Linux XP2 RVA 0x2412090
    auto occupied = [this](Int old, const Simulation::WorkerCityID* city) { OnCityConquered(old, city); };
    handles_[1] = signals.occupied.Subscribe(occupied);
    handles_[2] = signals.last_occupied.Subscribe(occupied);
    handles_[3] = signals.destroyed.Subscribe(
        // Linux XP2 RVA 0x2412170
        [this](const Simulation::WorkerCityID* city) { OnCityDestroyed(city); });
    return true;
}

// Linux XP2 RVA 0x23b88e0
GameEffects::RequirementState PlayerCoastalCities::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return GameEffects::RequirementState::NotMet;
    const auto* empire = Cities(subject->player.id);
    if (!empire) return GameEffects::RequirementState::NotMet;
    const Int total = static_cast<Int>(empire->cities.size());
    if (total <= 0 || total < (rule_.minimum_q8 >> 8)) return GameEffects::RequirementState::NotMet;
    Int count = 0;
    for (const auto& [id, city] : empire->cities) {
        const auto* plot = data_.terrain.map.GetPlot(city.identity.location);
        if (plot && data_.cities.IsCoastalLand(*plot, -1)) ++count;
    }
    return Simulation::Requirements::CheckPercentage(count, total, rule_);
}

// Linux XP2 RVA 0x23b8a40
void PlayerCoastalCities::OnCityBuilt(const Simulation::WorkerCityID* city) {
    if (city && Involves(city->owner)) Invalidate();
}

// Linux XP2 RVA 0x23b8ae0
void PlayerCoastalCities::OnCityConquered(Int, const Simulation::WorkerCityID* city) {
    if (city && Involves(city->owner)) Invalidate();
}

// Linux XP2 RVA 0x23b8b80
void PlayerCoastalCities::OnCityDestroyed(const Simulation::WorkerCityID* city) {
    if (city && Involves(city->owner)) Invalidate();
}

// Linux XP2 RVA 0x23c0e80
bool PlayerMountainCities::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    auto& signals = queries_.signals;
    handles_[0] = signals.built.Subscribe(
        // Linux XP2 RVA 0x2415790
        [this](const Simulation::WorkerCityID* city, bool) { OnCityBuilt(city); });
    // Linux XP2 RVA 0x2415870
    auto occupied = [this](Int old, const Simulation::WorkerCityID* city) { OnCityConquered(old, city); };
    handles_[1] = signals.occupied.Subscribe(occupied);
    handles_[2] = signals.last_occupied.Subscribe(occupied);
    handles_[3] = signals.destroyed.Subscribe(
        // Linux XP2 RVA 0x2415950
        [this](const Simulation::WorkerCityID* city) { OnCityDestroyed(city); });
    return true;
}

// Linux XP2 RVA 0x23c1310
GameEffects::RequirementState PlayerMountainCities::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return GameEffects::RequirementState::NotMet;
    const auto* empire = Cities(subject->player.id);
    if (!empire) return GameEffects::RequirementState::NotMet;
    const Int total = static_cast<Int>(empire->cities.size());
    if (total <= 0 || total < (rule_.minimum_q8 >> 8)) return GameEffects::RequirementState::NotMet;
    Int count = 0;
    for (const auto& [id, city] : empire->cities) {
        const auto* plot = data_.terrain.map.GetPlot(city.identity.location);
        if (plot && IsMountainWithinXTiles(*plot, rule_.distance_q8 >> 8)) ++count;
    }
    return Simulation::Requirements::CheckPercentage(count, total, rule_);
}

// Linux XP2 RVA 0x23c1470
bool PlayerMountainCities::IsMountainWithinXTiles(const GameCore::Map::IInstance::Plot& center, Int distance) const {
    if (distance < 0) return false;
    const auto& map = data_.terrain.map;
    for (Int dq = -distance; dq <= distance; ++dq) {
        for (Int dr = -distance; dr <= distance; ++dr) {
            const auto* p = map.GetPlotFromDeltaWithRangeCheck(center.location, dq, dr, distance);
            if (p && Simulation::Stats::IsMountain(data_.terrain.plots.at(p->index))) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x23c1520
void PlayerMountainCities::OnCityBuilt(const Simulation::WorkerCityID* city) {
    if (city && Involves(city->owner)) Invalidate();
}

// Linux XP2 RVA 0x23c15c0
void PlayerMountainCities::OnCityConquered(Int, const Simulation::WorkerCityID* city) {
    if (city && Involves(city->owner)) Invalidate();
}

// Linux XP2 RVA 0x23c1660
void PlayerMountainCities::OnCityDestroyed(const Simulation::WorkerCityID* city) {
    if (city && Involves(city->owner)) Invalidate();
}

// Linux XP2 RVA 0x23c1e90
bool PlayerOnNonHomeContinent::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    auto& signals = queries_.signals;
    handles_[0] = signals.built.Subscribe(
        // Linux XP2 RVA 0x2415db0
        [this](const Simulation::WorkerCityID* city, bool) { OnCityBuilt(city); });
    // Linux XP2 RVA 0x2415e90
    auto occupied = [this](Int old, const Simulation::WorkerCityID* city) { OnCityConquered(old, city); };
    handles_[1] = signals.occupied.Subscribe(occupied);
    handles_[2] = signals.last_occupied.Subscribe(occupied);
    handles_[3] = signals.destroyed.Subscribe(
        // Linux XP2 RVA 0x2415f70
        [this](const Simulation::WorkerCityID* city) { OnCityDestroyed(city); });
    return true;
}

// Linux XP2 RVA 0x23c21c0
GameEffects::RequirementState PlayerOnNonHomeContinent::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return GameEffects::RequirementState::NotMet;
    if (context->player.id == subject->player.id) return GameEffects::RequirementState::NotMet;
    const Int home = CapitalContinent(context->player.id);
    const auto* empire = Cities(subject->player.id);
    if (!empire || home == -1) return GameEffects::RequirementState::NotMet;
    for (const auto& [id, city] : empire->cities) {
        const auto* plot = data_.terrain.map.GetPlot(city.identity.location);
        if (plot && data_.cities.plots.at(plot->index).continent != home) return GameEffects::RequirementState::Met;
    }
    return GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23c2300
void PlayerOnNonHomeContinent::OnCityBuilt(const Simulation::WorkerCityID* city) {
    if (city && Involves(city->owner)) Invalidate();
}

// Linux XP2 RVA 0x23c23a0
void PlayerOnNonHomeContinent::OnCityConquered(Int, const Simulation::WorkerCityID* city) {
    if (city && Involves(city->owner)) Invalidate();
}

// Linux XP2 RVA 0x23c2440
void PlayerOnNonHomeContinent::OnCityDestroyed(const Simulation::WorkerCityID* city) {
    if (city && Involves(city->owner)) Invalidate();
}

// Linux XP2 RVA 0x23c2ef0
bool PlayerSharesHomeContinent::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    auto& signals = queries_.signals;
    handles_[0] = signals.built.Subscribe(
        // Linux XP2 RVA 0x24163d0
        [this](const Simulation::WorkerCityID* city, bool) { OnCityBuilt(city); });
    // Linux XP2 RVA 0x24164b0
    auto occupied = [this](Int old, const Simulation::WorkerCityID* city) { OnCityConquered(old, city); };
    handles_[1] = signals.occupied.Subscribe(occupied);
    handles_[2] = signals.last_occupied.Subscribe(occupied);
    handles_[3] = signals.destroyed.Subscribe(
        // Linux XP2 RVA 0x2416590
        [this](const Simulation::WorkerCityID* city) { OnCityDestroyed(city); });
    return true;
}

// Linux XP2 RVA 0x23c3220
GameEffects::RequirementState PlayerSharesHomeContinent::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return GameEffects::RequirementState::NotMet;
    if (context->player.id == subject->player.id) return GameEffects::RequirementState::NotMet;
    const Int home = CapitalContinent(context->player.id);
    return home == CapitalContinent(subject->player.id) && home != -1 ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23c32c0
void PlayerSharesHomeContinent::OnCityBuilt(const Simulation::WorkerCityID* city) {
    if (city && Involves(city->owner)) Invalidate();
}

// Linux XP2 RVA 0x23c3360
void PlayerSharesHomeContinent::OnCityConquered(Int, const Simulation::WorkerCityID* city) {
    if (city && Involves(city->owner)) Invalidate();
}

// Linux XP2 RVA 0x23c3400
void PlayerSharesHomeContinent::OnCityDestroyed(const Simulation::WorkerCityID* city) {
    if (city && Involves(city->owner)) Invalidate();
}

// Linux XP2 RVA 0x23b7f10
const char* PlayerAttackedContinent::GetTypeName() { return "REQUIREMENT_PLAYER_ATTACKED_CONTINENT"; }

// Linux XP2 RVA 0x23b7f20
void PlayerAttackedContinent::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23b8490
const char* PlayerCoastalCities::GetTypeName() { return "REQUIREMENT_PLAYER_COASTAL_CITIES"; }

// Linux XP2 RVA 0x23b84a0
void PlayerCoastalCities::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23bc7f0
const char* PlayerHasCityOnEmergencyPlotContinent::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_CITY_ON_EMERGENCY_PLOT_CONTINENT"; }

// Linux XP2 RVA 0x23bc800
void PlayerHasCityOnEmergencyPlotContinent::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23c0e60
const char* PlayerMountainCities::GetTypeName() { return "REQUIREMENT_PLAYER_MOUNTAIN_CITIES"; }

// Linux XP2 RVA 0x23c0e70
void PlayerMountainCities::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23c1e70
const char* PlayerOnNonHomeContinent::GetTypeName() { return "REQUIREMENT_PLAYER_ON_NON_HOME_CONTINENT"; }

// Linux XP2 RVA 0x23c1e80
void PlayerOnNonHomeContinent::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23c24e0
const char* PlayerPeacefulOnContinent::GetTypeName() { return "REQUIREMENT_PLAYER_PEACEFUL_ON_CONTINENT"; }

// Linux XP2 RVA 0x23c24f0
void PlayerPeacefulOnContinent::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23c2ed0
const char* PlayerSharesHomeContinent::GetTypeName() { return "REQUIREMENT_PLAYER_SHARES_HOME_CONTINENT"; }

// Linux XP2 RVA 0x23c2ee0
void PlayerSharesHomeContinent::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Requirements
