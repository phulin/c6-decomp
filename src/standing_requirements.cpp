#include "c6/standing_requirements.hpp"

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

} // namespace c6::requirements
