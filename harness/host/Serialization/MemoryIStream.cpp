#include "Serialization/MemoryIStream.hpp"
#include "Platform/MemoryBuffer.inl"
#include "Serialization/IStream.inl"
#include "fastdelegate/FastDelegate1.inl"

// Civ6 compiled these inline here.
inline fastdelegate::DelegateMemento::DelegateMemento() : m_pthis(nullptr), m_pFunction(nullptr) {}
inline void fastdelegate::DelegateMemento::SetMementoFrom(const DelegateMemento& right) {
    m_pFunction = right.m_pFunction;
    m_pthis = right.m_pthis;
}
inline bool fastdelegate::DelegateMemento::operator!() const { return !m_pthis && !m_pFunction; }

namespace Platform { void* memcpy(void* destination, const void* source, size_t bytes); }

namespace Serialization {

// Linux Civ6 VA 0x2f68af0
inline bool MemoryIStream::IsMemoryStream() const { return true; }

// Linux Civ6 VA 0x3c5405c
MemoryIStream::MemoryIStream() {}

// Linux Civ6 VA 0x3c54074
MemoryIStream::MemoryIStream(const void* bytes, std::size_t size) : m_kBuffer(const_cast<void*>(bytes), size) {}

// Linux Civ6 VA 0x3c5408c
MemoryIStream::MemoryIStream(const Platform::MemoryBuffer& buffer)
    : m_kBuffer(const_cast<unsigned char*>(buffer.GetBytes()), buffer.GetOffset()) {}

// Linux Civ6 VA 0x3c540ae
MemoryIStream::~MemoryIStream() {}

// Linux Civ6 VA 0x3c540ea
void MemoryIStream::Open(const void* bytes, std::size_t size) {
    m_kBuffer.m_pBytes = static_cast<unsigned char*>(const_cast<void*>(bytes));
    m_kBuffer.m_nCapacity = size;
    m_kBuffer.m_nOffset = 0;
}

// Linux Civ6 VA 0x3c540fc
void MemoryIStream::Open(const Platform::MemoryBuffer& buffer) {
    m_kBuffer.m_pBytes = buffer.m_pBytes;
    m_kBuffer.m_nCapacity = buffer.m_nOffset;
    m_kBuffer.m_nOffset = 0;
}

// Linux Civ6 VA 0x3c54114
bool MemoryIStream::IsOpen() const { return m_kBuffer.GetBytes() != nullptr; }

// Linux Civ6 VA 0x3c5411e
const unsigned char* MemoryIStream::GetBytes() const { return m_kBuffer.GetBytes(); }

// Linux Civ6 VA 0x3c54124
std::size_t MemoryIStream::GetOffset() const { return m_kBuffer.GetOffset(); }

// Linux Civ6 VA 0x3c5412a
void MemoryIStream::SetOffset(std::size_t offset) { m_kBuffer.SetOffset(offset); }

// Linux Civ6 VA 0x3c54130
std::size_t MemoryIStream::GetSize() const { return m_kBuffer.GetCapacity(); }

// Linux Civ6 VA 0x3c54136
void MemoryIStream::Read(const ReadRequest& request, Platform::Allocator& allocator, bool copy) {
    Platform::MemoryBuffer buffer(&allocator, 0);
    Read(request, buffer, copy);
}

// Linux Civ6 VA 0x3c5419c
void MemoryIStream::Read(const ReadRequest& request, void* bytes, std::size_t size) {
    Platform::MemoryBuffer buffer(bytes, size);
    ReadRequest unaligned(request);
    unaligned.m_uiAlignment = 0;
    Read(unaligned, buffer, true);
}

// Linux Civ6 VA 0x3c54216
void MemoryIStream::Read(const ReadRequest& request, Platform::MemoryBuffer& buffer, bool copy) {
    std::size_t start = request.m_uiStart;
    if (start == static_cast<unsigned int>(ReadRequest::START_AT_CURRENT_OFFSET)) start = m_kBuffer.GetOffset();
    const std::size_t size = m_kBuffer.GetCapacity();
    if (start < size) {
        const std::size_t count = start + request.m_uiSize > size ? size - start : request.m_uiSize;
        const std::size_t alignment = request.m_uiAlignment;
        // Point at the stream's own bytes when the caller allows it and they
        // are aligned.
        if (copy || buffer.GetBytes() != nullptr ||
            (alignment != 0 && reinterpret_cast<std::size_t>(m_kBuffer.GetBytes() + start) % alignment != 0)) {
            if (buffer.GrowToFit(count, alignment)) {
                Platform::memcpy(buffer.GetBytes(), m_kBuffer.GetBytes() + start, count);
                buffer.SetOffset(count);
            }
        } else {
            buffer.m_pBytes = m_kBuffer.GetBytes() + start;
            buffer.m_nCapacity = count;
            buffer.m_nOffset = count;
            buffer.m_pAlloc = nullptr;
        }
        const std::size_t end = start + count;
        m_kBuffer.SetOffset(m_kBuffer.GetOffset() > end ? m_kBuffer.GetOffset() : end);
    }
    if (!request.m_Callback.empty()) request.m_Callback(buffer);
}

// Linux Civ6 VA 0x3c5430e
void MemoryIStream::Block() {}

// Linux Civ6 VA 0x3c54310
void MemoryIStream::Recieve(unsigned int) {}

// Linux Civ6 VA 0x3c54312
unsigned int MemoryIStream::OutstandingRequests() { return 0; }

} // namespace Serialization
