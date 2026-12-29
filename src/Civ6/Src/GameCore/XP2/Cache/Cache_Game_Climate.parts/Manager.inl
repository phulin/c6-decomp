#pragma once

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Climate.h"

namespace GameCore::Cache::Game::Climate {

// Linux XP2 RVA 0x2730b30
inline ClimateDataHandler::ClimateDataHandler() {}

// Linux XP2 RVA 0x273df50
inline const ClimateDataHandler& Manager::GetClimateHandler() const { return m_kValues; }

// Linux XP2 RVA 0x273e2b0
inline ClimateDataHandler& Manager::EditClimateHandler() { return m_kValues; }

// Linux XP2 RVA 0x2c87b60
inline const SeaLevelModel& Manager::GetSeaLevelModel() const { return m_kValues; }

// Linux XP2 RVA 0x2c87bb0
inline const AtmosphereModel& Manager::GetAtmosphereModel() const { return m_kValues; }

// Linux XP2 RVA 0x2c87c40
inline const ResourceModel& Manager::GetResourceModel() const { return m_kValues; }

// Linux XP2 RVA 0x2c87c80
inline const StormModel& Manager::GetStormModel() const { return m_kValues; }

// Linux XP2 RVA 0x2c87d90
inline const DroughtModel& Manager::GetDroughtModel() const { return m_kValues; }

// Linux XP2 RVA 0x2c87e10
inline const ClimateDataModel& Manager::GetClimateModel() const { return m_kValues; }

} // namespace GameCore::Cache::Game::Climate
