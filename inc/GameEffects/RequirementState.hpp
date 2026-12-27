#pragma once

#include "Libraries.hpp"

namespace GameEffects {

enum class RequirementState : int { Met = 0, NotMet = 1, AlwaysMet = 2, NeverMet = 3, MetOnce = 4, };

} // namespace GameEffects
