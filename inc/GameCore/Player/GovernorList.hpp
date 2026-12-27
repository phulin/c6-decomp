#pragma once

#include "Libraries.hpp"

namespace GameCore::Governor { class Instance; }

#include "RecycledIDContainer.hpp"

namespace GameCore::Player {

using GovernorList = RecycledIDContainer<GameCore::Governor::Instance, 8, 16>;

} // namespace GameCore::Player
