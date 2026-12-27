#pragma once

#include "Libraries.hpp"

namespace GameCore::Pathfinder { class Instance; }

#include "fastdelegate/FastDelegate2.hpp"

namespace GameCore::Pathfinder {

using ABeginDelegate = fastdelegate::FastDelegate2<const void *, GameCore::Pathfinder::Instance *, void>;

} // namespace GameCore::Pathfinder
