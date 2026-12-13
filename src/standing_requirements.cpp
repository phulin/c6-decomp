#include "c6/standing_requirements.hpp"

#include "c6/civics.hpp"
#include "c6/great_people.hpp"
#include "c6/score.hpp"
#include "c6/stats.hpp"
#include "c6/tourism.hpp"
#include "c6/visibility.hpp"

#include <cstdlib>

namespace c6::requirements {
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

State StandingRequirement::CompareCounts(Int context, Int subject) const {
    if (context <= 0 && subject <= 0) return NotMet;
    return std::abs(Wide{context} - subject) >= minimum_ && Ratio(context, subject) ? Met : NotMet;
}

State StandingRequirement::CompareFixed(Int context, Int subject) const {
    if (context <= 0 && subject <= 0) return NotMet;
    if (FixedDelta(context, subject) < minimum_) return NotMet;
    return (ratio_ > 0 ? subject >= Scale(context, ratio_) : context >= Scale(subject, -ratio_))
               ? Met : NotMet;
}

// Linux XP2 RVA 0x237e770
bool PlayerExplorationLead::OnInitialize(const Parameters&) {
    Disconnect();
    SetThresholds(5, 0);
    handles_[0] = world_.started.Subscribe(
        // Linux XP2 RVA 0x2400a50
        [this](const PlayerView* p) { OnPlayerTurnStart(p); });
    return true;
}

// Linux XP2 RVA 0x237e980
State PlayerExplorationLead::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return NotMet;
    const Wide a = data_.visibility(context->player.id).GetNumRevealedHexes();
    const Wide b = data_.visibility(subject->player.id).GetNumRevealedHexes();
    return (a || b) && std::abs(a - b) >= minimum_ && Ratio(a, b) ? Met : NotMet;
}

// Linux XP2 RVA 0x237ea50
void PlayerExplorationLead::OnPlayerTurnStart(const PlayerView* player) {
    const auto* context = ResolvePlayer(GetContext());
    if (context && player && context->player.id == player->player.id) Invalidate();
}

// Linux XP2 RVA 0x2385990
bool PlayerIncomeLead::OnInitialize(const Parameters&) {
    Disconnect();
    SetThresholds(5, 0);
    handles_[0] = world_.started.Subscribe(
        // Linux XP2 RVA 0x24040a0
        [this](const PlayerView* p) { if (p) OnTurnStarted(p); });
    return true;
}

// Linux XP2 RVA 0x2385ba0
State PlayerIncomeLead::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return NotMet;
    const Int a = data_.stats(context->player.id).treasury.GetLastIncome();
    const Int b = data_.stats(subject->player.id).treasury.GetLastIncome();
    if (FixedDelta(a, b) < minimum_) return NotMet;
    if (b > 0 && ratio_ > 0 && (a < 0 || b >= Scale(a, ratio_))) return Met;
    if (a > 0 && ratio_ < 0 && (b < 0 || a >= Scale(b, -ratio_))) return Met;
    return NotMet;
}

// Linux XP2 RVA 0x2385da0
void PlayerIncomeLead::OnTurnStarted(const PlayerView* player) {
    const auto* context = ResolvePlayer(GetContext());
    if (context && player && context->player.id == player->player.id) Invalidate();
}

// Linux XP2 RVA 0x2387ef0
bool PlayerMilitaryStrengthLead::OnInitialize(const Parameters&) {
    Disconnect();
    SetThresholds(5, 0);
    handles_[0] = world_.started.Subscribe(
        // Linux XP2 RVA 0x2404c20
        [this](const PlayerView* p) { OnTurnStarted(p); });
    return true;
}

// Linux XP2 RVA 0x2388160
State PlayerMilitaryStrengthLead::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return NotMet;
    const Int a = data_.stats(context->player.id).GetMilitaryStrength(rule_.type, false);
    const Int b = data_.stats(subject->player.id).GetMilitaryStrength(rule_.type, false);
    if (a <= 0 && b <= 0) return NotMet;
    return Delta(a, b) >= minimum_ && Ratio(a, b) ? Met : NotMet;
}

// Linux XP2 RVA 0x2388240
void PlayerMilitaryStrengthLead::OnTurnStarted(const PlayerView* player) {
    const auto* context = ResolvePlayer(GetContext());
    if (context && player && context->player.id == player->player.id) Invalidate();
}

// Linux XP2 RVA 0x2389a50
bool PlayerYieldLead::OnInitialize(const Parameters&) {
    Disconnect();
    SetThresholds(5, 0);
    handles_[0] = world_.started.Subscribe(
        // Linux XP2 RVA 0x24054e0
        [this](const PlayerView* p) { if (p) OnTurnStart(p); });
    return true;
}

// Linux XP2 RVA 0x2389c90
State PlayerYieldLead::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return NotMet;
    const auto& a = data_.stats(context->player.id);
    const auto& b = data_.stats(subject->player.id);
    const auto type = static_cast<std::size_t>(rule_.type);
    if (type >= a.yields_q8.size() || type >= b.yields_q8.size()) return NotMet;
    return CompareFixed(a.GetYield(rule_.type, true), b.GetYield(rule_.type, true));
}

// Linux XP2 RVA 0x2389e10
void PlayerYieldLead::OnTurnStart(const PlayerView* player) {
    const auto* context = ResolvePlayer(GetContext());
    if (context && player && context->player.id == player->player.id) Invalidate();
}

// Linux XP2 RVA 0x23bb440
bool PlayerHappinessLead::OnInitialize(const Parameters&) {
    Disconnect();
    SetThresholds(2, 0);
    // Linux XP2 RVA 0x24133b0
    auto changed = [this](const WorkerCityID* city, Int, Int, bool) { if (city) OnCityChanged(city); };
    handles_[0] = queries_.signals.building.Subscribe(changed);
    handles_[1] = data_.building_destroyed.Subscribe(changed);
    handles_[2] = data_.building_pillaged.Subscribe(
        // Linux XP2 RVA 0x2413490
        [this](const WorkerCityID* city, Int, bool) { if (city) OnCityChanged(city); });
    handles_[3] = data_.district_constructed.Subscribe(
        // Linux XP2 RVA 0x2413570
        [this](const WorkerCityID* city, bool) { if (city) OnCityChanged(city); });
    handles_[4] = data_.district_destroyed.Subscribe(
        // Linux XP2 RVA 0x2413660
        [this](const WorkerCityID* city) { if (city) OnCityChanged(city); });
    return true;
}

// Linux XP2 RVA 0x23bb900
State PlayerHappinessLead::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return NotMet;
    if (!context->stats || !subject->stats) return NotMet;
    const Int n = context->stats->GetNumCities(), m = subject->stats->GetNumCities();
    if (!n || !m) return NotMet;
    const auto average = [&](Int player, Int count) {
        const auto total = static_cast<Int>(data_.stats(player).GetOverallHappiness() * 256u);
        return total / count;
    };
    return CompareFixed(average(context->player.id, n), average(subject->player.id, m));
}

// Linux XP2 RVA 0x23bbb20
void PlayerHappinessLead::OnCityChanged(const WorkerCityID* city) {
    if (city && Involves(city->owner)) Invalidate();
}

// Linux XP2 RVA 0x23c27f0
bool PlayerPillageLead::OnInitialize(const Parameters&) {
    Disconnect();
    SetThresholds(5, 332);
    handles_[0] = world_.started.Subscribe(
        // Linux XP2 RVA 0x2416130
        [this](const PlayerView* p) { OnPlayerTurnStart(p); });
    return true;
}

// Linux XP2 RVA 0x23c2a00
State PlayerPillageLead::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return NotMet;
    if (!context->stats || !subject->stats) return NotMet;
    return CompareCounts(context->stats->GetNumtTilesPillaged(), subject->stats->GetNumtTilesPillaged());
}

// Linux XP2 RVA 0x23c2ad0
void PlayerPillageLead::OnPlayerTurnStart(const PlayerView* player) {
    const auto* context = ResolvePlayer(GetContext());
    if (context && player && context->player.id == player->player.id) Invalidate();
}

// Linux XP2 RVA 0x23c2b40
bool PlayerPopulationLead::OnInitialize(const Parameters&) {
    Disconnect();
    SetThresholds(5, 0);
    handles_[0] = queries_.signals.built.Subscribe(
        // Linux XP2 RVA 0x2416210
        [this](const WorkerCityID* city, bool) { if (city) OnPopulationChanged(); });
    handles_[1] = data_.population.Subscribe(
        // Linux XP2 RVA 0x24162f0
        [this](const WorkerCityID* city, Int) { if (city) OnPopulationChanged(); });
    return true;
}

// Linux XP2 RVA 0x23c2e00
State PlayerPopulationLead::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return NotMet;
    if (!context->stats || !subject->stats) return NotMet;
    const Int a = context->stats->GetPopulation(), b = subject->stats->GetPopulation();
    return Delta(a, b) >= minimum_ && Ratio(a, b) ? Met : NotMet;
}

// Linux XP2 RVA 0x23c2ec0
void PlayerPopulationLead::OnPopulationChanged() {
    Invalidate();
}

// Linux XP2 RVA 0x23c34c0
bool PlayerTourismLead::OnInitialize(const Parameters&) {
    Disconnect();
    SetThresholds(100, 332);
    handles_[0] = world_.started.Subscribe(
        // Linux XP2 RVA 0x2416670
        [this](const PlayerView* p) { OnPlayerTurnStart(p); });
    return true;
}

// Linux XP2 RVA 0x23c36d0
State PlayerTourismLead::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return NotMet;
    const auto tourism = [&](Int id) {
        const auto* live = data_.tourism.at(id);
        const Int value = live ? live->GetTourism() : data_.tourism_q8(id);
        return static_cast<float>(value) / 256.0f;
    };
    const float a = tourism(context->player.id);
    const float b = tourism(subject->player.id);
    if (a <= 0 && b <= 0) return NotMet;
    return std::abs(static_cast<Wide>(a) - static_cast<Wide>(b)) >= minimum_ &&
           Ratio(a, b) ? Met : NotMet;
}

// Linux XP2 RVA 0x23c37d0
void PlayerTourismLead::OnPlayerTurnStart(const PlayerView* player) {
    const auto* context = ResolvePlayer(GetContext());
    if (context && player && context->player.id == player->player.id) Invalidate();
}

// Linux XP2 RVA 0x23f2780
bool PlayerDiploVPLead::OnInitialize(const Parameters&) {
    Disconnect();
    SetThresholds(1, 384);
    handles_[0] = world_.started.Subscribe(
        // Linux XP2 RVA 0x241a520
        [this](const PlayerView* p) { OnPlayerTurnStart(p); });
    return true;
}

// Linux XP2 RVA 0x23f2990
State PlayerDiploVPLead::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return NotMet;
    const Int a = data_.stats(context->player.id).GetDiplomaticVictoryPoints() >> 8;
    const Int b = data_.stats(subject->player.id).GetDiplomaticVictoryPoints() >> 8;
    return CompareCounts(a, b);
}

// Linux XP2 RVA 0x23f2aa0
void PlayerDiploVPLead::OnPlayerTurnStart(const PlayerView* player) {
    const auto* context = ResolvePlayer(GetContext());
    if (context && player && context->player.id == player->player.id) Invalidate();
}

// Linux XP2 RVA 0x23f2b10
bool PlayerFavorLead::OnInitialize(const Parameters&) {
    Disconnect();
    SetThresholds(10, 332);
    handles_[0] = world_.started.Subscribe(
        // Linux XP2 RVA 0x241a600
        [this](const PlayerView* p) { OnPlayerTurnStart(p); });
    return true;
}

// Linux XP2 RVA 0x23f2d20
State PlayerFavorLead::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return NotMet;
    const Int a = stats::GetDiplomaticFavor(data_.stats(context->player.id).congress);
    const Int b = stats::GetDiplomaticFavor(data_.stats(subject->player.id).congress);
    return CompareCounts(a, b);
}

// Linux XP2 RVA 0x23f2e00
void PlayerFavorLead::OnPlayerTurnStart(const PlayerView* player) {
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
std::string_view PlayerHasAtLeastNumMilitaryUnits::GetTypeName() {
    return "REQUIREMENT_PLAYER_HAS_AT_LEAST_NUM_MILITARY_UNITS";
}

// Linux XP2 RVA 0x23c3820
std::string_view PlayerWallThreshold::GetTypeName() {
    return "REQUIREMENT_PLAYER_AVERAGE_WALL_LEVEL_THRESHOLD";
}

// Linux XP2 RVA 0x237c070
bool PlayerBuiltWonder::OnInitialize(const Parameters&) {
    Disconnect();
    SetThresholds(0, 0);
    handles_[0] = queries_.signals.building.Subscribe(
        // Linux XP2 RVA 0x2400070
        [this](const WorkerCityID* city, Int type, Int count, bool) {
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
State PlayerBuiltWonder::Test() {
    const auto* a = ResolvePlayer(GetContext());
    const auto* b = ResolvePlayer(GetSubject());
    if (!a || !b || !a->stats || !b->stats) return NotMet;
    const Int n = a->stats->GetNumWonders(), m = b->stats->GetNumWonders();
    return (n > 0 || m > 0) && Ratio(n, m) ? Met : NotMet;
}

// Linux XP2 RVA 0x237c2d0
void PlayerBuiltWonder::OnBuildingCompleted(const WorkerCityID& city) {
    if (Involves(city.owner)) Invalidate();
}

// Linux XP2 RVA 0x23bb0c0
bool PlayerGotGreatPerson::OnInitialize(const Parameters&) {
    Disconnect();
    SetThresholds(1, 0);
    handles_[0] = data_.great_person.Subscribe(
        // Linux XP2 RVA 0x24132d0
        [this](const StandingUnit* unit, Int, Int, Int) { if (unit) OnGreatPersonGained(*unit); });
    return true;
}

// Linux XP2 RVA 0x23bb2c0
State PlayerGotGreatPerson::Test() {
    const auto* a = ResolvePlayer(GetContext());
    const auto* b = ResolvePlayer(GetSubject());
    if (!a || !b || !a->stats || !b->stats) return NotMet;
    const Int n = a->stats->GetNumGreatPeopleEarned(), m = b->stats->GetNumGreatPeopleEarned();
    if ((n <= 0 && m <= 0) || Delta(n, m) < minimum_) return NotMet;
    return Ratio(n, m) ? Met : NotMet;
}

// Linux XP2 RVA 0x23bb390
void PlayerGotGreatPerson::OnGreatPersonGained(const StandingUnit& unit) {
    if (Involves(unit.owner)) Invalidate();
}

// Linux XP2 RVA 0x23b8240
bool PlayerCanEverEarnGreatPersonClass::OnInitialize(const Parameters&) {
    Disconnect();
    handles_[0] = data_.great_person.Subscribe(
        // Linux XP2 RVA 0x2411ed0
        [this](const StandingUnit* unit, Int, Int, Int) { OnGreatPersonCreated(unit); });
    return true;
}

// Linux XP2 RVA 0x23b83d0
State PlayerCanEverEarnGreatPersonClass::Test() {
    const auto* p = ResolvePlayer(GetContext());
    if (!p || !data_.people) return NotMet;
    const auto* points = data_.points.at(p->player.id);
    return points && data_.people->CanEverEarnClass(*points, rule_.type, true) ? Met : NotMet;
}

// Linux XP2 RVA 0x23b8460
void PlayerCanEverEarnGreatPersonClass::OnGreatPersonCreated(const StandingUnit* unit) {
    if (unit && unit->person_class == rule_.type) Invalidate();
}

// Linux XP2 RVA 0x237f980
bool PlayerHasAtLeastNumMilitaryUnits::OnInitialize(const Parameters&) {
    Disconnect();
    SetThresholds(0, 0);
    handles_[0] = data_.created.Subscribe(
        // Linux XP2 RVA 0x2401150
        [this](const StandingUnit* unit, const WorkerCityID*) { OnUnitCreatedOrDestroyed(unit); });
    handles_[1] = data_.destroyed.Subscribe(
        // Linux XP2 RVA 0x2401230
        [this](const StandingUnit* unit) { OnUnitCreatedOrDestroyed(unit); });
    return true;
}

// Linux XP2 RVA 0x237fbe0
State PlayerHasAtLeastNumMilitaryUnits::Test() {
    const auto* p = ResolvePlayer(GetContext());
    return p && data_.stats(p->player.id).GetNumCombatUnits() >= minimum_ ? Met : NotMet;
}

// Linux XP2 RVA 0x237fc30
void PlayerHasAtLeastNumMilitaryUnits::OnUnitCreatedOrDestroyed(const StandingUnit* unit) {
    if (!unit || !unit->combat) return;
    const auto* p = ResolvePlayer(GetContext());
    if (p && p->player.id == unit->owner) Invalidate();
}

// Linux XP2 RVA 0x23c3840
bool PlayerWallThreshold::OnInitialize(const Parameters&) {
    Disconnect();
    SetThresholds(0, 0);
    const std::weak_ptr<PlayerWallThreshold> weak =
        std::static_pointer_cast<PlayerWallThreshold>(shared_from_this());
    handles_[0] = queries_.signals.built.Subscribe(
        // Linux XP2 RVA 0x24167d0
        [weak](const WorkerCityID* city, bool) {
            if (auto self = weak.lock()) self->OnCityBuilt(city);
        });
    handles_[1] = queries_.signals.destroyed.Subscribe(
        // Linux XP2 RVA 0x2416970
        [weak](const WorkerCityID* city) {
            if (auto self = weak.lock(); city && self) self->OnCityDestroyed(city);
        });
    handles_[2] = queries_.signals.building.Subscribe(
        // Linux XP2 RVA 0x2416b10
        [weak](const WorkerCityID* city, Int type, Int count, bool) {
            if (auto self = weak.lock(); city && self) self->OnBuildingConstructed(city, type, count, false);
        });
    handles_[3] = data_.building_destroyed.Subscribe(
        // Linux XP2 RVA 0x2416cb0
        [weak](const WorkerCityID* city, Int type, Int count, bool) {
            if (auto self = weak.lock(); city && self) self->OnBuildingDestroyed(city, type, count, false);
        });
    handles_[4] = data_.building_pillaged.Subscribe(
        // Linux XP2 RVA 0x2416e50
        [weak](const WorkerCityID* city, Int type, bool) {
            if (auto self = weak.lock(); city && self) self->OnBuildingPillageChanged(city, type, false);
        });
    return true;
}

// Linux XP2 RVA 0x23c4350
State PlayerWallThreshold::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject || !subject->stats) return NotMet;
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
    if (cities <= 0 || types <= 0 || available <= 0) return NotMet;
    const auto product = [](Int x, Int y) { return static_cast<Int>(static_cast<std::uint32_t>(x) * y); };
    const float level = static_cast<float>(product(types, built)) / product(available, cities);
    return (above_ ? level > ratio_ : level < ratio_) ? Met : NotMet;
}

void PlayerWallThreshold::Changed(const WorkerCityID* city) {
    const auto* subject = ResolvePlayer(GetSubject());
    if (city && subject && subject->player.id == city->owner) Invalidate();
}

// Linux XP2 RVA 0x23c45d0
void PlayerWallThreshold::OnCityBuilt(const WorkerCityID* city) {
    Changed(city);
}

// Linux XP2 RVA 0x23c4620
void PlayerWallThreshold::OnCityDestroyed(const WorkerCityID* city) {
    Changed(city);
}

// Linux XP2 RVA 0x23c4670
void PlayerWallThreshold::OnBuildingConstructed(const WorkerCityID* city, Int, Int, bool) {
    Changed(city);
}

// Linux XP2 RVA 0x23c46c0
void PlayerWallThreshold::OnBuildingDestroyed(const WorkerCityID* city, Int, Int, bool) {
    Changed(city);
}

// Linux XP2 RVA 0x23c4710
void PlayerWallThreshold::OnBuildingPillageChanged(const WorkerCityID* city, Int, bool) {
    Changed(city);
}

} // namespace c6::requirements

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerBuiltWonder
// XP2 pending 0x2517500
c6::requirements::PlayerBuiltWonder::PlayerBuiltWonder() {
    throw "TODO: reconstruct 0x2517500";
}
// XP2 pending 0x237c1a0
c6::requirements::PlayerBuiltWonder::~PlayerBuiltWonder() {
    throw "TODO: reconstruct 0x237c1a0";
}
// XP2 pending 0x237c200
c6::requirements::PlayerBuiltWonder::~PlayerBuiltWonder() {
    throw "TODO: reconstruct 0x237c200";
}
// XP2 pending 0x237c060
void c6::requirements::PlayerBuiltWonder::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x237c060";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerCanEverEarnGreatPersonClass
// XP2 pending 0x25bbba0
c6::requirements::PlayerCanEverEarnGreatPersonClass::PlayerCanEverEarnGreatPersonClass() {
    throw "TODO: reconstruct 0x25bbba0";
}
// XP2 pending 0x23b8350
c6::requirements::PlayerCanEverEarnGreatPersonClass::~PlayerCanEverEarnGreatPersonClass() {
    throw "TODO: reconstruct 0x23b8350";
}
// XP2 pending 0x23b83b0
c6::requirements::PlayerCanEverEarnGreatPersonClass::~PlayerCanEverEarnGreatPersonClass() {
    throw "TODO: reconstruct 0x23b83b0";
}
// XP2 pending 0x23b8230
void c6::requirements::PlayerCanEverEarnGreatPersonClass::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23b8230";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerDiploVPLead
// XP2 pending 0x262eca0
c6::requirements::PlayerDiploVPLead::PlayerDiploVPLead() {
    throw "TODO: reconstruct 0x262eca0";
}
// XP2 pending 0x23f2910
c6::requirements::PlayerDiploVPLead::~PlayerDiploVPLead() {
    throw "TODO: reconstruct 0x23f2910";
}
// XP2 pending 0x23f2970
c6::requirements::PlayerDiploVPLead::~PlayerDiploVPLead() {
    throw "TODO: reconstruct 0x23f2970";
}
// XP2 pending 0x23f2760
const char * c6::requirements::PlayerDiploVPLead::GetTypeName() {
    throw "TODO: reconstruct 0x23f2760";
}
// XP2 pending 0x23f2770
void c6::requirements::PlayerDiploVPLead::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23f2770";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerExplorationLead
// XP2 pending 0x251be00
c6::requirements::PlayerExplorationLead::PlayerExplorationLead() {
    throw "TODO: reconstruct 0x251be00";
}
// XP2 pending 0x237e900
c6::requirements::PlayerExplorationLead::~PlayerExplorationLead() {
    throw "TODO: reconstruct 0x237e900";
}
// XP2 pending 0x237e960
c6::requirements::PlayerExplorationLead::~PlayerExplorationLead() {
    throw "TODO: reconstruct 0x237e960";
}
// XP2 pending 0x237e750
const char * c6::requirements::PlayerExplorationLead::GetTypeName() {
    throw "TODO: reconstruct 0x237e750";
}
// XP2 pending 0x237e760
void c6::requirements::PlayerExplorationLead::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x237e760";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerFavorLead
// XP2 pending 0x262f4b0
c6::requirements::PlayerFavorLead::PlayerFavorLead() {
    throw "TODO: reconstruct 0x262f4b0";
}
// XP2 pending 0x23f2ca0
c6::requirements::PlayerFavorLead::~PlayerFavorLead() {
    throw "TODO: reconstruct 0x23f2ca0";
}
// XP2 pending 0x23f2d00
c6::requirements::PlayerFavorLead::~PlayerFavorLead() {
    throw "TODO: reconstruct 0x23f2d00";
}
// XP2 pending 0x23f2af0
const char * c6::requirements::PlayerFavorLead::GetTypeName() {
    throw "TODO: reconstruct 0x23f2af0";
}
// XP2 pending 0x23f2b00
void c6::requirements::PlayerFavorLead::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23f2b00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerGotGreatPerson
// XP2 pending 0x25bfe00
c6::requirements::PlayerGotGreatPerson::PlayerGotGreatPerson() {
    throw "TODO: reconstruct 0x25bfe00";
}
// XP2 pending 0x23bb240
c6::requirements::PlayerGotGreatPerson::~PlayerGotGreatPerson() {
    throw "TODO: reconstruct 0x23bb240";
}
// XP2 pending 0x23bb2a0
c6::requirements::PlayerGotGreatPerson::~PlayerGotGreatPerson() {
    throw "TODO: reconstruct 0x23bb2a0";
}
// XP2 pending 0x23bb0b0
void c6::requirements::PlayerGotGreatPerson::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23bb0b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHappinessLead
// XP2 pending 0x25c0630
c6::requirements::PlayerHappinessLead::PlayerHappinessLead() {
    throw "TODO: reconstruct 0x25c0630";
}
// XP2 pending 0x23bb7f0
c6::requirements::PlayerHappinessLead::~PlayerHappinessLead() {
    throw "TODO: reconstruct 0x23bb7f0";
}
// XP2 pending 0x23bb8e0
c6::requirements::PlayerHappinessLead::~PlayerHappinessLead() {
    throw "TODO: reconstruct 0x23bb8e0";
}
// XP2 pending 0x23bb420
const char * c6::requirements::PlayerHappinessLead::GetTypeName() {
    throw "TODO: reconstruct 0x23bb420";
}
// XP2 pending 0x23bb430
void c6::requirements::PlayerHappinessLead::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23bb430";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasAtLeastNumMilitaryUnits
// XP2 pending 0x251f4b0
c6::requirements::PlayerHasAtLeastNumMilitaryUnits::PlayerHasAtLeastNumMilitaryUnits() {
    throw "TODO: reconstruct 0x251f4b0";
}
// XP2 pending 0x237fb40
c6::requirements::PlayerHasAtLeastNumMilitaryUnits::~PlayerHasAtLeastNumMilitaryUnits() {
    throw "TODO: reconstruct 0x237fb40";
}
// XP2 pending 0x237fbc0
c6::requirements::PlayerHasAtLeastNumMilitaryUnits::~PlayerHasAtLeastNumMilitaryUnits() {
    throw "TODO: reconstruct 0x237fbc0";
}
// XP2 pending 0x237f970
void c6::requirements::PlayerHasAtLeastNumMilitaryUnits::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x237f970";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIncomeLead
// XP2 pending 0x252bd30
c6::requirements::PlayerIncomeLead::PlayerIncomeLead() {
    throw "TODO: reconstruct 0x252bd30";
}
// XP2 pending 0x2385b20
c6::requirements::PlayerIncomeLead::~PlayerIncomeLead() {
    throw "TODO: reconstruct 0x2385b20";
}
// XP2 pending 0x2385b80
c6::requirements::PlayerIncomeLead::~PlayerIncomeLead() {
    throw "TODO: reconstruct 0x2385b80";
}
// XP2 pending 0x2385970
const char * c6::requirements::PlayerIncomeLead::GetTypeName() {
    throw "TODO: reconstruct 0x2385970";
}
// XP2 pending 0x2385980
void c6::requirements::PlayerIncomeLead::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2385980";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerMilitaryStrengthLead
// XP2 pending 0x2534770
c6::requirements::PlayerMilitaryStrengthLead::PlayerMilitaryStrengthLead() {
    throw "TODO: reconstruct 0x2534770";
}
// XP2 pending 0x23880e0
c6::requirements::PlayerMilitaryStrengthLead::~PlayerMilitaryStrengthLead() {
    throw "TODO: reconstruct 0x23880e0";
}
// XP2 pending 0x2388140
c6::requirements::PlayerMilitaryStrengthLead::~PlayerMilitaryStrengthLead() {
    throw "TODO: reconstruct 0x2388140";
}
// XP2 pending 0x2387ed0
const char * c6::requirements::PlayerMilitaryStrengthLead::GetTypeName() {
    throw "TODO: reconstruct 0x2387ed0";
}
// XP2 pending 0x2387ee0
void c6::requirements::PlayerMilitaryStrengthLead::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2387ee0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerPillageLead
// XP2 pending 0x25d0120
c6::requirements::PlayerPillageLead::PlayerPillageLead() {
    throw "TODO: reconstruct 0x25d0120";
}
// XP2 pending 0x23c2980
c6::requirements::PlayerPillageLead::~PlayerPillageLead() {
    throw "TODO: reconstruct 0x23c2980";
}
// XP2 pending 0x23c29e0
c6::requirements::PlayerPillageLead::~PlayerPillageLead() {
    throw "TODO: reconstruct 0x23c29e0";
}
// XP2 pending 0x23c27d0
const char * c6::requirements::PlayerPillageLead::GetTypeName() {
    throw "TODO: reconstruct 0x23c27d0";
}
// XP2 pending 0x23c27e0
void c6::requirements::PlayerPillageLead::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23c27e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerPopulationLead
// XP2 pending 0x25d0930
c6::requirements::PlayerPopulationLead::PlayerPopulationLead() {
    throw "TODO: reconstruct 0x25d0930";
}
// XP2 pending 0x23c2d60
c6::requirements::PlayerPopulationLead::~PlayerPopulationLead() {
    throw "TODO: reconstruct 0x23c2d60";
}
// XP2 pending 0x23c2de0
c6::requirements::PlayerPopulationLead::~PlayerPopulationLead() {
    throw "TODO: reconstruct 0x23c2de0";
}
// XP2 pending 0x23c2b20
const char * c6::requirements::PlayerPopulationLead::GetTypeName() {
    throw "TODO: reconstruct 0x23c2b20";
}
// XP2 pending 0x23c2b30
void c6::requirements::PlayerPopulationLead::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23c2b30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerTourismLead
// XP2 pending 0x25d19c0
c6::requirements::PlayerTourismLead::PlayerTourismLead() {
    throw "TODO: reconstruct 0x25d19c0";
}
// XP2 pending 0x23c3650
c6::requirements::PlayerTourismLead::~PlayerTourismLead() {
    throw "TODO: reconstruct 0x23c3650";
}
// XP2 pending 0x23c36b0
c6::requirements::PlayerTourismLead::~PlayerTourismLead() {
    throw "TODO: reconstruct 0x23c36b0";
}
// XP2 pending 0x23c34a0
const char * c6::requirements::PlayerTourismLead::GetTypeName() {
    throw "TODO: reconstruct 0x23c34a0";
}
// XP2 pending 0x23c34b0
void c6::requirements::PlayerTourismLead::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23c34b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerWallThreshold
// XP2 pending 0x25d21c0
c6::requirements::PlayerWallThreshold::PlayerWallThreshold() {
    throw "TODO: reconstruct 0x25d21c0";
}
// XP2 pending 0x23c4240
c6::requirements::PlayerWallThreshold::~PlayerWallThreshold() {
    throw "TODO: reconstruct 0x23c4240";
}
// XP2 pending 0x23c4330
c6::requirements::PlayerWallThreshold::~PlayerWallThreshold() {
    throw "TODO: reconstruct 0x23c4330";
}
// XP2 pending 0x23c3830
void c6::requirements::PlayerWallThreshold::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23c3830";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerYieldLead
// XP2 pending 0x2539250
c6::requirements::PlayerYieldLead::PlayerYieldLead() {
    throw "TODO: reconstruct 0x2539250";
}
// XP2 pending 0x2389c10
c6::requirements::PlayerYieldLead::~PlayerYieldLead() {
    throw "TODO: reconstruct 0x2389c10";
}
// XP2 pending 0x2389c70
c6::requirements::PlayerYieldLead::~PlayerYieldLead() {
    throw "TODO: reconstruct 0x2389c70";
}
// XP2 pending 0x2389a30
const char * c6::requirements::PlayerYieldLead::GetTypeName() {
    throw "TODO: reconstruct 0x2389a30";
}
// XP2 pending 0x2389a40
void c6::requirements::PlayerYieldLead::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2389a40";
}
#endif // XP2 scaffold
