#pragma once

#include "Libraries.hpp"

namespace GameEffects { class IModifierFactory; }

namespace GameEffects {

using ModifierFactoryReference = std::shared_ptr<GameEffects::IModifierFactory>;

} // namespace GameEffects
