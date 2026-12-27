#pragma once

#include "Libraries.hpp"

#include "GameCore/AllianceTypes.hpp"
#include "GameCore/PlayerTypes.hpp"

namespace GameEffects {

using AllianceReference = std::tuple<GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::AllianceTypes>;

} // namespace GameEffects
