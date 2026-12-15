#pragma once

#include "GameEffects/Effects/Attachment.hpp"

namespace Simulation::Modifiers {

bool AttachLayer(const AttachmentBindings& data, GameEffects::ModifierSystem& system, PlotCoord location,
                 Id layer, const std::string& modifier, const ModifierArguments& arguments);

} // namespace Simulation::Modifiers
