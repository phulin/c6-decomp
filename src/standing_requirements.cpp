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
// XP2 pending 0x237c1a0
c6::requirements::PlayerBuiltWonder::~PlayerBuiltWonder() {
    /* XP2 assembly
    0x237c1a0: push   r15
    0x237c1a2: push   r14
    0x237c1a4: push   rbx
    0x237c1a5: mov    rbx,rdi
    0x237c1a8: mov    rax,QWORD PTR [rip+0x1795841]        # 3b119f0 <vtable for GameEffects::Requirements::PlayerBuiltWonder+0xe6080>
    0x237c1af: add    rax,0x10
    0x237c1b3: mov    QWORD PTR [rbx],rax
    0x237c1b6: lea    r14,[rbx+0x90]
    0x237c1bd: mov    rdi,r14
    0x237c1c0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x237c1c5: mov    rdi,r14
    0x237c1c8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237c1cd: mov    rdi,rbx
    0x237c1d0: pop    rbx
    0x237c1d1: pop    r14
    0x237c1d3: pop    r15
    0x237c1d5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237c1da: mov    r15,rax
    0x237c1dd: mov    rdi,r14
    0x237c1e0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237c1e5: mov    rdi,rbx
    0x237c1e8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237c1ed: mov    rdi,r15
    0x237c1f0: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x237c1a0";
}
// XP2 pending 0x237c200
c6::requirements::PlayerBuiltWonder::~PlayerBuiltWonder() {
    /* XP2 assembly
    0x237c200: push   rbx
    0x237c201: mov    rbx,rdi
    0x237c204: call   1e345b0 <GameEffects::Requirements::PlayerBuiltWonder::~PlayerBuiltWonder()@plt>
    0x237c209: mov    rdi,rbx
    0x237c20c: pop    rbx
    0x237c20d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x237c200";
}
// XP2 pending 0x237c060
void c6::requirements::PlayerBuiltWonder::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x237c060: ret
    */
    throw "TODO: reconstruct 0x237c060";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerCanEverEarnGreatPersonClass
// XP2 pending 0x23b8350
c6::requirements::PlayerCanEverEarnGreatPersonClass::~PlayerCanEverEarnGreatPersonClass() {
    /* XP2 assembly
    0x23b8350: push   r15
    0x23b8352: push   r14
    0x23b8354: push   rbx
    0x23b8355: mov    rbx,rdi
    0x23b8358: mov    rax,QWORD PTR [rip+0x174fe61]        # 3b081c0 <vtable for GameEffects::Requirements::PlayerCanEverEarnGreatPersonClass+0xd52f0>
    0x23b835f: add    rax,0x10
    0x23b8363: mov    QWORD PTR [rbx],rax
    0x23b8366: lea    r14,[rbx+0x90]
    0x23b836d: mov    rdi,r14
    0x23b8370: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b8375: mov    rdi,r14
    0x23b8378: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b837d: mov    rdi,rbx
    0x23b8380: pop    rbx
    0x23b8381: pop    r14
    0x23b8383: pop    r15
    0x23b8385: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b838a: mov    r15,rax
    0x23b838d: mov    rdi,r14
    0x23b8390: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b8395: mov    rdi,rbx
    0x23b8398: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b839d: mov    rdi,r15
    0x23b83a0: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23b8350";
}
// XP2 pending 0x23b83b0
c6::requirements::PlayerCanEverEarnGreatPersonClass::~PlayerCanEverEarnGreatPersonClass() {
    /* XP2 assembly
    0x23b83b0: push   rbx
    0x23b83b1: mov    rbx,rdi
    0x23b83b4: call   1e7d210 <GameEffects::Requirements::PlayerCanEverEarnGreatPersonClass::~PlayerCanEverEarnGreatPersonClass()@plt>
    0x23b83b9: mov    rdi,rbx
    0x23b83bc: pop    rbx
    0x23b83bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23b83b0";
}
// XP2 pending 0x23b8230
void c6::requirements::PlayerCanEverEarnGreatPersonClass::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b8230: ret
    */
    throw "TODO: reconstruct 0x23b8230";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerDiploVPLead
// XP2 pending 0x23f2910
c6::requirements::PlayerDiploVPLead::~PlayerDiploVPLead() {
    /* XP2 assembly
    0x23f2910: push   r15
    0x23f2912: push   r14
    0x23f2914: push   rbx
    0x23f2915: mov    rbx,rdi
    0x23f2918: mov    rax,QWORD PTR [rip+0x172e151]        # 3b20a70 <vtable for GameEffects::Requirements::PlayerDiploVPLead+0xe8c10>
    0x23f291f: add    rax,0x10
    0x23f2923: mov    QWORD PTR [rbx],rax
    0x23f2926: lea    r14,[rbx+0x90]
    0x23f292d: mov    rdi,r14
    0x23f2930: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23f2935: mov    rdi,r14
    0x23f2938: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23f293d: mov    rdi,rbx
    0x23f2940: pop    rbx
    0x23f2941: pop    r14
    0x23f2943: pop    r15
    0x23f2945: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23f294a: mov    r15,rax
    0x23f294d: mov    rdi,r14
    0x23f2950: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23f2955: mov    rdi,rbx
    0x23f2958: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23f295d: mov    rdi,r15
    0x23f2960: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23f2910";
}
// XP2 pending 0x23f2970
c6::requirements::PlayerDiploVPLead::~PlayerDiploVPLead() {
    /* XP2 assembly
    0x23f2970: push   rbx
    0x23f2971: mov    rbx,rdi
    0x23f2974: call   1f85170 <GameEffects::Requirements::PlayerDiploVPLead::~PlayerDiploVPLead()@plt>
    0x23f2979: mov    rdi,rbx
    0x23f297c: pop    rbx
    0x23f297d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23f2970";
}
// XP2 pending 0x23f2760
const char * c6::requirements::PlayerDiploVPLead::GetTypeName() {
    /* XP2 assembly
    0x23f2760: lea    rax,[rip+0xab2cb7]        # 2ea541e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfcee>
    0x23f2767: ret
    */
    throw "TODO: reconstruct 0x23f2760";
}
// XP2 pending 0x23f2770
void c6::requirements::PlayerDiploVPLead::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23f2770: ret
    */
    throw "TODO: reconstruct 0x23f2770";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerExplorationLead
// XP2 pending 0x237e900
c6::requirements::PlayerExplorationLead::~PlayerExplorationLead() {
    /* XP2 assembly
    0x237e900: push   r15
    0x237e902: push   r14
    0x237e904: push   rbx
    0x237e905: mov    rbx,rdi
    0x237e908: mov    rax,QWORD PTR [rip+0x17a2ce9]        # 3b215f8 <vtable for GameEffects::Requirements::PlayerExplorationLead+0xf5538>
    0x237e90f: add    rax,0x10
    0x237e913: mov    QWORD PTR [rbx],rax
    0x237e916: lea    r14,[rbx+0x90]
    0x237e91d: mov    rdi,r14
    0x237e920: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x237e925: mov    rdi,r14
    0x237e928: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237e92d: mov    rdi,rbx
    0x237e930: pop    rbx
    0x237e931: pop    r14
    0x237e933: pop    r15
    0x237e935: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237e93a: mov    r15,rax
    0x237e93d: mov    rdi,r14
    0x237e940: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237e945: mov    rdi,rbx
    0x237e948: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237e94d: mov    rdi,r15
    0x237e950: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x237e900";
}
// XP2 pending 0x237e960
c6::requirements::PlayerExplorationLead::~PlayerExplorationLead() {
    /* XP2 assembly
    0x237e960: push   rbx
    0x237e961: mov    rbx,rdi
    0x237e964: call   1f22e80 <GameEffects::Requirements::PlayerExplorationLead::~PlayerExplorationLead()@plt>
    0x237e969: mov    rdi,rbx
    0x237e96c: pop    rbx
    0x237e96d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x237e960";
}
// XP2 pending 0x237e750
const char * c6::requirements::PlayerExplorationLead::GetTypeName() {
    /* XP2 assembly
    0x237e750: lea    rax,[rip+0xb1dd16]        # 2e9c46d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6d3d>
    0x237e757: ret
    */
    throw "TODO: reconstruct 0x237e750";
}
// XP2 pending 0x237e760
void c6::requirements::PlayerExplorationLead::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x237e760: ret
    */
    throw "TODO: reconstruct 0x237e760";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerFavorLead
// XP2 pending 0x23f2ca0
c6::requirements::PlayerFavorLead::~PlayerFavorLead() {
    /* XP2 assembly
    0x23f2ca0: push   r15
    0x23f2ca2: push   r14
    0x23f2ca4: push   rbx
    0x23f2ca5: mov    rbx,rdi
    0x23f2ca8: mov    rax,QWORD PTR [rip+0x172b611]        # 3b1e2c0 <vtable for GameEffects::Requirements::PlayerFavorLead+0xe6390>
    0x23f2caf: add    rax,0x10
    0x23f2cb3: mov    QWORD PTR [rbx],rax
    0x23f2cb6: lea    r14,[rbx+0x90]
    0x23f2cbd: mov    rdi,r14
    0x23f2cc0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23f2cc5: mov    rdi,r14
    0x23f2cc8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23f2ccd: mov    rdi,rbx
    0x23f2cd0: pop    rbx
    0x23f2cd1: pop    r14
    0x23f2cd3: pop    r15
    0x23f2cd5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23f2cda: mov    r15,rax
    0x23f2cdd: mov    rdi,r14
    0x23f2ce0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23f2ce5: mov    rdi,rbx
    0x23f2ce8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23f2ced: mov    rdi,r15
    0x23f2cf0: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23f2ca0";
}
// XP2 pending 0x23f2d00
c6::requirements::PlayerFavorLead::~PlayerFavorLead() {
    /* XP2 assembly
    0x23f2d00: push   rbx
    0x23f2d01: mov    rbx,rdi
    0x23f2d04: call   1eb7f60 <GameEffects::Requirements::PlayerFavorLead::~PlayerFavorLead()@plt>
    0x23f2d09: mov    rdi,rbx
    0x23f2d0c: pop    rbx
    0x23f2d0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23f2d00";
}
// XP2 pending 0x23f2af0
const char * c6::requirements::PlayerFavorLead::GetTypeName() {
    /* XP2 assembly
    0x23f2af0: lea    rax,[rip+0xab2948]        # 2ea543f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfd0f>
    0x23f2af7: ret
    */
    throw "TODO: reconstruct 0x23f2af0";
}
// XP2 pending 0x23f2b00
void c6::requirements::PlayerFavorLead::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23f2b00: ret
    */
    throw "TODO: reconstruct 0x23f2b00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerGotGreatPerson
// XP2 pending 0x23bb240
c6::requirements::PlayerGotGreatPerson::~PlayerGotGreatPerson() {
    /* XP2 assembly
    0x23bb240: push   r15
    0x23bb242: push   r14
    0x23bb244: push   rbx
    0x23bb245: mov    rbx,rdi
    0x23bb248: mov    rax,QWORD PTR [rip+0x174de89]        # 3b090d8 <vtable for GameEffects::Requirements::PlayerGotGreatPerson+0xd5b88>
    0x23bb24f: add    rax,0x10
    0x23bb253: mov    QWORD PTR [rbx],rax
    0x23bb256: lea    r14,[rbx+0x90]
    0x23bb25d: mov    rdi,r14
    0x23bb260: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bb265: mov    rdi,r14
    0x23bb268: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bb26d: mov    rdi,rbx
    0x23bb270: pop    rbx
    0x23bb271: pop    r14
    0x23bb273: pop    r15
    0x23bb275: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bb27a: mov    r15,rax
    0x23bb27d: mov    rdi,r14
    0x23bb280: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bb285: mov    rdi,rbx
    0x23bb288: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bb28d: mov    rdi,r15
    0x23bb290: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23bb240";
}
// XP2 pending 0x23bb2a0
c6::requirements::PlayerGotGreatPerson::~PlayerGotGreatPerson() {
    /* XP2 assembly
    0x23bb2a0: push   rbx
    0x23bb2a1: mov    rbx,rdi
    0x23bb2a4: call   1ec6020 <GameEffects::Requirements::PlayerGotGreatPerson::~PlayerGotGreatPerson()@plt>
    0x23bb2a9: mov    rdi,rbx
    0x23bb2ac: pop    rbx
    0x23bb2ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23bb2a0";
}
// XP2 pending 0x23bb0b0
void c6::requirements::PlayerGotGreatPerson::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23bb0b0: ret
    */
    throw "TODO: reconstruct 0x23bb0b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHappinessLead
// XP2 pending 0x23bb7f0
c6::requirements::PlayerHappinessLead::~PlayerHappinessLead() {
    /* XP2 assembly
    0x23bb7f0: push   rbp
    0x23bb7f1: push   r15
    0x23bb7f3: push   r14
    0x23bb7f5: push   r13
    0x23bb7f7: push   r12
    0x23bb7f9: push   rbx
    0x23bb7fa: push   rax
    0x23bb7fb: mov    rbx,rdi
    0x23bb7fe: mov    rax,QWORD PTR [rip+0x1763603]        # 3b1ee08 <vtable for GameEffects::Requirements::PlayerHappinessLead+0xeb7e8>
    0x23bb805: add    rax,0x10
    0x23bb809: mov    QWORD PTR [rbx],rax
    0x23bb80c: lea    r14,[rbx+0x90]
    0x23bb813: mov    rdi,r14
    0x23bb816: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bb81b: lea    r15,[rbx+0xa0]
    0x23bb822: mov    rdi,r15
    0x23bb825: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bb82a: lea    r12,[rbx+0xb0]
    0x23bb831: mov    rdi,r12
    0x23bb834: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bb839: lea    r13,[rbx+0xc0]
    0x23bb840: mov    rdi,r13
    0x23bb843: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bb848: lea    rbp,[rbx+0xd0]
    0x23bb84f: mov    rdi,rbp
    0x23bb852: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bb857: mov    rdi,rbp
    0x23bb85a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bb85f: mov    rdi,r13
    0x23bb862: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bb867: mov    rdi,r12
    0x23bb86a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bb86f: mov    rdi,r15
    0x23bb872: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bb877: mov    rdi,r14
    0x23bb87a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bb87f: mov    rdi,rbx
    0x23bb882: add    rsp,0x8
    0x23bb886: pop    rbx
    0x23bb887: pop    r12
    0x23bb889: pop    r13
    0x23bb88b: pop    r14
    0x23bb88d: pop    r15
    0x23bb88f: pop    rbp
    0x23bb890: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bb895: mov    rbp,rax
    0x23bb898: lea    rdi,[rbx+0xd0]
    0x23bb89f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bb8a4: lea    rdi,[rbx+0xc0]
    0x23bb8ab: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bb8b0: lea    rdi,[rbx+0xb0]
    0x23bb8b7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bb8bc: lea    rdi,[rbx+0xa0]
    0x23bb8c3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bb8c8: mov    rdi,r14
    0x23bb8cb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bb8d0: mov    rdi,rbx
    0x23bb8d3: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bb8d8: mov    rdi,rbp
    0x23bb8db: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23bb7f0";
}
// XP2 pending 0x23bb8e0
c6::requirements::PlayerHappinessLead::~PlayerHappinessLead() {
    /* XP2 assembly
    0x23bb8e0: push   rbx
    0x23bb8e1: mov    rbx,rdi
    0x23bb8e4: call   1effc40 <GameEffects::Requirements::PlayerHappinessLead::~PlayerHappinessLead()@plt>
    0x23bb8e9: mov    rdi,rbx
    0x23bb8ec: pop    rbx
    0x23bb8ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23bb8e0";
}
// XP2 pending 0x23bb420
const char * c6::requirements::PlayerHappinessLead::GetTypeName() {
    /* XP2 assembly
    0x23bb420: lea    rax,[rip+0xae4d05]        # 2ea012c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa9fc>
    0x23bb427: ret
    */
    throw "TODO: reconstruct 0x23bb420";
}
// XP2 pending 0x23bb430
void c6::requirements::PlayerHappinessLead::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23bb430: ret
    */
    throw "TODO: reconstruct 0x23bb430";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasAtLeastNumMilitaryUnits
// XP2 pending 0x237fb40
c6::requirements::PlayerHasAtLeastNumMilitaryUnits::~PlayerHasAtLeastNumMilitaryUnits() {
    /* XP2 assembly
    0x237fb40: push   r15
    0x237fb42: push   r14
    0x237fb44: push   rbx
    0x237fb45: mov    r15,rdi
    0x237fb48: mov    rax,QWORD PTR [rip+0x179be01]        # 3b1b950 <vtable for GameEffects::Requirements::PlayerHasAtLeastNumMilitaryUnits+0xef480>
    0x237fb4f: add    rax,0x10
    0x237fb53: mov    QWORD PTR [r15],rax
    0x237fb56: lea    r14,[r15+0x90]
    0x237fb5d: mov    rdi,r14
    0x237fb60: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x237fb65: lea    rbx,[r15+0xa0]
    0x237fb6c: mov    rdi,rbx
    0x237fb6f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x237fb74: mov    rdi,rbx
    0x237fb77: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237fb7c: mov    rdi,r14
    0x237fb7f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237fb84: mov    rdi,r15
    0x237fb87: pop    rbx
    0x237fb88: pop    r14
    0x237fb8a: pop    r15
    0x237fb8c: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237fb91: mov    rbx,rax
    0x237fb94: lea    rdi,[r15+0xa0]
    0x237fb9b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237fba0: mov    rdi,r14
    0x237fba3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237fba8: mov    rdi,r15
    0x237fbab: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237fbb0: mov    rdi,rbx
    0x237fbb3: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x237fb40";
}
// XP2 pending 0x237fbc0
c6::requirements::PlayerHasAtLeastNumMilitaryUnits::~PlayerHasAtLeastNumMilitaryUnits() {
    /* XP2 assembly
    0x237fbc0: push   rbx
    0x237fbc1: mov    rbx,rdi
    0x237fbc4: call   1f8ca00 <GameEffects::Requirements::PlayerHasAtLeastNumMilitaryUnits::~PlayerHasAtLeastNumMilitaryUnits()@plt>
    0x237fbc9: mov    rdi,rbx
    0x237fbcc: pop    rbx
    0x237fbcd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x237fbc0";
}
// XP2 pending 0x237f970
void c6::requirements::PlayerHasAtLeastNumMilitaryUnits::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x237f970: ret
    */
    throw "TODO: reconstruct 0x237f970";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIncomeLead
// XP2 pending 0x2385b20
c6::requirements::PlayerIncomeLead::~PlayerIncomeLead() {
    /* XP2 assembly
    0x2385b20: push   r15
    0x2385b22: push   r14
    0x2385b24: push   rbx
    0x2385b25: mov    rbx,rdi
    0x2385b28: mov    rax,QWORD PTR [rip+0x1787f81]        # 3b0dab0 <vtable for GameEffects::Requirements::PlayerIncomeLead+0xe0810>
    0x2385b2f: add    rax,0x10
    0x2385b33: mov    QWORD PTR [rbx],rax
    0x2385b36: lea    r14,[rbx+0x90]
    0x2385b3d: mov    rdi,r14
    0x2385b40: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2385b45: mov    rdi,r14
    0x2385b48: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2385b4d: mov    rdi,rbx
    0x2385b50: pop    rbx
    0x2385b51: pop    r14
    0x2385b53: pop    r15
    0x2385b55: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2385b5a: mov    r15,rax
    0x2385b5d: mov    rdi,r14
    0x2385b60: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2385b65: mov    rdi,rbx
    0x2385b68: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2385b6d: mov    rdi,r15
    0x2385b70: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2385b20";
}
// XP2 pending 0x2385b80
c6::requirements::PlayerIncomeLead::~PlayerIncomeLead() {
    /* XP2 assembly
    0x2385b80: push   rbx
    0x2385b81: mov    rbx,rdi
    0x2385b84: call   1fb4cf0 <GameEffects::Requirements::PlayerIncomeLead::~PlayerIncomeLead()@plt>
    0x2385b89: mov    rdi,rbx
    0x2385b8c: pop    rbx
    0x2385b8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2385b80";
}
// XP2 pending 0x2385970
const char * c6::requirements::PlayerIncomeLead::GetTypeName() {
    /* XP2 assembly
    0x2385970: lea    rax,[rip+0xb1706a]        # 2e9c9e1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x72b1>
    0x2385977: ret
    */
    throw "TODO: reconstruct 0x2385970";
}
// XP2 pending 0x2385980
void c6::requirements::PlayerIncomeLead::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2385980: ret
    */
    throw "TODO: reconstruct 0x2385980";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerMilitaryStrengthLead
// XP2 pending 0x23880e0
c6::requirements::PlayerMilitaryStrengthLead::~PlayerMilitaryStrengthLead() {
    /* XP2 assembly
    0x23880e0: push   r15
    0x23880e2: push   r14
    0x23880e4: push   rbx
    0x23880e5: mov    rbx,rdi
    0x23880e8: mov    rax,QWORD PTR [rip+0x1782219]        # 3b0a308 <vtable for GameEffects::Requirements::PlayerMilitaryStrengthLead+0xdc918>
    0x23880ef: add    rax,0x10
    0x23880f3: mov    QWORD PTR [rbx],rax
    0x23880f6: lea    r14,[rbx+0x98]
    0x23880fd: mov    rdi,r14
    0x2388100: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2388105: mov    rdi,r14
    0x2388108: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238810d: mov    rdi,rbx
    0x2388110: pop    rbx
    0x2388111: pop    r14
    0x2388113: pop    r15
    0x2388115: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x238811a: mov    r15,rax
    0x238811d: mov    rdi,r14
    0x2388120: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2388125: mov    rdi,rbx
    0x2388128: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x238812d: mov    rdi,r15
    0x2388130: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23880e0";
}
// XP2 pending 0x2388140
c6::requirements::PlayerMilitaryStrengthLead::~PlayerMilitaryStrengthLead() {
    /* XP2 assembly
    0x2388140: push   rbx
    0x2388141: mov    rbx,rdi
    0x2388144: call   1f26fa0 <GameEffects::Requirements::PlayerMilitaryStrengthLead::~PlayerMilitaryStrengthLead()@plt>
    0x2388149: mov    rdi,rbx
    0x238814c: pop    rbx
    0x238814d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2388140";
}
// XP2 pending 0x2387ed0
const char * c6::requirements::PlayerMilitaryStrengthLead::GetTypeName() {
    /* XP2 assembly
    0x2387ed0: lea    rax,[rip+0xb14d50]        # 2e9cc27 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x74f7>
    0x2387ed7: ret
    */
    throw "TODO: reconstruct 0x2387ed0";
}
// XP2 pending 0x2387ee0
void c6::requirements::PlayerMilitaryStrengthLead::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2387ee0: ret
    */
    throw "TODO: reconstruct 0x2387ee0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerPillageLead
// XP2 pending 0x23c2980
c6::requirements::PlayerPillageLead::~PlayerPillageLead() {
    /* XP2 assembly
    0x23c2980: push   r15
    0x23c2982: push   r14
    0x23c2984: push   rbx
    0x23c2985: mov    rbx,rdi
    0x23c2988: mov    rax,QWORD PTR [rip+0x1748189]        # 3b0ab18 <vtable for GameEffects::Requirements::PlayerPillageLead+0xd5e38>
    0x23c298f: add    rax,0x10
    0x23c2993: mov    QWORD PTR [rbx],rax
    0x23c2996: lea    r14,[rbx+0x90]
    0x23c299d: mov    rdi,r14
    0x23c29a0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c29a5: mov    rdi,r14
    0x23c29a8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c29ad: mov    rdi,rbx
    0x23c29b0: pop    rbx
    0x23c29b1: pop    r14
    0x23c29b3: pop    r15
    0x23c29b5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c29ba: mov    r15,rax
    0x23c29bd: mov    rdi,r14
    0x23c29c0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c29c5: mov    rdi,rbx
    0x23c29c8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c29cd: mov    rdi,r15
    0x23c29d0: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23c2980";
}
// XP2 pending 0x23c29e0
c6::requirements::PlayerPillageLead::~PlayerPillageLead() {
    /* XP2 assembly
    0x23c29e0: push   rbx
    0x23c29e1: mov    rbx,rdi
    0x23c29e4: call   1efa6c0 <GameEffects::Requirements::PlayerPillageLead::~PlayerPillageLead()@plt>
    0x23c29e9: mov    rdi,rbx
    0x23c29ec: pop    rbx
    0x23c29ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23c29e0";
}
// XP2 pending 0x23c27d0
const char * c6::requirements::PlayerPillageLead::GetTypeName() {
    /* XP2 assembly
    0x23c27d0: lea    rax,[rip+0xadddf5]        # 2ea05cc <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xae9c>
    0x23c27d7: ret
    */
    throw "TODO: reconstruct 0x23c27d0";
}
// XP2 pending 0x23c27e0
void c6::requirements::PlayerPillageLead::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c27e0: ret
    */
    throw "TODO: reconstruct 0x23c27e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerPopulationLead
// XP2 pending 0x23c2d60
c6::requirements::PlayerPopulationLead::~PlayerPopulationLead() {
    /* XP2 assembly
    0x23c2d60: push   r15
    0x23c2d62: push   r14
    0x23c2d64: push   rbx
    0x23c2d65: mov    r15,rdi
    0x23c2d68: mov    rax,QWORD PTR [rip+0x174b359]        # 3b0e0c8 <vtable for GameEffects::Requirements::PlayerPopulationLead+0xd9318>
    0x23c2d6f: add    rax,0x10
    0x23c2d73: mov    QWORD PTR [r15],rax
    0x23c2d76: lea    r14,[r15+0x90]
    0x23c2d7d: mov    rdi,r14
    0x23c2d80: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c2d85: lea    rbx,[r15+0xa0]
    0x23c2d8c: mov    rdi,rbx
    0x23c2d8f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c2d94: mov    rdi,rbx
    0x23c2d97: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c2d9c: mov    rdi,r14
    0x23c2d9f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c2da4: mov    rdi,r15
    0x23c2da7: pop    rbx
    0x23c2da8: pop    r14
    0x23c2daa: pop    r15
    0x23c2dac: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c2db1: mov    rbx,rax
    0x23c2db4: lea    rdi,[r15+0xa0]
    0x23c2dbb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c2dc0: mov    rdi,r14
    0x23c2dc3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c2dc8: mov    rdi,r15
    0x23c2dcb: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c2dd0: mov    rdi,rbx
    0x23c2dd3: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23c2d60";
}
// XP2 pending 0x23c2de0
c6::requirements::PlayerPopulationLead::~PlayerPopulationLead() {
    /* XP2 assembly
    0x23c2de0: push   rbx
    0x23c2de1: mov    rbx,rdi
    0x23c2de4: call   1e63160 <GameEffects::Requirements::PlayerPopulationLead::~PlayerPopulationLead()@plt>
    0x23c2de9: mov    rdi,rbx
    0x23c2dec: pop    rbx
    0x23c2ded: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23c2de0";
}
// XP2 pending 0x23c2b20
const char * c6::requirements::PlayerPopulationLead::GetTypeName() {
    /* XP2 assembly
    0x23c2b20: lea    rax,[rip+0xaddac5]        # 2ea05ec <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xaebc>
    0x23c2b27: ret
    */
    throw "TODO: reconstruct 0x23c2b20";
}
// XP2 pending 0x23c2b30
void c6::requirements::PlayerPopulationLead::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c2b30: ret
    */
    throw "TODO: reconstruct 0x23c2b30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerTourismLead
// XP2 pending 0x23c3650
c6::requirements::PlayerTourismLead::~PlayerTourismLead() {
    /* XP2 assembly
    0x23c3650: push   r15
    0x23c3652: push   r14
    0x23c3654: push   rbx
    0x23c3655: mov    rbx,rdi
    0x23c3658: mov    rax,QWORD PTR [rip+0x175ca51]        # 3b200b0 <vtable for GameEffects::Requirements::PlayerTourismLead+0xeb160>
    0x23c365f: add    rax,0x10
    0x23c3663: mov    QWORD PTR [rbx],rax
    0x23c3666: lea    r14,[rbx+0x90]
    0x23c366d: mov    rdi,r14
    0x23c3670: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c3675: mov    rdi,r14
    0x23c3678: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c367d: mov    rdi,rbx
    0x23c3680: pop    rbx
    0x23c3681: pop    r14
    0x23c3683: pop    r15
    0x23c3685: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c368a: mov    r15,rax
    0x23c368d: mov    rdi,r14
    0x23c3690: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c3695: mov    rdi,rbx
    0x23c3698: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c369d: mov    rdi,r15
    0x23c36a0: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23c3650";
}
// XP2 pending 0x23c36b0
c6::requirements::PlayerTourismLead::~PlayerTourismLead() {
    /* XP2 assembly
    0x23c36b0: push   rbx
    0x23c36b1: mov    rbx,rdi
    0x23c36b4: call   1f119c0 <GameEffects::Requirements::PlayerTourismLead::~PlayerTourismLead()@plt>
    0x23c36b9: mov    rdi,rbx
    0x23c36bc: pop    rbx
    0x23c36bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23c36b0";
}
// XP2 pending 0x23c34a0
const char * c6::requirements::PlayerTourismLead::GetTypeName() {
    /* XP2 assembly
    0x23c34a0: lea    rax,[rip+0xadd1a1]        # 2ea0648 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xaf18>
    0x23c34a7: ret
    */
    throw "TODO: reconstruct 0x23c34a0";
}
// XP2 pending 0x23c34b0
void c6::requirements::PlayerTourismLead::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c34b0: ret
    */
    throw "TODO: reconstruct 0x23c34b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerWallThreshold
// XP2 pending 0x23c4240
c6::requirements::PlayerWallThreshold::~PlayerWallThreshold() {
    /* XP2 assembly
    0x23c4240: push   rbp
    0x23c4241: push   r15
    0x23c4243: push   r14
    0x23c4245: push   r13
    0x23c4247: push   r12
    0x23c4249: push   rbx
    0x23c424a: push   rax
    0x23c424b: mov    rbx,rdi
    0x23c424e: mov    rax,QWORD PTR [rip+0x175ab73]        # 3b1edc8 <vtable for GameEffects::Requirements::PlayerWallThreshold+0xe9da8>
    0x23c4255: add    rax,0x10
    0x23c4259: mov    QWORD PTR [rbx],rax
    0x23c425c: lea    r14,[rbx+0x90]
    0x23c4263: mov    rdi,r14
    0x23c4266: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c426b: lea    r15,[rbx+0xa0]
    0x23c4272: mov    rdi,r15
    0x23c4275: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c427a: lea    r12,[rbx+0xb0]
    0x23c4281: mov    rdi,r12
    0x23c4284: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c4289: lea    r13,[rbx+0xc0]
    0x23c4290: mov    rdi,r13
    0x23c4293: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c4298: lea    rbp,[rbx+0xd0]
    0x23c429f: mov    rdi,rbp
    0x23c42a2: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c42a7: mov    rdi,rbp
    0x23c42aa: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c42af: mov    rdi,r13
    0x23c42b2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c42b7: mov    rdi,r12
    0x23c42ba: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c42bf: mov    rdi,r15
    0x23c42c2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c42c7: mov    rdi,r14
    0x23c42ca: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c42cf: mov    rdi,rbx
    0x23c42d2: add    rsp,0x8
    0x23c42d6: pop    rbx
    0x23c42d7: pop    r12
    0x23c42d9: pop    r13
    0x23c42db: pop    r14
    0x23c42dd: pop    r15
    0x23c42df: pop    rbp
    0x23c42e0: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c42e5: mov    rbp,rax
    0x23c42e8: lea    rdi,[rbx+0xd0]
    0x23c42ef: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c42f4: lea    rdi,[rbx+0xc0]
    0x23c42fb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c4300: lea    rdi,[rbx+0xb0]
    0x23c4307: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c430c: lea    rdi,[rbx+0xa0]
    0x23c4313: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c4318: mov    rdi,r14
    0x23c431b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c4320: mov    rdi,rbx
    0x23c4323: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c4328: mov    rdi,rbp
    0x23c432b: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23c4240";
}
// XP2 pending 0x23c4330
c6::requirements::PlayerWallThreshold::~PlayerWallThreshold() {
    /* XP2 assembly
    0x23c4330: push   rbx
    0x23c4331: mov    rbx,rdi
    0x23c4334: call   1eba6c0 <GameEffects::Requirements::PlayerWallThreshold::~PlayerWallThreshold()@plt>
    0x23c4339: mov    rdi,rbx
    0x23c433c: pop    rbx
    0x23c433d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23c4330";
}
// XP2 pending 0x23c3830
void c6::requirements::PlayerWallThreshold::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c3830: ret
    */
    throw "TODO: reconstruct 0x23c3830";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerYieldLead
// XP2 pending 0x2389c10
c6::requirements::PlayerYieldLead::~PlayerYieldLead() {
    /* XP2 assembly
    0x2389c10: push   r15
    0x2389c12: push   r14
    0x2389c14: push   rbx
    0x2389c15: mov    rbx,rdi
    0x2389c18: mov    rax,QWORD PTR [rip+0x1782db1]        # 3b0c9d0 <vtable for GameEffects::Requirements::PlayerYieldLead+0xdea30>
    0x2389c1f: add    rax,0x10
    0x2389c23: mov    QWORD PTR [rbx],rax
    0x2389c26: lea    r14,[rbx+0x98]
    0x2389c2d: mov    rdi,r14
    0x2389c30: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2389c35: mov    rdi,r14
    0x2389c38: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2389c3d: mov    rdi,rbx
    0x2389c40: pop    rbx
    0x2389c41: pop    r14
    0x2389c43: pop    r15
    0x2389c45: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2389c4a: mov    r15,rax
    0x2389c4d: mov    rdi,r14
    0x2389c50: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2389c55: mov    rdi,rbx
    0x2389c58: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2389c5d: mov    rdi,r15
    0x2389c60: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2389c10";
}
// XP2 pending 0x2389c70
c6::requirements::PlayerYieldLead::~PlayerYieldLead() {
    /* XP2 assembly
    0x2389c70: push   rbx
    0x2389c71: mov    rbx,rdi
    0x2389c74: call   1f94220 <GameEffects::Requirements::PlayerYieldLead::~PlayerYieldLead()@plt>
    0x2389c79: mov    rdi,rbx
    0x2389c7c: pop    rbx
    0x2389c7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2389c70";
}
// XP2 pending 0x2389a30
const char * c6::requirements::PlayerYieldLead::GetTypeName() {
    /* XP2 assembly
    0x2389a30: lea    rax,[rip+0xb1338c]        # 2e9cdc3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7693>
    0x2389a37: ret
    */
    throw "TODO: reconstruct 0x2389a30";
}
// XP2 pending 0x2389a40
void c6::requirements::PlayerYieldLead::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2389a40: ret
    */
    throw "TODO: reconstruct 0x2389a40";
}
#endif // XP2 scaffold
