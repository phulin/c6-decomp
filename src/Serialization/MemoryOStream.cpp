#include "Serialization/MemoryOStream.hpp"
#include "GameCore/Map/Plot/Yields.hpp"

#include <algorithm>

namespace Serialization {
namespace {
const GameCore::AI::ValueManager& emptyDefinitions() {
    static const GameCore::AI::ValueManager definitions{};
    return definitions;
}
} // namespace

// Linux Civ6 VA 0x3c54316
MemoryOStream::MemoryOStream() : OStream{sink, emptyDefinitions(), {}}, sink(this) {}

// Linux XP2 RVA 0x2a46cb0
MemoryOStream::~MemoryOStream() = default;

// Linux XP2 RVA 0x2c02590
bool MemoryOStream::IsMemoryStream() const { return true; }

// Linux Civ6 VA 0x3c54386
const unsigned char* MemoryOStream::GetBytes() const { return m_kBuffer.m_pBytes; }

// Linux Civ6 VA 0x3c5438c
std::size_t MemoryOStream::GetOffset() const { return m_kBuffer.m_nOffset; }

// Linux Civ6 VA 0x3c54398
int MemoryOStream::Write(const void* data, std::size_t size) {
    if (size > SIZE_MAX - GetOffset()) return 1;
    const auto required = GetOffset() + size;
    const auto capacity = m_kBuffer.m_nCapacity;
    if (required > capacity && !m_kBuffer.GrowToFit(std::max(required, capacity * 2))) return 1;
    m_kBuffer.Append(data, size);
    return 0;
}

std::streambuf::int_type MemoryOStream::overflow(int_type c) {
    if (traits_type::eq_int_type(c, traits_type::eof())) return traits_type::not_eof(c);
    const char byte = traits_type::to_char_type(c);
    return Write(&byte, 1) ? traits_type::eof() : c;
}

std::streamsize MemoryOStream::xsputn(const char* data, std::streamsize size) {
    return Write(data, size) ? 0 : size;
}

} // namespace Serialization
