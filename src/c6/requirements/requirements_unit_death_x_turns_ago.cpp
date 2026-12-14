#include "c6/requirements/requirements_unit_death_x_turns_ago.hpp"
#include "c6/initialization/make_hash.hpp"
#include "c6/initialization/player_events.hpp"
#include "c6/modifiers/events/objects/unit_death.hpp"
#include "c6/fixed_point.hpp"

namespace c6::requirements {

// Linux XP2 RVA 0x2396530
void UnitDeathXTurnsAgo::GetTypeInfo(GameEffects::TypeInfo&) {}

UnitDeathXTurnsAgo::UnitDeathXTurnsAgo(c6::modifiers::events::PlotEvents& data)
    : data_(&data) {}

// Linux XP2 RVA 0x2396770
// Linux XP2 RVA 0x23967d0
UnitDeathXTurnsAgo::~UnitDeathXTurnsAgo() {
    if (m_OnTurnProgressed) m_OnTurnProgressed();
}

// Linux XP2 RVA 0x2396540
bool UnitDeathXTurnsAgo::OnInitialize(const c6::requirements::Parameters& parameters) {
    if (!data_) return false;
    const auto args = data_->Arguments(parameters);
    m_TurnDifference = FixedPointT<8>::AsInt(args.GetNumericValue("Turns", 0));
    m_bScale = args.GetBooleanValue("Scaling", false);
    const auto type = args.GetStringValue("ScalingType", "");
    m_eScalingType = type.empty() ? UINT32_MAX : initialization::MakeHash(type.c_str());
    if (m_OnTurnProgressed) m_OnTurnProgressed();
    m_OnTurnProgressed = data_->Grants().game.GetSignals().turn_started.Subscribe(
        // Linux XP2 RVA 0x2409830
        [this](std::uint32_t) { Invalidate(); });
    return true;
}

// Linux XP2 RVA 0x23967f0
State UnitDeathXTurnsAgo::Test() {
    if (!data_) return NotMet;
    auto* death = dynamic_cast<modifiers::events::UnitDeathInterface*>(data_->Resolve(GetSubject()).get());
    if (!death) return NotMet;
    const auto turn = data_->Grants().game.GetCurrentGameTurn();
    const auto delay = m_bScale ? data_->Scale(m_TurnDifference, m_eScalingType) : m_TurnDifference;
    const auto elapsed = std::int32_t(std::uint32_t(turn) - death->GetTurnOfDeath());
    if (elapsed == delay) return Met;
    return elapsed > delay ? NeverMet : NotMet;
}

} // namespace c6::requirements
