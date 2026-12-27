#pragma once

#include "Libraries.hpp"

#include "GameCore/EmergencyTypes.hpp"
#include "GameCore/PlayerTypes.hpp"

namespace GameEffects {

using EmergencyReference = std::tuple<GameCore::PlayerTypes, GameCore::EmergencyTypes, int>;

} // namespace GameEffects
