#include "GameEffects/Requirements/EraIs.hpp"

#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Game/TeamVictory.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Era.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x250cb80
EraIs::EraIs(Simulation::Requirements::ScenarioBindings& data) : Simulation::Requirements::ScenarioRequirement(data) {}

// Linux XP2 RVA 0x2379700
void EraIs::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2379710
bool EraIs::OnInitialize(const Simulation::Requirements::Parameters& parameters) {
    Disconnect(handles_);
    const auto args = data_.Arguments(parameters);
    if (!data_.world.transfers.eras || !data_.era_definitions) return false;
    m_EraChronologyIndex = static_cast<int>(args.GetDefinitionIndex("EraType", *data_.era_definitions, UINT32_MAX));
    if (const auto* era = data_.era_definitions->At(m_EraChronologyIndex))
        m_EraChronologyIndex = era->GetChronologyIndex();
    auto& signals = data_.world.game.GetSignals();
    handles_[0] = signals.game_era_changed.Subscribe(
        // Linux XP2 RVA 0x23ff750
        [this](int old_era, int new_era) { OnGameEraChanged(old_era, new_era); });
    return true;
}

// Linux XP2 RVA 0x2379850
// Linux XP2 RVA 0x23798c0
EraIs::~EraIs() { Disconnect(handles_); }

// Linux XP2 RVA 0x23798e0
GameEffects::RequirementState EraIs::Test() {
    const auto* current = data_.era_definitions->At(int(data_.world.transfers.eras->GetCurrentEra()));
    return current && current->GetChronologyIndex() == m_EraChronologyIndex ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x2379930
void EraIs::OnPlayerChangeEra(int player, int, int) {
    if (data_.Player(GetContext()) == player) Invalidate();
}

// Linux XP2 RVA 0x2379980
void EraIs::OnGameEraChanged(int, int new_era) {
    const auto* era = data_.era_definitions->At(new_era);
    if (era && era->GetChronologyIndex() == m_EraChronologyIndex) Invalidate();
}

} // namespace GameEffects::Requirements
