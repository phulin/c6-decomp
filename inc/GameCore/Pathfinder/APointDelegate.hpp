#pragma once

#include "Libraries.hpp"

namespace GameCore::Pathfinder { class Instance; }

#include "fastdelegate/FastDelegate4.hpp"

namespace GameCore::Pathfinder {

using APointDelegate = fastdelegate::FastDelegate4<int, int, const void *, GameCore::Pathfinder::Instance *, int>;

} // namespace GameCore::Pathfinder
