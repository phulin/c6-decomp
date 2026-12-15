#include "GameCore/Game/StartingGrants.hpp"
#include "GameEffects/Requirements/UnitDeathXTurnsAgo.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/Objects/UnitDeath.hpp"
#include "FixedPointT.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2396530
void UnitDeathXTurnsAgo::GetTypeInfo(GameEffects::TypeInfo&) {}

UnitDeathXTurnsAgo::UnitDeathXTurnsAgo(Simulation::Modifiers::Events::PlotEvents& data)
    : data_(&data) {}

// Linux XP2 RVA 0x2396770
// Linux XP2 RVA 0x23967d0
UnitDeathXTurnsAgo::~UnitDeathXTurnsAgo() {
    if (m_OnTurnProgressed) m_OnTurnProgressed();
}

// Linux XP2 RVA 0x2396540
bool UnitDeathXTurnsAgo::OnInitialize(const Simulation::Requirements::Parameters& parameters) {
    if (!data_) return false;
    const auto args = data_->Arguments(parameters);
    m_TurnDifference = FixedPointT<8>::AsInt(args.GetNumericValue("Turns", 0));
    m_bScale = args.GetBooleanValue("Scaling", false);
    const auto type = args.GetStringValue("ScalingType", "");
    m_eScalingType = type.empty() ? UINT32_MAX : GameCore::Utilities::MakeHash(type.c_str());
    if (m_OnTurnProgressed) m_OnTurnProgressed();
    m_OnTurnProgressed = data_->Grants().game.GetSignals().turn_started.Subscribe(
        // Linux XP2 RVA 0x2409830
        [this](std::uint32_t) { Invalidate(); });
    return true;
}

// Linux XP2 RVA 0x23967f0
GameEffects::RequirementState UnitDeathXTurnsAgo::Test() {
    if (!data_) return GameEffects::RequirementState::NotMet;
    const auto subject = data_->Resolve(GetSubject());
    auto* death = subject ? subject->QueryInterface<GameEffects::IUnitDeathInterface>() : nullptr;
    if (!death) return GameEffects::RequirementState::NotMet;
    const auto turn = data_->Grants().game.GetCurrentGameTurn();
    const auto delay = m_bScale ? data_->Scale(m_TurnDifference, m_eScalingType) : m_TurnDifference;
    const auto elapsed = std::int32_t(std::uint32_t(turn) - death->GetTurnOfDeath());
    if (elapsed == delay) return GameEffects::RequirementState::Met;
    return elapsed > delay ? GameEffects::RequirementState::NeverMet : GameEffects::RequirementState::NotMet;
}

} // namespace GameEffects::Requirements
