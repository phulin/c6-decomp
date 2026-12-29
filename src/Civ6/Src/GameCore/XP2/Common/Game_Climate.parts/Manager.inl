#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"

namespace GameCore::Game::Climate {

// Linux XP2 RVA 0x2730cc0
inline const GameCore::Game::Climate::ClimateData & Manager::GetValues() const { return m_kValues.GetValues(); }

// Linux XP2 RVA 0x29735b0
inline GameCore::Game::Climate::ClimateData & Manager::EditValues() {
    return m_kValues.EditValues();
}

// Linux XP2 RVA 0x213d1c0
inline const StormModel & Manager::GetStormModel() const {
    return m_kValues;
}

// Linux XP2 RVA 0x21d5d20
inline const GameCore::Game::Climate::DroughtModel & Manager::GetDroughtModel() const {
    return m_kValues;
}

// Linux XP2 RVA 0x2730900
inline const GameCore::Game::Climate::ClimateDataModel & Manager::GetClimateModel() const { return m_kValues; }

} // namespace GameCore::Game::Climate
