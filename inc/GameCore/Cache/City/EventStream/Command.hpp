#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::City::EventStream {

enum class Command : int { INVALID = 0, CREATE = 1, DESTROY = 2, UPDATE = 3, };

} // namespace GameCore::Cache::City::EventStream
