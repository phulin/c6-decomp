#pragma once

#include "Serialization/OStream.hpp"

namespace Serialization {

// Linux Civ6 VA 0x2f66ea0
inline OStream::~OStream() {}

// Linux Civ6 VA 0x3c53d60
inline bool OStream::IsMemoryStream() const { return false; }

} // namespace Serialization
