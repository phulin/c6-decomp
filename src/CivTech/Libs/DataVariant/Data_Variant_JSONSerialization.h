#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data {

enum class JSONResult : int { Success = 0, Partial = 1, Failed = 2, };

} // namespace Data

namespace Data {

enum class JSONOptions : int { None = 0, WriteKeyNames = 1, };

} // namespace Data
