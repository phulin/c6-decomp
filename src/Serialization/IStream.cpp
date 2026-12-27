#include "Serialization/IStream.inl"
#include "fastdelegate/FastDelegate1.inl"
#include "au/Serialization/IStream.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x1fcdb20
IStream::ReadRequest::ReadRequest(size_t size, size_t alignment)
    : m_uiStart(UINT32_MAX), m_uiSize(size), m_uiAlignment(alignment) {}

// Linux XP2 RVA 0x2d25360
size_t IStream::GetSizeLeft() const {
    return GetOffset() < GetSize() ? GetSize() - GetOffset() : 0;
}

// Civ6 VA 0x3c53d5c
bool IStream::IsMemoryStream() const { return false; }





















template IStream& IStream::operator>>(char&);
template IStream& IStream::operator>>(int64&);
template IStream& IStream::operator>>(double&);

} // namespace Serialization
