#pragma once

#include "Serialization/SavedText.hpp"

namespace Localization { class String; }

namespace Serialization {
Simulation::SavedText SaveLabel(const Localization::String&, unsigned depth = 0);
}
