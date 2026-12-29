#include "CivTech/Libs/Serialization/Common/Serialization_MemoryStreams.h"
#include "Reconstruction/src/Serialization/MemoryOStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"

namespace Serialization {

// Linux XP2 RVA 0x2c02590
bool MemoryOStream::IsMemoryStream() const { return true; }

} // namespace Serialization

#ifdef _MSC_VER
#include "Reconstruction/inc/Serialization/MemoryIStream.hpp"
#include "CivTech/Libs/Platform/Common/Platform_IO.h"

namespace Platform {
void* memcpy(void*, const void*, std::size_t);
}

namespace Serialization {

// Windows XP2 memory streams, virtual tables at 0xabfec0 and 0xabff20.
MemoryIStream::MemoryIStream() = default;
MemoryIStream::MemoryIStream(const void* data, std::size_t size)
    : m_kBuffer(const_cast<void*>(data), size) {}
MemoryIStream::~MemoryIStream() = default;

void MemoryIStream::Open(const void* data, std::size_t size) {
    m_kBuffer.m_pBytes = static_cast<byte*>(const_cast<void*>(data));
    m_kBuffer.m_nCapacity = size;
    m_kBuffer.m_nOffset = 0;
}

bool MemoryIStream::IsOpen() const { return m_kBuffer.m_pBytes != nullptr; }
bool MemoryIStream::IsMemoryStream() const { return true; }
const unsigned char* MemoryIStream::GetBytes() const { return m_kBuffer.m_pBytes; }
std::size_t MemoryIStream::GetSize() const { return m_kBuffer.m_nCapacity; }
std::size_t MemoryIStream::GetOffset() const { return m_kBuffer.m_nOffset; }
void MemoryIStream::SetOffset(std::size_t offset) { m_kBuffer.m_nOffset = offset; }

// Reads finish synchronously. Both wait functions share a return instruction.
void MemoryIStream::Block() {}
void MemoryIStream::Recieve(unsigned int) {}
unsigned int MemoryIStream::OutstandingRequests() { return 0; }

void MemoryIStream::Read(const ReadRequest& request, Platform::Allocator& alloc, bool copy) {
    Platform::MemoryBuffer result(&alloc, 0);
    Read(request, result, copy);
}

void MemoryIStream::Read(const ReadRequest& request, void* bytes, std::size_t capacity) {
    Platform::MemoryBuffer result(bytes, capacity);
    ReadRequest local(request);
    local.m_uiAlignment = 0;
    Read(local, result, true);
}

void MemoryIStream::Read(const ReadRequest& request, Platform::MemoryBuffer& result, bool copy) {
    auto start = request.m_uiStart;
    if (start == static_cast<std::size_t>(ReadRequest::START_AT_CURRENT_OFFSET))
        start = m_kBuffer.m_nOffset;
    if (start < m_kBuffer.m_nCapacity) {
        const auto size = std::min(request.m_uiSize, m_kBuffer.m_nCapacity - start);
        auto* source = m_kBuffer.m_pBytes + start;
        const auto alignment = request.m_uiAlignment;
        // A read can borrow the source only when no destination was supplied.
        if (!copy && !result.m_pBytes &&
            (!alignment || reinterpret_cast<uintptr_t>(source) % alignment == 0)) {
            result.m_pBytes = source;
            result.m_nCapacity = size;
            result.m_pAlloc = nullptr;
            result.m_nOffset = size;
        } else if (result.GrowToFit(size, alignment)) {
            if (size) Platform::memcpy(result.m_pBytes, source, size);
            result.m_nOffset = size;
        }
        m_kBuffer.m_nOffset = std::max(m_kBuffer.m_nOffset, start + size);
    }
    if (!request.m_Callback.empty()) request.m_Callback(result);
}

MemoryOStream::MemoryOStream() = default;
MemoryOStream::MemoryOStream(Platform::Allocator& alloc, std::size_t size)
    : m_kBuffer(&alloc, size) {}

bool MemoryOStream::IsOpen() const { return m_kBuffer.m_pAlloc || m_kBuffer.m_pBytes; }
const unsigned char* MemoryOStream::GetBytes() const { return m_kBuffer.m_pBytes; }
std::size_t MemoryOStream::GetOffset() const { return m_kBuffer.m_nOffset; }
void MemoryOStream::SetOffset(std::size_t offset) { m_kBuffer.m_nOffset = offset; }

// The game doubles capacity unless the write itself needs more.
static inline bool ReserveWrite(Platform::MemoryBuffer& dest, std::size_t size) {
    if (size > SIZE_MAX - dest.m_nOffset) return false;
    const auto end = dest.m_nOffset + size;
    return end <= dest.m_nCapacity || dest.GrowToFit(std::max(2 * dest.m_nCapacity, end));
}

int MemoryOStream::Write(const void* bytes, std::size_t size) {
    if (!ReserveWrite(m_kBuffer, size)) return Platform::IO_FAILED;
    m_kBuffer.Append(bytes, size);
    return Platform::IO_OK;
}

int MemoryOStream::Write(const Platform::MemoryBuffer& source) {
    const auto size = source.m_nOffset;
    if (!ReserveWrite(m_kBuffer, size)) return Platform::IO_FAILED;
    m_kBuffer.Append(source.m_pBytes, size);
    return Platform::IO_OK;
}

} // namespace Serialization
#endif
