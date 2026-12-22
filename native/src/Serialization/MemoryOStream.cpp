#include "Serialization/MemoryOStream.hpp"

namespace Serialization {

// Linux XP2 RVA 0x2c02590
bool MemoryOStream::IsMemoryStream() const { return true; }

} // namespace Serialization
