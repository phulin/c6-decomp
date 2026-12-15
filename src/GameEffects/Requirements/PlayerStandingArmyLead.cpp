#include "GameEffects/Requirements/PlayerStandingArmyLead.hpp"

#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Game/TeamVictory.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Stats.hpp"
#include "FixedPointT.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2536fb0
PlayerStandingArmyLead::PlayerStandingArmyLead(Simulation::Requirements::ScenarioBindings& data)
    : Simulation::Requirements::ScenarioRequirement(data) {}

// Linux XP2 RVA 0x2388e10
void PlayerStandingArmyLead::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2388e20
bool PlayerStandingArmyLead::OnInitialize(const Simulation::Requirements::Parameters& parameters) {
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
GameEffects::RequirementState PlayerStandingArmyLead::Test() {
    const auto context = data_.Player(GetContext());
    const auto subject = data_.Player(GetSubject());
    if (!context || !subject) return GameEffects::RequirementState::NotMet;
    const int a = data_.Stats(*context).GetMilitaryStrength(2, true);
    const int b = data_.Stats(*subject).GetMilitaryStrength(2, true);
    if (a <= 0 && b <= 0) return GameEffects::RequirementState::NotMet;
    const auto delta = static_cast<unsigned>(a) - b;
    const int magnitude = static_cast<int>(static_cast<int>(delta) < 0 ? 0u - delta : delta);
    if (magnitude < m_MinimumDelta) return GameEffects::RequirementState::NotMet;
    if (m_StrengthRatio > 0) return b >= m_StrengthRatio * a ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
    return a >= -(m_StrengthRatio * b) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x2389290
void PlayerStandingArmyLead::OnUnitChanged() { Invalidate(); }

} // namespace GameEffects::Requirements
