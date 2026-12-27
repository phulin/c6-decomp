#pragma once

#include "Libraries.hpp"

namespace GameCore::Pathfinder { class Instance; }
namespace GameCore::Pathfinder { class WorkingNode; }

#include "fastdelegate/FastDelegate5.hpp"

namespace GameCore::Pathfinder {

using AGetExtraChildDelegate = fastdelegate::FastDelegate5<GameCore::Pathfinder::WorkingNode *, int, int &, int &, GameCore::Pathfinder::Instance *, int>;

} // namespace GameCore::Pathfinder
