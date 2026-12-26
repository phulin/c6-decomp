#include "../../../src/Serialization/IStream.inl"
#include "../../../src/Serialization/OStream.inl"

// The stream operators for a type the game library never streams.
namespace Serialization {

// Linux Civ6 VA 0x2f66c90
template IStream& IStream::operator>>(uint64&);

// Linux Civ6 VA 0x2f66da0
template OStream& OStream::operator<<(const uint64&);

} // namespace Serialization
