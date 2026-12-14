#include "c6/requirements/requirements_player_standing_army_lead.hpp"

#include "c6/initialization/player_events.hpp"
#include "c6/victory/team_victory.hpp"
#include "c6/modifiers/modifier_arguments.hpp"
#include "c6/initialization/initialization.hpp"
#include "c6/stats/stats.hpp"
#include "c6/fixed_point.hpp"

namespace c6::requirements {

// Linux XP2 RVA 0x2388e10
void PlayerStandingArmyLead::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2388e20
bool PlayerStandingArmyLead::OnInitialize(const Parameters& parameters) {
    Disconnect(handles_);
    const auto args = data_.Arguments(parameters);
    m_MinimumDelta = std::abs(FixedPointT<8>::AsInt(args.GetNumericValue("MinimumDelta", 5 * 256)));
    m_StrengthRatio = static_cast<float>(args.GetNumericValue("StrengthRatio", 0)) / 256.0f;
    auto& signals = data_.world.game.GetSignals();
    handles_[0] = signals.unit_created.Subscribe(
        // Linux XP2 RVA 0x2404fa0
        [this](const auto*, const auto*) { OnUnitChanged(); });
    handles_[1] = signals.unit_promotion_earned.Subscribe(
        // Linux XP2 RVA 0x2405080
        [this](const auto*, int) { OnUnitChanged(); });
    handles_[2] = signals.unit_destroyed.Subscribe(
        // Linux XP2 RVA 0x2405160
        [this](const auto*) { OnUnitChanged(); });
    return true;
}

// Linux XP2 RVA 0x23890e0
// Linux XP2 RVA 0x2389190
PlayerStandingArmyLead::~PlayerStandingArmyLead() { Disconnect(handles_); }

// Linux XP2 RVA 0x23891b0
State PlayerStandingArmyLead::Test() {
    const auto context = data_.Player(GetContext());
    const auto subject = data_.Player(GetSubject());
    if (!context || !subject) return NotMet;
    const int a = data_.Stats(*context).GetMilitaryStrength(2, true);
    const int b = data_.Stats(*subject).GetMilitaryStrength(2, true);
    if (a <= 0 && b <= 0) return NotMet;
    const auto delta = static_cast<unsigned>(a) - b;
    const int magnitude = static_cast<int>(static_cast<int>(delta) < 0 ? 0u - delta : delta);
    if (magnitude < m_MinimumDelta) return NotMet;
    if (m_StrengthRatio > 0) return b >= m_StrengthRatio * a ? Met : NotMet;
    return a >= -(m_StrengthRatio * b) ? Met : NotMet;
}

// Linux XP2 RVA 0x2389290
void PlayerStandingArmyLead::OnUnitChanged() { Invalidate(); }

} // namespace c6::requirements
