#include "Simulation/Score/Player.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameEffects/Requirements/Standing.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Player/Instance.hpp"

#include "FixedPointT.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Player/Stats/Score.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"

#include <cstdlib>

namespace Simulation::Requirements {

StandingRequirement::StandingRequirement(PlayerQueries queries, StandingQueries& data, LeadRule rule)
    : RelationRequirement(std::move(queries), data.relations), data_(data), rule_(rule) {}

namespace {
using Int = std::int32_t;
using Wide = std::int64_t;

// Military strength and population take abs after a 32-bit subtraction.
Int Delta(Int a, Int b) {
    const Int d = static_cast<Int>(static_cast<unsigned>(a) - b);
    return d < 0 ? static_cast<Int>(0u - d) : d;
}

Int FixedDelta(Int a, Int b) {
    return std::abs(static_cast<Int>(static_cast<unsigned>(a) - b) >> 8);
}

Int Scale(Int q8, float factor) {
    const auto multiplier = static_cast<Wide>(factor * 256.0f);
    return static_cast<Int>((q8 * multiplier) >> 8);
}
}

void StandingRequirement::SetThresholds(Int minimum, Int ratio_q8) {
    minimum_ = rule_.minimum_q8.value_or(minimum * 256) >> 8;
    ratio_ = static_cast<float>(rule_.ratio_q8.value_or(ratio_q8)) / 256.0f;
}

bool StandingRequirement::Ratio(float context, float subject) const {
    return ratio_ > 0 ? subject >= context * ratio_ : context >= -(subject * ratio_);
}

GameEffects::RequirementState StandingRequirement::CompareCounts(Int context, Int subject) const {
    if (context <= 0 && subject <= 0) return GameEffects::RequirementState::NotMet;
    return std::abs(Wide{context} - subject) >= minimum_ && Ratio(context, subject) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

GameEffects::RequirementState StandingRequirement::CompareFixed(Int context, Int subject) const {
    if (context <= 0 && subject <= 0) return GameEffects::RequirementState::NotMet;
    if (FixedDelta(context, subject) < minimum_) return GameEffects::RequirementState::NotMet;
    return (ratio_ > 0 ? subject >= Scale(context, ratio_) : context >= Scale(subject, -ratio_))
               ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x251be00
PlayerExplorationLead::PlayerExplorationLead(
    Simulation::Requirements::PlayerQueries queries,
    Simulation::Requirements::StandingQueries& data,
    Simulation::Requirements::LeadRule rule)
    : Simulation::Requirements::StandingRequirement(std::move(queries), data, rule) {}

// Linux XP2 RVA 0x252bd30
PlayerIncomeLead::PlayerIncomeLead(
    Simulation::Requirements::PlayerQueries queries,
    Simulation::Requirements::StandingQueries& data,
    Simulation::Requirements::LeadRule rule)
    : Simulation::Requirements::StandingRequirement(std::move(queries), data, rule) {}

// Linux XP2 RVA 0x2534770
PlayerMilitaryStrengthLead::PlayerMilitaryStrengthLead(
    Simulation::Requirements::PlayerQueries queries,
    Simulation::Requirements::StandingQueries& data,
    Simulation::Requirements::LeadRule rule)
    : Simulation::Requirements::StandingRequirement(std::move(queries), data, rule) {}

// Linux XP2 RVA 0x2539250
PlayerYieldLead::PlayerYieldLead(
    Simulation::Requirements::PlayerQueries queries,
    Simulation::Requirements::StandingQueries& data,
    Simulation::Requirements::LeadRule rule)
    : Simulation::Requirements::StandingRequirement(std::move(queries), data, rule) {}

// Linux XP2 RVA 0x25c0630
PlayerHappinessLead::PlayerHappinessLead(
    Simulation::Requirements::PlayerQueries queries,
    Simulation::Requirements::StandingQueries& data,
    Simulation::Requirements::LeadRule rule)
    : Simulation::Requirements::StandingRequirement(std::move(queries), data, rule) {}

// Linux XP2 RVA 0x25d0120
PlayerPillageLead::PlayerPillageLead(
    Simulation::Requirements::PlayerQueries queries,
    Simulation::Requirements::StandingQueries& data,
    Simulation::Requirements::LeadRule rule)
    : Simulation::Requirements::StandingRequirement(std::move(queries), data, rule) {}

// Linux XP2 RVA 0x25d0930
PlayerPopulationLead::PlayerPopulationLead(
    Simulation::Requirements::PlayerQueries queries,
    Simulation::Requirements::StandingQueries& data,
    Simulation::Requirements::LeadRule rule)
    : Simulation::Requirements::StandingRequirement(std::move(queries), data, rule) {}

// Linux XP2 RVA 0x25d19c0
PlayerTourismLead::PlayerTourismLead(
    Simulation::Requirements::PlayerQueries queries,
    Simulation::Requirements::StandingQueries& data,
    Simulation::Requirements::LeadRule rule)
    : Simulation::Requirements::StandingRequirement(std::move(queries), data, rule) {}

// Linux XP2 RVA 0x262eca0
PlayerDiploVPLead::PlayerDiploVPLead(
    Simulation::Requirements::PlayerQueries queries,
    Simulation::Requirements::StandingQueries& data,
    Simulation::Requirements::LeadRule rule)
    : Simulation::Requirements::StandingRequirement(std::move(queries), data, rule) {}

// Linux XP2 RVA 0x262f4b0
PlayerFavorLead::PlayerFavorLead(
    Simulation::Requirements::PlayerQueries queries,
    Simulation::Requirements::StandingQueries& data,
    Simulation::Requirements::LeadRule rule)
    : Simulation::Requirements::StandingRequirement(std::move(queries), data, rule) {}

// Linux XP2 RVA 0x2517500
PlayerBuiltWonder::PlayerBuiltWonder(
    Simulation::Requirements::PlayerQueries queries,
    Simulation::Requirements::StandingQueries& data,
    Simulation::Requirements::LeadRule rule)
    : Simulation::Requirements::StandingRequirement(std::move(queries), data, rule) {}

// Linux XP2 RVA 0x25bfe00
PlayerGotGreatPerson::PlayerGotGreatPerson(
    Simulation::Requirements::PlayerQueries queries,
    Simulation::Requirements::StandingQueries& data,
    Simulation::Requirements::LeadRule rule)
    : Simulation::Requirements::StandingRequirement(std::move(queries), data, rule) {}

// Linux XP2 RVA 0x25bbba0
PlayerCanEverEarnGreatPersonClass::PlayerCanEverEarnGreatPersonClass(
    Simulation::Requirements::PlayerQueries queries,
    Simulation::Requirements::StandingQueries& data,
    Simulation::Requirements::LeadRule rule)
    : Simulation::Requirements::StandingRequirement(std::move(queries), data, rule) {}

// Linux XP2 RVA 0x25d21c0
PlayerWallThreshold::PlayerWallThreshold(
    Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::StandingQueries& data)
    : Simulation::Requirements::StandingRequirement(std::move(queries), data) {}

// Linux XP2 RVA 0x237e770
bool PlayerExplorationLead::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    SetThresholds(5, 0);
    handles_[0] = world_.started.Subscribe(
        // Linux XP2 RVA 0x2400a50
        [this](const Simulation::Requirements::PlayerView* p) { OnPlayerTurnStart(p); });
    return true;
}

// Linux XP2 RVA 0x237e980
GameEffects::RequirementState PlayerExplorationLead::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return GameEffects::RequirementState::NotMet;
    const Simulation::Requirements::Wide a = data_.visibility(context->player.id).GetNumRevealedHexes();
    const Simulation::Requirements::Wide b = data_.visibility(subject->player.id).GetNumRevealedHexes();
    return (a || b) && std::abs(a - b) >= minimum_ && Ratio(a, b) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x237ea50
void PlayerExplorationLead::OnPlayerTurnStart(const Simulation::Requirements::PlayerView* player) {
    const auto* context = ResolvePlayer(GetContext());
    if (context && player && context->player.id == player->player.id) Invalidate();
}

// Linux XP2 RVA 0x2385990
bool PlayerIncomeLead::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    SetThresholds(5, 0);
    handles_[0] = world_.started.Subscribe(
        // Linux XP2 RVA 0x24040a0
        [this](const Simulation::Requirements::PlayerView* p) { if (p) OnTurnStarted(p); });
    return true;
}

// Linux XP2 RVA 0x2385ba0
GameEffects::RequirementState PlayerIncomeLead::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return GameEffects::RequirementState::NotMet;
    const Int a = data_.stats(context->player.id).treasury.GetLastIncome();
    const Int b = data_.stats(subject->player.id).treasury.GetLastIncome();
    if (Simulation::Requirements::FixedDelta(a, b) < minimum_) return GameEffects::RequirementState::NotMet;
    if (b > 0 && ratio_ > 0 && (a < 0 || b >= Simulation::Requirements::Scale(a, ratio_))) return GameEffects::RequirementState::Met;
    if (a > 0 && ratio_ < 0 && (b < 0 || a >= Simulation::Requirements::Scale(b, -ratio_))) return GameEffects::RequirementState::Met;
    return GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x2385da0
void PlayerIncomeLead::OnTurnStarted(const Simulation::Requirements::PlayerView* player) {
    const auto* context = ResolvePlayer(GetContext());
    if (context && player && context->player.id == player->player.id) Invalidate();
}

// Linux XP2 RVA 0x2387ef0
bool PlayerMilitaryStrengthLead::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    SetThresholds(5, 0);
    handles_[0] = world_.started.Subscribe(
        // Linux XP2 RVA 0x2404c20
        [this](const Simulation::Requirements::PlayerView* p) { OnTurnStarted(p); });
    return true;
}

// Linux XP2 RVA 0x2388160
GameEffects::RequirementState PlayerMilitaryStrengthLead::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return GameEffects::RequirementState::NotMet;
    const Int a = data_.stats(context->player.id).GetMilitaryStrength(rule_.type, false);
    const Int b = data_.stats(subject->player.id).GetMilitaryStrength(rule_.type, false);
    if (a <= 0 && b <= 0) return GameEffects::RequirementState::NotMet;
    return Simulation::Requirements::Delta(a, b) >= minimum_ && Ratio(a, b) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x2388240
void PlayerMilitaryStrengthLead::OnTurnStarted(const Simulation::Requirements::PlayerView* player) {
    const auto* context = ResolvePlayer(GetContext());
    if (context && player && context->player.id == player->player.id) Invalidate();
}

// Linux XP2 RVA 0x2389a50
bool PlayerYieldLead::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    SetThresholds(5, 0);
    handles_[0] = world_.started.Subscribe(
        // Linux XP2 RVA 0x24054e0
        [this](const Simulation::Requirements::PlayerView* p) { if (p) OnTurnStart(p); });
    return true;
}

// Linux XP2 RVA 0x2389c90
GameEffects::RequirementState PlayerYieldLead::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return GameEffects::RequirementState::NotMet;
    const auto& a = data_.stats(context->player.id);
    const auto& b = data_.stats(subject->player.id);
    const auto type = static_cast<std::size_t>(rule_.type);
    if (type >= a.yields_q8.size() || type >= b.yields_q8.size()) return GameEffects::RequirementState::NotMet;
    return CompareFixed(a.GetYield(rule_.type, true), b.GetYield(rule_.type, true));
}

// Linux XP2 RVA 0x2389e10
void PlayerYieldLead::OnTurnStart(const Simulation::Requirements::PlayerView* player) {
    const auto* context = ResolvePlayer(GetContext());
    if (context && player && context->player.id == player->player.id) Invalidate();
}

// Linux XP2 RVA 0x23bb440
bool PlayerHappinessLead::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    SetThresholds(2, 0);
    // Linux XP2 RVA 0x24133b0
    auto changed = [this](const Simulation::WorkerCityID* city, Int, Int, bool) { if (city) OnCityChanged(city); };
    handles_[0] = queries_.signals.building.Subscribe(changed);
    handles_[1] = data_.building_destroyed.Subscribe(changed);
    handles_[2] = data_.building_pillaged.Subscribe(
        // Linux XP2 RVA 0x2413490
        [this](const Simulation::WorkerCityID* city, Int, bool) { if (city) OnCityChanged(city); });
    handles_[3] = data_.district_constructed.Subscribe(
        // Linux XP2 RVA 0x2413570
        [this](const Simulation::WorkerCityID* city, bool) { if (city) OnCityChanged(city); });
    handles_[4] = data_.district_destroyed.Subscribe(
        // Linux XP2 RVA 0x2413660
        [this](const Simulation::WorkerCityID* city) { if (city) OnCityChanged(city); });
    return true;
}

// Linux XP2 RVA 0x23bb900
GameEffects::RequirementState PlayerHappinessLead::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return GameEffects::RequirementState::NotMet;
    if (!context->stats || !subject->stats) return GameEffects::RequirementState::NotMet;
    const Int n = context->stats->GetNumCities(), m = subject->stats->GetNumCities();
    if (!n || !m) return GameEffects::RequirementState::NotMet;
    const auto average = [&](Int player, Int count) {
        const auto total = static_cast<Int>(data_.stats(player).GetOverallHappiness() * 256u);
        return total / count;
    };
    return CompareFixed(average(context->player.id, n), average(subject->player.id, m));
}

// Linux XP2 RVA 0x23bbb20
void PlayerHappinessLead::OnCityChanged(const Simulation::WorkerCityID* city) {
    if (city && Involves(city->owner)) Invalidate();
}

// Linux XP2 RVA 0x23c27f0
bool PlayerPillageLead::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    SetThresholds(5, 332);
    handles_[0] = world_.started.Subscribe(
        // Linux XP2 RVA 0x2416130
        [this](const Simulation::Requirements::PlayerView* p) { OnPlayerTurnStart(p); });
    return true;
}

// Linux XP2 RVA 0x23c2a00
GameEffects::RequirementState PlayerPillageLead::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return GameEffects::RequirementState::NotMet;
    if (!context->stats || !subject->stats) return GameEffects::RequirementState::NotMet;
    return CompareCounts(context->stats->GetNumtTilesPillaged(), subject->stats->GetNumtTilesPillaged());
}

// Linux XP2 RVA 0x23c2ad0
void PlayerPillageLead::OnPlayerTurnStart(const Simulation::Requirements::PlayerView* player) {
    const auto* context = ResolvePlayer(GetContext());
    if (context && player && context->player.id == player->player.id) Invalidate();
}

// Linux XP2 RVA 0x23c2b40
bool PlayerPopulationLead::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    SetThresholds(5, 0);
    handles_[0] = queries_.signals.built.Subscribe(
        // Linux XP2 RVA 0x2416210
        [this](const Simulation::WorkerCityID* city, bool) { if (city) OnPopulationChanged(); });
    handles_[1] = data_.population.Subscribe(
        // Linux XP2 RVA 0x24162f0
        [this](const Simulation::WorkerCityID* city, Int) { if (city) OnPopulationChanged(); });
    return true;
}

// Linux XP2 RVA 0x23c2e00
GameEffects::RequirementState PlayerPopulationLead::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return GameEffects::RequirementState::NotMet;
    if (!context->stats || !subject->stats) return GameEffects::RequirementState::NotMet;
    const Int a = context->stats->GetPopulation(), b = subject->stats->GetPopulation();
    return Simulation::Requirements::Delta(a, b) >= minimum_ && Ratio(a, b) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23c2ec0
void PlayerPopulationLead::OnPopulationChanged() {
    Invalidate();
}

// Linux XP2 RVA 0x23c34c0
bool PlayerTourismLead::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    SetThresholds(100, 332);
    handles_[0] = world_.started.Subscribe(
        // Linux XP2 RVA 0x2416670
        [this](const Simulation::Requirements::PlayerView* p) { OnPlayerTurnStart(p); });
    return true;
}

// Linux XP2 RVA 0x23c36d0
GameEffects::RequirementState PlayerTourismLead::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return GameEffects::RequirementState::NotMet;
    const auto tourism = [&](Int id) {
        const auto* live = data_.tourism.at(id);
        const Int value = live ? live->GetTourism() : data_.tourism_q8(id);
        return static_cast<float>(value) / 256.0f;
    };
    const float a = tourism(context->player.id);
    const float b = tourism(subject->player.id);
    if (a <= 0 && b <= 0) return GameEffects::RequirementState::NotMet;
    return std::abs(static_cast<Simulation::Requirements::Wide>(a) - static_cast<Simulation::Requirements::Wide>(b)) >= minimum_ &&
           Ratio(a, b) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23c37d0
void PlayerTourismLead::OnPlayerTurnStart(const Simulation::Requirements::PlayerView* player) {
    const auto* context = ResolvePlayer(GetContext());
    if (context && player && context->player.id == player->player.id) Invalidate();
}

// Linux XP2 RVA 0x23f2780
bool PlayerDiploVPLead::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    SetThresholds(1, 384);
    handles_[0] = world_.started.Subscribe(
        // Linux XP2 RVA 0x241a520
        [this](const Simulation::Requirements::PlayerView* p) { OnPlayerTurnStart(p); });
    return true;
}

// Linux XP2 RVA 0x23f2990
GameEffects::RequirementState PlayerDiploVPLead::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return GameEffects::RequirementState::NotMet;
    const Int a = data_.stats(context->player.id).GetDiplomaticVictoryPoints().Value().AsInt();
    const Int b = data_.stats(subject->player.id).GetDiplomaticVictoryPoints().Value().AsInt();
    return CompareCounts(a, b);
}

// Linux XP2 RVA 0x23f2aa0
void PlayerDiploVPLead::OnPlayerTurnStart(const Simulation::Requirements::PlayerView* player) {
    const auto* context = ResolvePlayer(GetContext());
    if (context && player && context->player.id == player->player.id) Invalidate();
}

// Linux XP2 RVA 0x23f2b10
bool PlayerFavorLead::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    SetThresholds(10, 332);
    handles_[0] = world_.started.Subscribe(
        // Linux XP2 RVA 0x241a600
        [this](const Simulation::Requirements::PlayerView* p) { OnPlayerTurnStart(p); });
    return true;
}

// Linux XP2 RVA 0x23f2d20
GameEffects::RequirementState PlayerFavorLead::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return GameEffects::RequirementState::NotMet;
    const Int a = Simulation::Stats::GetDiplomaticFavor(data_.stats(context->player.id).congress);
    const Int b = Simulation::Stats::GetDiplomaticFavor(data_.stats(subject->player.id).congress);
    return CompareCounts(a, b);
}

// Linux XP2 RVA 0x23f2e00
void PlayerFavorLead::OnPlayerTurnStart(const Simulation::Requirements::PlayerView* player) {
    const auto* context = ResolvePlayer(GetContext());
    if (context && player && context->player.id == player->player.id) Invalidate();
}

// Linux XP2 RVA 0x237c050
std::string_view PlayerBuiltWonder::GetTypeName() {
    return "REQUIREMENT_PLAYER_BUILT_WONDER";
}

// Linux XP2 RVA 0x23bb0a0
std::string_view PlayerGotGreatPerson::GetTypeName() {
    return "REQUIREMENT_PLAYER_GOT_GREAT_PERSON";
}

// Linux XP2 RVA 0x23b8220
std::string_view PlayerCanEverEarnGreatPersonClass::GetTypeName() {
    return "REQUIREMENT_PLAYER_CAN_EVER_EARN_GREAT_PERSON_CLASS";
}

// Linux XP2 RVA 0x237f960
const char* PlayerHasAtLeastNumMilitaryUnits::GetTypeName() {
    return "REQUIREMENT_PLAYER_HAS_AT_LEAST_NUM_MILITARY_UNITS";
}

// Linux XP2 RVA 0x23c3820
std::string_view PlayerWallThreshold::GetTypeName() {
    return "REQUIREMENT_PLAYER_AVERAGE_WALL_LEVEL_THRESHOLD";
}

// Linux XP2 RVA 0x237c070
bool PlayerBuiltWonder::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    SetThresholds(0, 0);
    handles_[0] = queries_.signals.building.Subscribe(
        // Linux XP2 RVA 0x2400070
        [this](const Simulation::WorkerCityID* city, Int type, Int count, bool) {
            if (!city || !static_cast<std::uint8_t>(count)) return;
            const auto* p = ResolvePlayer(GetContext());
            if (!p || !p->stats) return;
            const auto defs = p->stats->building_definitions;
            if (static_cast<std::size_t>(type) < defs.size() && defs[type].wonder)
                OnBuildingCompleted(*city);
        });
    return true;
}

// Linux XP2 RVA 0x237c220
GameEffects::RequirementState PlayerBuiltWonder::Test() {
    const auto* a = ResolvePlayer(GetContext());
    const auto* b = ResolvePlayer(GetSubject());
    if (!a || !b || !a->stats || !b->stats) return GameEffects::RequirementState::NotMet;
    const Int n = a->stats->GetNumWonders(), m = b->stats->GetNumWonders();
    return (n > 0 || m > 0) && Ratio(n, m) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x237c2d0
void PlayerBuiltWonder::OnBuildingCompleted(const Simulation::WorkerCityID& city) {
    if (Involves(city.owner)) Invalidate();
}

// Linux XP2 RVA 0x23bb0c0
bool PlayerGotGreatPerson::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    SetThresholds(1, 0);
    handles_[0] = data_.great_person.Subscribe(
        // Linux XP2 RVA 0x24132d0
        [this](const Simulation::Requirements::StandingUnit* unit, Int, Int, Int) { if (unit) OnGreatPersonGained(*unit); });
    return true;
}

// Linux XP2 RVA 0x23bb2c0
GameEffects::RequirementState PlayerGotGreatPerson::Test() {
    const auto* a = ResolvePlayer(GetContext());
    const auto* b = ResolvePlayer(GetSubject());
    if (!a || !b || !a->stats || !b->stats) return GameEffects::RequirementState::NotMet;
    const Int n = a->stats->GetNumGreatPeopleEarned(), m = b->stats->GetNumGreatPeopleEarned();
    if ((n <= 0 && m <= 0) || Simulation::Requirements::Delta(n, m) < minimum_) return GameEffects::RequirementState::NotMet;
    return Ratio(n, m) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23bb390
void PlayerGotGreatPerson::OnGreatPersonGained(const Simulation::Requirements::StandingUnit& unit) {
    if (Involves(unit.owner)) Invalidate();
}

// Linux XP2 RVA 0x23b8240
bool PlayerCanEverEarnGreatPersonClass::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    handles_[0] = data_.great_person.Subscribe(
        // Linux XP2 RVA 0x2411ed0
        [this](const Simulation::Requirements::StandingUnit* unit, Int, Int, Int) { OnGreatPersonCreated(unit); });
    return true;
}

// Linux XP2 RVA 0x23b83d0
GameEffects::RequirementState PlayerCanEverEarnGreatPersonClass::Test() {
    const auto* p = ResolvePlayer(GetContext());
    if (!p || !data_.people) return GameEffects::RequirementState::NotMet;
    const auto* points = data_.points.at(p->player.id);
    return points && data_.people->CanEverEarnClass(*points, rule_.type, true) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23b8460
void PlayerCanEverEarnGreatPersonClass::OnGreatPersonCreated(const Simulation::Requirements::StandingUnit* unit) {
    if (unit && unit->person_class == rule_.type) Invalidate();
}

// Linux XP2 RVA 0x237f980
bool PlayerHasAtLeastNumMilitaryUnits::OnInitialize(const RequirementParameters& parameters) {
    const ArgumentProcessor arguments(parameters);
    m_Amount = FixedPointT<8>::AsInt(arguments.GetNumericValue("Amount", 0));
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnUnitCreated.Unsubscribe();
    m_OnUnitDestroyed.Unsubscribe();
    m_OnUnitCreated = signals.unit_created.SubscribeHandle(
        // Linux XP2 RVA 0x2401150
        [this](UnitReference unit, const GameCore::City::Instance*) { OnUnitCreatedOrDestroyed(unit); });
    m_OnUnitDestroyed = signals.unit_destroyed.SubscribeHandle(
        // Linux XP2 RVA 0x2401230
        [this](UnitReference unit) { OnUnitCreatedOrDestroyed(unit); });
    return true;
}

// Linux XP2 RVA 0x237fb40
// Linux XP2 RVA 0x237fbc0
PlayerHasAtLeastNumMilitaryUnits::~PlayerHasAtLeastNumMilitaryUnits() {
    m_OnUnitCreated.Unsubscribe();
    m_OnUnitDestroyed.Unsubscribe();
}

namespace {
const GameCore::Player::Instance* ContextPlayer(const IRequirement::Object& context) {
    auto* object = const_cast<IModifierObject*>(context.get());
    const auto* view = object ? object->QueryInterface<IPlayerInterface>() : nullptr;
    return view ? view->GetPlayer() : nullptr;
}
}

// Linux XP2 RVA 0x237fbe0
GameEffects::RequirementState PlayerHasAtLeastNumMilitaryUnits::Test() {
    const auto* player = ContextPlayer(GetContext());
    const auto* stats = player ? player->GetStats() : nullptr;
    return stats && stats->GetNumCombatUnits() >= m_Amount ? RequirementState::Met : RequirementState::NotMet;
}

// Linux XP2 RVA 0x237fc30
void PlayerHasAtLeastNumMilitaryUnits::OnUnitCreatedOrDestroyed(UnitReference unit) {
    if (!unit || !unit->IsCombat()) return;
    const auto* player = ContextPlayer(GetContext());
    if (player && player->GetID() == unit->GetOwner()) Invalidate();
}

// Linux XP2 RVA 0x23c3840
bool PlayerWallThreshold::OnInitialize(const RequirementParameters& p) {
    const ArgumentProcessor args(p);
    ratio_ = FixedPointT<8>::FromRaw(args.GetNumericValue("AverageWallLevelThreshold", 0)).AsFloat();
    above_ = args.GetBooleanValue("AboveThreshold", true);
    Disconnect();
    auto& signals = p.GameEffects.GetSignals();
    std::weak_ptr<PlayerWallThreshold> weak = std::static_pointer_cast<PlayerWallThreshold>(shared_from_this());
    // Linux XP2 RVA 0x23c4060 0x2416790 0x23c40b0 (copy, move, destructor)
    // Linux XP2 RVA 0x24167d0
    auto city_built = [weak](GameCore::City::Instance* city, bool) {
        if (auto self = weak.lock()) self->OnCityBuilt(city);
    };
    // Linux XP2 RVA 0x23c40c0 0x2416930 0x23c4110 (copy, move, destructor)
    // Linux XP2 RVA 0x2416970
    auto city_destroyed = [weak](const GameCore::City::Instance* city) {
        if (auto self = weak.lock(); self && city) self->OnCityDestroyed(city);
    };
    // Linux XP2 RVA 0x23c4120 0x2416ad0 0x23c4170 (copy, move, destructor)
    // Linux XP2 RVA 0x2416b10
    auto building_constructed = [weak](const GameCore::City::Instance* city, Int type, Int count, bool) {
        if (auto self = weak.lock(); self && city) self->OnBuildingConstructed(city, type, count, false);
    };
    // Linux XP2 RVA 0x23c4180 0x2416c70 0x23c41d0 (copy, move, destructor)
    // Linux XP2 RVA 0x2416cb0
    auto building_destroyed = [weak](const GameCore::City::Instance* city, Int type, Int count, bool) {
        if (auto self = weak.lock(); self && city) self->OnBuildingDestroyed(city, type, count, false);
    };
    // Linux XP2 RVA 0x23c41e0 0x2416e10 0x23c4230 (copy, move, destructor)
    // Linux XP2 RVA 0x2416e50
    auto building_pillage_changed = [weak](const GameCore::City::Instance* city, Int type, bool) {
        if (auto self = weak.lock(); self && city) self->OnBuildingPillageChanged(city, type, false);
    };

    handles_[0] = signals.city_built.Subscribe(std::move(city_built));
    handles_[1] = signals.city_destroyed.Subscribe(std::move(city_destroyed));
    handles_[2] = signals.building_constructed.Subscribe(std::move(building_constructed));
    handles_[3] = signals.building_destroyed.Subscribe(std::move(building_destroyed));
    handles_[4] = signals.building_pillage_changed.Subscribe(std::move(building_pillage_changed));
    return true;
}

// Linux XP2 RVA 0x23c4350
GameEffects::RequirementState PlayerWallThreshold::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject || !subject->stats) return GameEffects::RequirementState::NotMet;
    const Int cities = subject->stats->GetNumCities();
    Int types = 0, available = 0, built = 0;
    for (const auto& row : data_.walls) {
        if (row.hit_points.value_or(0) <= 0) continue;
        bool unlocked = row.civic == -1 || (context->culture && queries_.civics &&
            context->culture->HasCivic(*queries_.civics, row.civic));
        if (unlocked && row.tech != -1)
            unlocked = context->techs && queries_.technologies &&
                context->techs->HasTech(*queries_.technologies, row.tech);
        // The subject's buildings count even when the context lacks the prerequisite.
        for (const auto& city : subject->stats->cities)
            if (city.buildings.HasBuilding(row.building)) ++built;
        ++types;
        available += unlocked;
    }
    if (cities <= 0 || types <= 0 || available <= 0) return GameEffects::RequirementState::NotMet;
    const auto product = [](Int x, Int y) { return static_cast<Int>(static_cast<std::uint32_t>(x) * y); };
    const float level = static_cast<float>(product(types, built)) / product(available, cities);
    return (above_ ? level > ratio_ : level < ratio_) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

void PlayerWallThreshold::Changed(const GameCore::City::Instance* city) {
    const auto* subject = ResolvePlayer(GetSubject());
    if (city && subject && subject->player.id == city->GetOwner()) Invalidate();
}

// Linux XP2 RVA 0x23c45d0
void PlayerWallThreshold::OnCityBuilt(GameCore::City::Instance* city) {
    Changed(city);
}

// Linux XP2 RVA 0x23c4620
void PlayerWallThreshold::OnCityDestroyed(const GameCore::City::Instance* city) {
    Changed(city);
}

// Linux XP2 RVA 0x23c4670
void PlayerWallThreshold::OnBuildingConstructed(const GameCore::City::Instance* city, Int, Int, bool) {
    Changed(city);
}

// Linux XP2 RVA 0x23c46c0
void PlayerWallThreshold::OnBuildingDestroyed(const GameCore::City::Instance* city, Int, Int, bool) {
    Changed(city);
}

// Linux XP2 RVA 0x23c4710
void PlayerWallThreshold::OnBuildingPillageChanged(const GameCore::City::Instance* city, Int, bool) {
    Changed(city);
}

// Linux XP2 RVA 0x237c060
void PlayerBuiltWonder::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23b8230
void PlayerCanEverEarnGreatPersonClass::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23f2760
const char* PlayerDiploVPLead::GetTypeName() { return "REQUIREMENT_PLAYER_DIPLO_VP_LEAD"; }

// Linux XP2 RVA 0x23f2770
void PlayerDiploVPLead::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x237e750
const char* PlayerExplorationLead::GetTypeName() { return "REQUIREMENT_PLAYER_EXPLORATION_LEAD"; }

// Linux XP2 RVA 0x237e760
void PlayerExplorationLead::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23f2af0
const char* PlayerFavorLead::GetTypeName() { return "REQUIREMENT_PLAYER_FAVOR_LEAD"; }

// Linux XP2 RVA 0x23f2b00
void PlayerFavorLead::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23bb0b0
void PlayerGotGreatPerson::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23bb420
const char* PlayerHappinessLead::GetTypeName() { return "REQUIREMENT_PLAYER_HAPPINESS_LEAD"; }

// Linux XP2 RVA 0x23bb430
void PlayerHappinessLead::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x237f970
void PlayerHasAtLeastNumMilitaryUnits::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2385970
const char* PlayerIncomeLead::GetTypeName() { return "REQUIREMENT_PLAYER_INCOME_LEAD"; }

// Linux XP2 RVA 0x2385980
void PlayerIncomeLead::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2387ed0
const char* PlayerMilitaryStrengthLead::GetTypeName() { return "REQUIREMENT_PLAYER_MILITARY_STRENGTH_LEAD"; }

// Linux XP2 RVA 0x2387ee0
void PlayerMilitaryStrengthLead::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23c27d0
const char* PlayerPillageLead::GetTypeName() { return "REQUIREMENT_PLAYER_PILLAGE_LEAD"; }

// Linux XP2 RVA 0x23c27e0
void PlayerPillageLead::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23c2b20
const char* PlayerPopulationLead::GetTypeName() { return "REQUIREMENT_PLAYER_POPULATION_LEAD"; }

// Linux XP2 RVA 0x23c2b30
void PlayerPopulationLead::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23c34a0
const char* PlayerTourismLead::GetTypeName() { return "REQUIREMENT_PLAYER_TOURISM_LEAD"; }

// Linux XP2 RVA 0x23c34b0
void PlayerTourismLead::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23c3830
void PlayerWallThreshold::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2389a30
const char* PlayerYieldLead::GetTypeName() { return "REQUIREMENT_PLAYER_YIELD_LEAD"; }

// Linux XP2 RVA 0x2389a40
void PlayerYieldLead::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Requirements
