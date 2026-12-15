#include "GameCore/Game/NationalParks/Candidates.hpp"

namespace Simulation::CultureOperations {

std::span<ParkCandidates::Entry> ParkCandidates::Values() { return {entries.get(), size}; }

} // namespace Simulation::CultureOperations
