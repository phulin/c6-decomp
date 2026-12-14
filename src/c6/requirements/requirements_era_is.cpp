#include "c6/requirements/requirements_era_is.hpp"

#include "c6/initialization/player_events.hpp"
#include "c6/victory/team_victory.hpp"
#include "c6/modifiers/modifier_arguments.hpp"
#include "c6/initialization/initialization.hpp"
#include "c6/eras/eras.hpp"
#include "c6/city_transfer/city_transfer.hpp"
#include "GameCore/Definition/collections.hpp"
#include "GameCore/Definition/era.hpp"

namespace c6::requirements {

// Linux XP2 RVA 0x2379700
void EraIs::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2379710
bool EraIs::OnInitialize(const Parameters& parameters) {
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
State EraIs::Test() {
    const auto* current = data_.era_definitions->At(data_.world.transfers.eras->GetCurrentEra());
    return current && current->GetChronologyIndex() == m_EraChronologyIndex ? Met : NotMet;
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

} // namespace c6::requirements
