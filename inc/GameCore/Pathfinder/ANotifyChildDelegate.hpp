#pragma once

#include "Libraries.hpp"

namespace GameCore::Pathfinder { class Instance; }
namespace GameCore::Pathfinder { class WorkingNode; }

#include "fastdelegate/FastDelegate5.hpp"

namespace GameCore::Pathfinder {

using ANotifyChildDelegate = fastdelegate::FastDelegate5<GameCore::Pathfinder::WorkingNode *, GameCore::Pathfinder::WorkingNode *, int, const void *, GameCore::Pathfinder::Instance *, int>;

} // namespace GameCore::Pathfinder
