#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseConnection1; }

namespace GameCore::WorldBuilder {

using IDatabasePtr = ::Database::IDatabaseConnection1 *;

} // namespace GameCore::WorldBuilder
