#pragma once

#include "Libraries.hpp"

namespace GameEffects {

enum class CreateRequirementResultCode : int { Success = 0, UnsupportedType = 1, InvalidArguments = 2, UnknownError = 3, };

} // namespace GameEffects
