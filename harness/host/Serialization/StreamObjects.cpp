#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace Serialization {

// Linux Civ6 VA 0x2f68b70
void OStream::WriteObject(const uint64& value) {
    Write(&value, sizeof(value));
}

// Linux Civ6 VA 0x2f68a60
void IStream::ReadObject(uint64& value) {
    ReadRequest request(sizeof(value), 16);
    Read(request, &value, sizeof(value));
    Block();
}

} // namespace Serialization
