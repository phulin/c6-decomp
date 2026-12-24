#pragma once

#include "Serialization/Array.inl"
#include "Serialization/ContainerStreams.hpp"

namespace Serialization {

// Free templates called by the XP2 target streams.
template<class T, class Default>
IStream& ReadVersioned(IStream&, T&, int, int&&, Default&&);

} // namespace Serialization
