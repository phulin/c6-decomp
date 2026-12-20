#include "Data/VariantMap.hpp"

#include <cstring>
#include <stdexcept>

namespace Data {

const Variant* VariantMap::FindScalar(VariantKey key) const {
    const auto it = scalars.find(key);
    return it == scalars.end() ? nullptr : &it->second;
}

const ArrayVariant* VariantMap::FindBuffer(VariantKey key) const {
    const auto it = arrays.find(key);
    return it == arrays.end() ? nullptr : &it->second.value;
}

void VariantMap::SetBuffer(VariantKey key, const void* data, unsigned width, unsigned count) {
    if (!data || count > 0xffffff || std::uint64_t(width) * count > UINT32_MAX)
        throw std::invalid_argument("invalid attribute buffer");
    std::vector<unsigned char> bytes(width * count);
    if (!bytes.empty()) std::memcpy(bytes.data(), data, bytes.size());
    auto& slot = arrays[key];
    slot.bytes = std::move(bytes);
    slot.value.m_pBuffer = slot.bytes.data();
    slot.value.element_size = width;
    slot.value.flags = 0x21000000 | count;
}

// Unfiltered path for the simulator's scalar and plain buffer tables.
// Clear precedes reads even on self-assignment. Parent and signal stay local.
// Linux Civ6 VA 0x39699a0
void VariantMap::Copy(const VariantMap& source) {
    scalars.clear();
    arrays.clear();
    scalars = source.scalars;
    for (const auto& [key, slot] : source.arrays) {
        const auto& value = slot.value;
        if (value.m_pBuffer)
            SetBuffer(key, value.m_pBuffer, value.element_size, value.flags & 0xffffff);
    }
    manager = source.manager;
}

// Linux XP2 RVA 0x26932d0
VariantMap& VariantMap::operator=(const VariantMap& source) {
    Copy(source);
    return *this;
}

// Linux Civ6 VA 0x396b570
std::uint32_t VariantMap::GetType() const { return 0; }

} // namespace Data
