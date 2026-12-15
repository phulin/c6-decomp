#pragma once

#include "Serialization/Array.hpp"
#include "GameCore/Optional.hpp"

namespace Simulation::MessageStream {

void WriteTracked(std::ostream& out, FixedPointT<8> total, bool includeSteps,
                  const GameCore::Optional<FixedPointT<8>>& minimum,
                  const GameCore::Optional<FixedPointT<8>>& maximum, std::size_t count);
int ReadTracked(std::istream& in, FixedPointT<8>& total, bool& includeSteps,
                GameCore::Optional<FixedPointT<8>>& minimum, GameCore::Optional<FixedPointT<8>>& maximum);

} // namespace Simulation::MessageStream
