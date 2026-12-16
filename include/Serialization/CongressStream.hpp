#pragma once

#include "Serialization/Stream.hpp"

namespace GameCore::Congress {
struct Manager;
struct Discussion;
struct Resolution;
struct ResolutionTarget;
}

namespace Serialization {

OStream& operator<<(OStream&, const GameCore::Congress::Manager&);
IStream& operator>>(IStream&, GameCore::Congress::Manager&);
OStream& operator<<(OStream&, const GameCore::Congress::Discussion&);
IStream& operator>>(IStream&, GameCore::Congress::Discussion&);
OStream& operator<<(OStream&, const GameCore::Congress::Resolution&);
IStream& operator>>(IStream&, GameCore::Congress::Resolution&);
OStream& operator<<(OStream&, const GameCore::Congress::ResolutionTarget&);
IStream& operator>>(IStream&, GameCore::Congress::ResolutionTarget&);

} // namespace Serialization
