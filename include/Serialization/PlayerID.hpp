#pragma once

#include "Simulation/Initialization/Types.hpp"

#include <iosfwd>

namespace Simulation::Initialization {

std::ostream& WritePlayerID(std::ostream&, Id);
std::istream& ReadPlayerID(std::istream&, Id&);

} // namespace Simulation::Initialization
