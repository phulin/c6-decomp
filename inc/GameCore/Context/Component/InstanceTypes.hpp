#pragma once

#include "Libraries.hpp"

#include "uint.hpp"

namespace GameCore::Context::Component {

enum class InstanceTypes : uint { GameInstance = static_cast<uint>(-1123915299), TutorialInstance = 1498005906, WorldBuilderManager = static_cast<uint>(-1495286464), ScriptingManager = static_cast<uint>(-2100756728), };

} // namespace GameCore::Context::Component
