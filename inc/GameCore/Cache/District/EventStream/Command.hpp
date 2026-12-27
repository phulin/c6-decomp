#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::District::EventStream {

enum class Command : int { CREATE = 0, DESTROY = 1, UPDATE = 2, };

} // namespace GameCore::Cache::District::EventStream
