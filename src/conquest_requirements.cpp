#include "c6/conquest_requirements.hpp"
#include "c6/player_events.hpp"
#include "c6/requirement_system.hpp"

namespace c6::city_transfer {

static bool city_state_origin(const World& world, const Record& city) {
    const auto original = GetOriginalOwner(city);
    const auto& game = world.cities.grants.game;
    return !game.IsMajor(original) && !game.IsBarbarian(original);
}

// Linux XP2 RVA 0x2a599e0
Record* Player::EditCapitalCity() {
    auto it = world.cities.players.find(owner);
    if (it != world.cities.players.end())
        for (auto& [id, city] : it->second.cities)
            if (city.IsCapital()) return &city;
    return nullptr;
}

// Linux XP2 RVA 0x2a59cb0
Hash Player::GetNextCapturedCityID() const {
    const auto it = world.cities.players.find(owner);
    if (it != world.cities.players.end())
        for (const auto& [id, city] : it->second.cities)
            if (world.state(city).activation.GetJustConqueredFrom() != -1) return city.GetID();
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2a59d70
Hash Player::GetNextRebelledCityID() const {
    const auto it = world.cities.players.find(owner);
    if (it != world.cities.players.end())
        for (const auto& [id, city] : it->second.cities)
            if (world.state(city).activation.GetJustRebelledFrom() != -1) return city.GetID();
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2a5af60
Int Player::GetNumCapturedCityStates() const {
    Int count = 0;
    const auto it = world.cities.players.find(owner);
    if (it != world.cities.players.end())
        for (const auto& [id, city] : it->second.cities)
            if (city.GetOwner() != GetOriginalOwner(city) && city_state_origin(world, city)) ++count;
    return count;
}

// Linux XP2 RVA 0x2a5b040
Int Player::GetNumOriginalCities() const {
    Int count = 0;
    const auto it = world.cities.players.find(owner);
    if (it != world.cities.players.end())
        for (const auto& [id, city] : it->second.cities)
            if (city.GetOwner() == GetOriginalOwner(city)) ++count;
    return count;
}

} // namespace c6::city_transfer

namespace c6::requirements {

using City = found_city::Record;

bool ConquestQueries::Register(modifiers::RequirementSystem& system, std::uint32_t type, std::string_view name) {
    if (name == PlayerConqueredXCityStates::GetTypeName())
        system.leaf_types[type].create = [this] { return std::make_shared<PlayerConqueredXCityStates>(*this); };
    else if (name == TeamConqueredXCityStates::GetTypeName())
        system.leaf_types[type].create = [this] { return std::make_shared<TeamConqueredXCityStates>(*this); };
    else return false;
    return true;
}

// Linux XP2 RVA 0x2518d40
PlayerConqueredXCityStates::PlayerConqueredXCityStates(ConquestQueries& queries) : queries_(queries) {}

// Linux XP2 RVA 0x237cec0
PlayerConqueredXCityStates::~PlayerConqueredXCityStates() {
    if (handle_) handle_();
}

// Linux XP2 RVA 0x237cc50
std::string_view PlayerConqueredXCityStates::GetTypeName() {
    return "REQUIREMENT_PLAYER_CONQUERED_X_CITY_STATES";
}

// Linux XP2 RVA 0x237cd90
bool PlayerConqueredXCityStates::OnInitialize(const Parameters& parameters) {
    threshold_q8_ = queries_.arguments(parameters).GetNumericValue("CityStatesConquered", 0);
    if (handle_) handle_();
    handle_ = queries_.world.cities.grants.game.GetSignals().city_conquered.Subscribe(
        // Linux XP2 RVA 0x2400350
        [this](Id old, const City* city) { OnCityConquered(old, city); });
    return true;
}

// Linux XP2 RVA 0x237cf50
State PlayerConqueredXCityStates::Test() {
    if (!queries_.game_context(GetContext())) return NotMet;
    const auto owner = queries_.player(GetSubject());
    const auto& game = queries_.world.cities.grants.game;
    if (!owner) return NotMet;
    if (!game.GetWasEverAliveMinorsCount()) return NeverMet;
    const auto captured = city_transfer::Player{queries_.world, *owner}.GetNumCapturedCityStates();
    return captured >= (threshold_q8_ >> 8) ? Met : NotMet;
}

// Linux XP2 RVA 0x237d020
void PlayerConqueredXCityStates::OnCityConquered(Id old, const City* city) {
    const auto owner = queries_.player(GetSubject());
    if (owner && city && (*owner == city->GetOwner() || *owner == old) &&
        city_transfer::city_state_origin(queries_.world, *city)) Invalidate();
}

// Linux XP2 RVA 0x2550710
TeamConqueredXCityStates::TeamConqueredXCityStates(ConquestQueries& queries) : queries_(queries) {}

// Linux XP2 RVA 0x2391e50
TeamConqueredXCityStates::~TeamConqueredXCityStates() {
    for (auto it = handles_.rbegin(); it != handles_.rend(); ++it)
        if (*it) (*it)();
}

// Linux XP2 RVA 0x2391a60
std::string_view TeamConqueredXCityStates::GetTypeName() {
    return "REQUIREMENT_TEAM_CONQUERED_X_CITY_STATES";
}

// Linux XP2 RVA 0x2391bf0
bool TeamConqueredXCityStates::OnInitialize(const Parameters& parameters) {
    threshold_q8_ = queries_.arguments(parameters).GetNumericValue("CityStatesConquered", 0);
    for (auto& off : handles_) if (off) off();
    auto& signals = queries_.world.cities.grants.game.GetSignals();
    handles_[0] = signals.city_conquered.Subscribe(
        // Linux XP2 RVA 0x2407f80
        [this](Id old, const City* city) { OnCityConquered(old, city); });
    handles_[1] = signals.city_ceded.Subscribe(
        // Linux XP2 RVA 0x2408060
        [this](Id old, const City* city) { OnCityCeded(old, city); });
    handles_[2] = signals.city_returned.Subscribe(
        // Linux XP2 RVA 0x2408140
        [this](Id old, const City* city) { OnCityReturned(old, city); });
    return true;
}

// Linux XP2 RVA 0x2391f40
State TeamConqueredXCityStates::Test() {
    if (!queries_.game_context(GetContext())) return NotMet;
    const auto team = queries_.team(GetSubject());
    const auto& game = queries_.world.cities.grants.game;
    if (!team) return NotMet;
    if (!game.GetWasEverAliveMinorsCount()) return NeverMet;
    const auto* members = game.GetTeamPlayers(*team);
    if (!members) return NotMet;
    std::uint32_t count = 0;
    std::ranges::for_each(*members,
        // Linux XP2 RVA 0x2408150
        [&](Id member) { count += city_transfer::Player{queries_.world, member}.GetNumCapturedCityStates(); });
    return Id(count) >= (threshold_q8_ >> 8) ? Met : NotMet;
}

void TeamConqueredXCityStates::changed(Id old, const City* city) {
    const auto team = queries_.team(GetSubject());
    if (!team || !city || !city_transfer::city_state_origin(queries_.world, *city)) return;
    const auto& game = queries_.world.cities.grants.game;
    if (*team == game.GetTeam(city->GetOwner()) || *team == game.GetTeam(old)) Invalidate();
}

// Linux XP2 RVA 0x2392060
void TeamConqueredXCityStates::OnCityConquered(Id old, const City* city) { changed(old, city); }

// Linux XP2 RVA 0x2392120
void TeamConqueredXCityStates::OnCityCeded(Id old, const City* city) { changed(old, city); }

// Linux XP2 RVA 0x23921e0
void TeamConqueredXCityStates::OnCityReturned(Id old, const City* city) { changed(old, city); }

} // namespace c6::requirements

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerConqueredXCityStates
// XP2 pending 0x237cf30
c6::requirements::PlayerConqueredXCityStates::~PlayerConqueredXCityStates() {
    throw "TODO: reconstruct 0x237cf30";
}
// XP2 pending 0x237cc60
void c6::requirements::PlayerConqueredXCityStates::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x237cc60";
}
// XP2 pending 0x237cc70
void c6::requirements::PlayerConqueredXCityStates::PushTextArguments(GameEffects::LocalizedString & str) const {
    throw "TODO: reconstruct 0x237cc70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::TeamConqueredXCityStates
// XP2 pending 0x2391f20
c6::requirements::TeamConqueredXCityStates::~TeamConqueredXCityStates() {
    throw "TODO: reconstruct 0x2391f20";
}
// XP2 pending 0x2391a70
void c6::requirements::TeamConqueredXCityStates::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2391a70";
}
// XP2 pending 0x2391a80
void c6::requirements::TeamConqueredXCityStates::PushTextArguments(GameEffects::LocalizedString & str) const {
    throw "TODO: reconstruct 0x2391a80";
}
#endif // XP2 scaffold
