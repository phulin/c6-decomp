#pragma once

#include "Libraries.hpp"

namespace GameEffects {

enum class AttachModifierResultCode : int { Success = 0, UnsupportedType = 1, InvalidArguments = 2, UnknownError = 3, StackLimitReached = 4, };

} // namespace GameEffects
