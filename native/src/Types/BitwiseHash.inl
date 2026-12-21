#pragma once

#include <cstddef>
#include <cstdint>
#include <memory>

namespace std::MSVC2012::Detail {

// Linux XP2 RVA 0x20ea2f0
inline size_t _Hash_seq(const unsigned char* bytes, size_t count) {
    uint32_t value = 0x811c9dc5u;
    for (unsigned i = 0; i < count; ++i)
        value = (value ^ bytes[i]) * 0x1000193u;
    return value;
}

template<class Key>
struct _Bitwise_hash {
    // Linux XP2 RVA 0x2bfcd30
    size_t operator()(const Key& key) const {
        return _Hash_seq(reinterpret_cast<const unsigned char*>(std::addressof(key)), sizeof(key));
    }
};

} // namespace std::MSVC2012::Detail
