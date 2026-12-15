#include "Serialization/Tracked.hpp"

namespace Simulation::MessageStream {

FixedPointT<8> Bound(const GameCore::Optional<FixedPointT<8>>& value) { return value.Get(); }

FixedPointT<8> Bound(const std::optional<int>& value) { return FixedPointT<8>::FromRaw(*value); }

} // namespace Simulation::MessageStream
