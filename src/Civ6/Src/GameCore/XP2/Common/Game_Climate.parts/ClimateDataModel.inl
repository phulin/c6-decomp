#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"

namespace GameCore::Game::Climate {

// Linux XP2 RVA 0x2730cd0
inline SeaLevelModel::SeaLevelModel() = default;

// Linux XP2 RVA 0x2730ce0
inline AtmosphereModel::AtmosphereModel() = default;

// Linux XP2 RVA 0x2730cf0
inline ResourceModel::ResourceModel() = default;

// Linux XP2 RVA 0x2730d00
inline StormModel::StormModel() = default;

// Linux XP2 RVA 0x2730d10
inline DroughtModel::DroughtModel() = default;

// Linux XP2 RVA 0x2730d20
inline OneOffModel::OneOffModel() = default;

// Linux XP2 RVA 0x2975250
inline ClimateDataModel::ClimateDataModel(FAutoArchive &) {}

} // namespace GameCore::Game::Climate
