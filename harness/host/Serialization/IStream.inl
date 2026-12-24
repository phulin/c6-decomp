#pragma once

#include "Serialization/IStream.hpp"

namespace Serialization {

// Linux Civ6 VA 0x396a6f0
inline void IStream::Skip(size_t bytes) { SetOffset(GetOffset() + bytes); }

} // namespace Serialization
