#pragma once

#include "Libraries.hpp"

namespace GameEffects {

enum class ValidateDefinitionResult : int { Valid = 0, NotSupported = 1, InvalidArguments = 2, InvalidRequirements = 3, UnknownError = 4, MissingDefinition = 5, };

} // namespace GameEffects
