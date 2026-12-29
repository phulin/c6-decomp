#pragma once

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "Reconstruction/src/Serialization/ContainerStreams.hpp"

namespace Serialization {

// Free templates called by the XP2 target streams.
template<class T, class Default>
IStream& ReadVersioned(IStream&, T&, int, int&&, Default&&);

} // namespace Serialization
