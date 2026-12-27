#pragma once

#include "Libraries.hpp"

namespace GameCore::Pathfinder { class Instance; }
namespace GameCore::Pathfinder { class WorkingNode; }

#include "fastdelegate/FastDelegate2.hpp"

namespace GameCore::Pathfinder {

using ANumExtraChildrenDelegate = fastdelegate::FastDelegate2<GameCore::Pathfinder::WorkingNode *, GameCore::Pathfinder::Instance *, int>;

} // namespace GameCore::Pathfinder
