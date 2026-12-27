#pragma once

#include "Libraries.hpp"

namespace GameCore::Pathfinder { class Instance; }
namespace GameCore::Pathfinder { class WorkingNode; }

#include "FixedPointT.hpp"
#include "fastdelegate/FastDelegate5.hpp"

namespace GameCore::Pathfinder {

using ACostDelegate = fastdelegate::FastDelegate5<GameCore::Pathfinder::WorkingNode *, GameCore::Pathfinder::WorkingNode *, int, const void *, GameCore::Pathfinder::Instance *, FixedPointT<8> >;

} // namespace GameCore::Pathfinder
