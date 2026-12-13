#include "c6/victory_requirements.hpp"

#include "c6/civics.hpp"
#include "c6/initialization.hpp"
#include "c6/requirement_system.hpp"
#include "c6/stats.hpp"
#include "c6/victory.hpp"

#include <limits>

namespace c6::requirements {

bool VictorySignals::Register(modifiers::RequirementSystem& system, std::uint32_t type,
                              std::string_view name) {
    modifiers::RequirementSystem::Factory factory;
    if (name == TouristsExceedStaycationers::GetTypeName())
        factory.create = [this] { return std::make_shared<TouristsExceedStaycationers>(*this); };
    else if (name == PlayerHasScienceVP::GetTypeName())
        factory.create = [this] { return std::make_shared<PlayerHasScienceVP>(*this); };
    else if (name == PlayerHasHighestRankInAnyVictory::GetTypeName())
        factory.create = [this] { return std::make_shared<PlayerHasHighestRankInAnyVictory>(*this); };
    else if (name == PlayerIsCloseToVictory::GetTypeName())
        factory.create = [this] { return std::make_shared<PlayerIsCloseToVictory>(*this); };
    else return false;
    system.leaf_types[type] = std::move(factory);
    return true;
}

// Linux XP2 RVA 0x2395b90
std::string_view TouristsExceedStaycationers::GetTypeName() {
    return "REQUIREMENT_TOURISTS_EXCEED_STAYCATIONERS";
}

// Linux XP2 RVA 0x2395bb0
bool TouristsExceedStaycationers::OnInitialize(const Parameters&) {
    Disconnect();
    handles_[0] = world_.started.Subscribe(
        // Linux XP2 RVA 0x2409670
        [this](const PlayerView* player) { OnPlayerTurnStarted(player); });
    return true;
}

bool TouristsExceedStaycationers::Counts(Int& current, Int& total, bool& automatic) const {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return false;
    const auto* target = events_.roster.GetValidPlayer(subject->player.id);
    if (!target) return false;
    automatic = !target->major || context->player.id == subject->player.id;
    if (automatic) {
        current = total = 1;
        return true;
    }
    const auto* world = events_.tourism(context->player.id);
    if (!world || !context->culture || !subject->culture) return false;
    current = context->culture->GetTouristsTo(*world);
    total = subject->culture->GetStaycationers();
    return true;
}

// Linux XP2 RVA 0x2395ce0
State TouristsExceedStaycationers::Test() {
    Int current, total;
    bool automatic;
    return Counts(current, total, automatic) && (automatic || current > total) ? Met : NotMet;
}

// Linux XP2 RVA 0x2395db0
bool TouristsExceedStaycationers::GetProgress(Int& current, Int& total) const {
    bool automatic;
    if (!Counts(current, total, automatic)) return false;
    current = std::min(current, total);
    return true;
}

// Linux XP2 RVA 0x2395ea0
void TouristsExceedStaycationers::OnPlayerTurnStarted(const PlayerView* player) {
    if (!queries_.interface_id(GetSubject()) || !player) return;
    const auto* active = events_.roster.GetValidPlayer(player->player.id);
    if (active && active->major) Invalidate();
}

// Linux XP2 RVA 0x23f3380
std::string_view PlayerHasScienceVP::GetTypeName() {
    return "REQUIREMENT_PLAYER_HAS_SCIENCE_VICTORY_POINTS";
}

// Linux XP2 RVA 0x23f3520
bool PlayerHasScienceVP::OnInitialize(const Parameters&) {
    Disconnect();
    const auto* subject = ResolvePlayer(GetSubject());
    if (!subject) return false;
    owner_ = subject->player.id;
    if (owner_ != -1)
        handles_[0] = events_.science_changed.Subscribe(
            // Linux XP2 RVA 0x241a7c0
            [this](Int player) { OnScienceVPEarned(player); });
    return true;
}

const stats::Stats* PlayerHasScienceVP::Stats() const {
    const auto* subject = ResolvePlayer(GetSubject());
    return subject ? events_.stats(subject->player.id) : nullptr;
}

// Linux XP2 RVA 0x23f33a0
bool PlayerHasScienceVP::GetProgress(Int& current, Int& total) const {
    const auto* stats = Stats();
    if (!stats) return false;
    current = stats->GetScienceVictoryPoints() >> 8;
    total = stats->GetScienceVictoryPointsTotalNeeded(events_.science_points, events_.economic) >> 8;
    return true;
}

// Linux XP2 RVA 0x23f3680
State PlayerHasScienceVP::Test() {
    const auto* stats = Stats();
    return stats && stats->GetScienceVictoryPoints() >=
        stats->GetScienceVictoryPointsTotalNeeded(events_.science_points, events_.economic)
        ? AlwaysMet : NotMet;
}

// Linux XP2 RVA 0x23f3700
void PlayerHasScienceVP::OnScienceVPEarned(Int player) {
    if (owner_ == player) Invalidate();
}

// Linux XP2 RVA 0x23bdd30
std::string_view PlayerHasHighestRankInAnyVictory::GetTypeName() {
    return "REQUIREMENT_PLAYER_IS_WINNING_ANY_VICTORY";
}

// Linux XP2 RVA 0x23bdd50
bool PlayerHasHighestRankInAnyVictory::OnInitialize(const Parameters&) {
    Disconnect();
    handles_[0] = world_.started.Subscribe(
        // Linux XP2 RVA 0x24146a0
        [this](const PlayerView*) { OnGameTurnIncremented(); });
    return true;
}

// Linux XP2 RVA 0x23bde80
State PlayerHasHighestRankInAnyVictory::Test() {
    const auto* manager = events_.game(GetContext());
    const auto subject = queries_.interface_id(GetSubject());
    if (!manager || !subject) return NotMet;
    const auto& roster = events_.roster;
    const auto majors = roster.GetAliveMajors();
    for (std::size_t index = 0; index < roster.victories.size(); ++index) {
        const auto* player = roster.GetValidPlayer(*subject);
        if (!player) return NotMet;
        const auto fraction = [&](Int team) {
            Int current = 0, total = std::numeric_limits<Int>::max();
            (void)manager->GetVictoryProgress(team, static_cast<Int>(index), current, total);
            // An unavailable row yields 0/0. The native ordered comparison then fails.
            return static_cast<float>(current) / static_cast<float>(total);
        };
        const float progress = fraction(player->team);
        bool ahead = true;
        for (const auto* major : majors) {
            if (major->team != player->team && fraction(major->team) >= progress) {
                ahead = false;
                break;
            }
        }
        if (ahead) return Met;
    }
    return NotMet;
}

// Linux XP2 RVA 0x23be0f0
void PlayerHasHighestRankInAnyVictory::OnGameTurnIncremented() { Invalidate(); }

// Linux XP2 RVA 0x2386040
std::string_view PlayerIsCloseToVictory::GetTypeName() {
    return "REQUIREMENT_PLAYER_IS_CLOSE_TO_VICTORY";
}

// Linux XP2 RVA 0x2385f90
bool PlayerIsCloseToVictory::OnInitialize(const Parameters&) {
    Disconnect();
    handles_[0] = world_.started.Subscribe(
        // Linux XP2 RVA 0x2404180
        [this](const PlayerView* player) { OnTurnStart(player); });
    return true;
}

// Linux XP2 RVA 0x2386060
State PlayerIsCloseToVictory::Test() {
    const auto* observer = ResolvePlayer(GetContext());
    const auto subject = queries_.interface_id(GetSubject());
    return observer && subject && events_.major_threat &&
        events_.major_threat(observer->player.id, *subject) ? Met : NotMet;
}

// Linux XP2 RVA 0x23860d0
void PlayerIsCloseToVictory::OnTurnStart(const PlayerView* player) {
    if (player && queries_.interface_id(GetContext()) == player->player.id) Invalidate();
}

} // namespace c6::requirements

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasHighestRankInAnyVictory
// XP2 pending 0x25c64b0
c6::requirements::PlayerHasHighestRankInAnyVictory::PlayerHasHighestRankInAnyVictory() {
    throw "TODO: reconstruct 0x25c64b0";
}
// XP2 pending 0x23bde00
c6::requirements::PlayerHasHighestRankInAnyVictory::~PlayerHasHighestRankInAnyVictory() {
    throw "TODO: reconstruct 0x23bde00";
}
// XP2 pending 0x23bde60
c6::requirements::PlayerHasHighestRankInAnyVictory::~PlayerHasHighestRankInAnyVictory() {
    throw "TODO: reconstruct 0x23bde60";
}
// XP2 pending 0x23bdd40
void c6::requirements::PlayerHasHighestRankInAnyVictory::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23bdd40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasScienceVP
// XP2 pending 0x2631c80
c6::requirements::PlayerHasScienceVP::PlayerHasScienceVP() {
    throw "TODO: reconstruct 0x2631c80";
}
// XP2 pending 0x23f3600
c6::requirements::PlayerHasScienceVP::~PlayerHasScienceVP() {
    throw "TODO: reconstruct 0x23f3600";
}
// XP2 pending 0x23f3660
c6::requirements::PlayerHasScienceVP::~PlayerHasScienceVP() {
    throw "TODO: reconstruct 0x23f3660";
}
// XP2 pending 0x23f3390
void c6::requirements::PlayerHasScienceVP::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23f3390";
}
// XP2 pending 0x23f3440
void c6::requirements::PlayerHasScienceVP::PushTextArguments(GameEffects::LocalizedString & str) const {
    throw "TODO: reconstruct 0x23f3440";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsCloseToVictory
// XP2 pending 0x252d500
c6::requirements::PlayerIsCloseToVictory::PlayerIsCloseToVictory() {
    throw "TODO: reconstruct 0x252d500";
}
// XP2 pending 0x2385f10
c6::requirements::PlayerIsCloseToVictory::~PlayerIsCloseToVictory() {
    throw "TODO: reconstruct 0x2385f10";
}
// XP2 pending 0x2385f70
c6::requirements::PlayerIsCloseToVictory::~PlayerIsCloseToVictory() {
    throw "TODO: reconstruct 0x2385f70";
}
// XP2 pending 0x2386050
void c6::requirements::PlayerIsCloseToVictory::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2386050";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::TouristsExceedStaycationers
// XP2 pending 0x2554c80
c6::requirements::TouristsExceedStaycationers::TouristsExceedStaycationers() {
    throw "TODO: reconstruct 0x2554c80";
}
// XP2 pending 0x2395c60
c6::requirements::TouristsExceedStaycationers::~TouristsExceedStaycationers() {
    throw "TODO: reconstruct 0x2395c60";
}
// XP2 pending 0x2395cc0
c6::requirements::TouristsExceedStaycationers::~TouristsExceedStaycationers() {
    throw "TODO: reconstruct 0x2395cc0";
}
// XP2 pending 0x2395ba0
void c6::requirements::TouristsExceedStaycationers::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2395ba0";
}
#endif // XP2 scaffold
