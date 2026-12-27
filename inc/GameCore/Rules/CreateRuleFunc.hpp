#pragma once

#include "Libraries.hpp"

namespace GameCore::Rules { class IInstance; }

namespace GameCore::Rules {

using CreateRuleFunc = std::function<GameCore::Rules::IInstance *()>;

} // namespace GameCore::Rules
