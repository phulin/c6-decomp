#include "Serialization/MemoryOStream.hpp"
#include "au/Serialization/MemoryOStream.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2c02590
bool MemoryOStream::IsMemoryStream() const { return true; }

} // namespace Serialization
