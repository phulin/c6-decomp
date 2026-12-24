#include "Serialization/MemoryOStream.hpp"
#include "Platform/MemoryBuffer.inl"
#include "Serialization/OStream.inl"

namespace Serialization {

// Linux Civ6 VA 0x3c5449a
inline MemoryOStream::~MemoryOStream() {}

// Linux Civ6 VA 0x2f68b60
inline bool MemoryOStream::IsMemoryStream() const { return true; }

// Linux Civ6 VA 0x3c54316
MemoryOStream::MemoryOStream() {}

// Linux Civ6 VA 0x3c5432e
MemoryOStream::MemoryOStream(void* bytes, std::size_t capacity) : m_kBuffer(bytes, capacity) {}

// Linux Civ6 VA 0x3c54346
MemoryOStream::MemoryOStream(Platform::Allocator& allocator, std::size_t capacity) : m_kBuffer(&allocator, capacity) {}

// Linux Civ6 VA 0x3c5435e
void MemoryOStream::Open(void* bytes, std::size_t capacity) { m_kBuffer.Init(bytes, capacity); }

// Linux Civ6 VA 0x3c54368
void MemoryOStream::Open(Platform::Allocator& allocator, std::size_t capacity) { m_kBuffer.Init(&allocator, capacity); }

// Linux Civ6 VA 0x3c54372
bool MemoryOStream::IsOpen() const { return m_kBuffer.GetAllocator() != nullptr || m_kBuffer.GetBytes() != nullptr; }

// Linux Civ6 VA 0x3c54386
const unsigned char* MemoryOStream::GetBytes() const { return m_kBuffer.GetBytes(); }

// Linux Civ6 VA 0x3c5438c
std::size_t MemoryOStream::GetOffset() const { return m_kBuffer.GetOffset(); }

// Linux Civ6 VA 0x3c54392
void MemoryOStream::SetOffset(std::size_t offset) { m_kBuffer.SetOffset(offset); }

// Linux Civ6 VA 0x3c54398
int MemoryOStream::Write(const void* bytes, std::size_t count) {
    const std::size_t capacity = m_kBuffer.GetCapacity();
    const std::size_t needed = m_kBuffer.GetOffset() + count;
    if (capacity < needed) {
        const std::size_t doubled = capacity * 2;
        if (!m_kBuffer.GrowToFit(needed > doubled ? needed : doubled)) return 1;
    }
    m_kBuffer.Append(bytes, count);
    return 0;
}

// Linux Civ6 VA 0x3c543ea
int MemoryOStream::Write(const Platform::MemoryBuffer& buffer) {
    const std::size_t count = buffer.GetOffset();
    const std::size_t capacity = m_kBuffer.GetCapacity();
    const std::size_t needed = m_kBuffer.GetOffset() + count;
    if (capacity < needed) {
        const std::size_t doubled = capacity * 2;
        if (!m_kBuffer.GrowToFit(needed > doubled ? needed : doubled)) return 1;
    }
    m_kBuffer.Append(buffer.GetBytes(), count);
    return 0;
}

} // namespace Serialization
