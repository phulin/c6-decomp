#pragma once

#include "Serialization/Hash.hpp"
#include "FixedPointT.hpp"

#include <bit>
#include <cstddef>

namespace Serialization {

// Linux XP2 RVA 0x2c9afe0
inline std::ostream& Write(std::ostream& out, const FixedPointT<8>& value) {
    return Simulation::MessageStream::Write(out, value.GetRaw());
}

// Linux XP2 RVA 0x2c9b010
inline std::istream& Read(std::istream& in, FixedPointT<8>& value) {
    std::int32_t raw;
    Simulation::MessageStream::Read(in, raw);
    value.SetRaw(raw);
    return in;
}

namespace detail {
// Catalog-dependent enums and objects need the caller's element stream operator.
struct ReadElement {
    template<class T>
    void operator()(std::istream& in, T& value) const {
        if constexpr (std::is_same_v<T, float>) {
            std::uint32_t bits;
            Simulation::MessageStream::Read(in, bits);
            value = std::bit_cast<float>(bits);
        } else if constexpr (std::is_integral_v<T>) {
            Simulation::MessageStream::Read(in, value);
        } else {
            Read(in, value);
        }
    }
};

struct WriteElement {
    template<class T>
    void operator()(std::ostream& out, const T& value) const {
        if constexpr (std::is_integral_v<T>) Simulation::MessageStream::Write(out, value);
        else Write(out, value);
    }
};
} // namespace detail

// Linux XP2 template Serialization.WriteIndexHashArray
template<class T, class Collection, class Writer = detail::WriteElement>
bool WriteIndexHashArray(std::ostream& out, const T* values, const Collection& definitions,
                         Writer write = {}) {
    const std::uint32_t count = definitions.GetCount();
    Simulation::MessageStream::Write(out, count);
    for (std::uint32_t i = 0; i < count; ++i) {
        Simulation::MessageStream::Write(out, std::uint32_t(definitions.At(i)->GetTypeHash()));
        write(out, values[i]);
    }
    return true;
}

// Linux XP2 template Serialization.ReadIndexHashArray
template<class T, class Collection, class Reader = detail::ReadElement>
bool ReadIndexHashArray(std::istream& in, T* values, const Collection& definitions,
                        Reader read = {}) {
    std::uint32_t count;
    Simulation::MessageStream::Read(in, count);
    for (std::uint32_t i = 0; i < count; ++i) {
        std::uint32_t hash;
        Simulation::MessageStream::Read(in, hash);
        const auto index = HashToIndex(hash, definitions);
        if (index >= 0) {
            read(in, values[index]);
        } else {
            T discarded;
            read(in, discarded);
        }
    }
    return true;
}

// Linux XP2 template Serialization.ReadIndexHashArrayVersioned
template<class T, class Default, class Collection, class Reader = detail::ReadElement>
bool ReadIndexHashArrayVersioned(std::istream& in, T* values, const Collection& definitions,
                                 int version, int&& required, Default&& fallback, Reader read = {}) {
    if (version >= required) return ReadIndexHashArray(in, values, definitions, read);
    for (const auto& row : definitions) values[row->GetCollectionIndex()] = fallback;
    return true;
}

// Linux XP2 template Serialization.ReadArrayVersioned
template<class T, class Default, class Reader = detail::ReadElement>
int ReadArrayVersioned(std::istream& in, T* values, std::size_t capacity,
                       int version, int&& required, Default fallback, Reader read = {}) {
    if (version < required) {
        for (std::size_t i = 0; i < capacity; ++i) values[i] = fallback;
        return static_cast<int>(capacity);
    }
    std::uint32_t count;
    Simulation::MessageStream::Read(in, count);
    for (std::uint32_t i = 0; i < count; ++i) {
        if (i < capacity) {
            read(in, values[i]);
        } else {
            T discarded;
            read(in, discarded);
        }
    }
    return static_cast<int>(count);
}

} // namespace Serialization
