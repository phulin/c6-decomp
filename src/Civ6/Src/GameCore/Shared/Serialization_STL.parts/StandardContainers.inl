#pragma once

#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include <map>
#include <vector>

// Streams of the standard library's containers.
namespace Serialization {

// Linux XP2 RVA 0x24306c0
// Linux XP2 RVA 0x2430810
template<class T, class Allocator>
OStream& operator<<(OStream& stream, const std::vector<T, Allocator>& values) {
    stream << static_cast<unsigned>(values.size());
    for (const T value : values) stream << value;
    return stream;
}

// Linux XP2 RVA 0x24307a0
// Linux XP2 RVA 0x24308b0
template<class T, class Allocator>
IStream& operator>>(IStream& stream, std::vector<T, Allocator>& values) {
    unsigned count = 0;
    stream >> count;
    values.resize(count);
    for (unsigned i = 0; i < count; ++i) stream >> values[i];
    return stream;
}

// Linux XP2 RVA 0x2906720
template<class Key, class Value>
OStream& operator<<(OStream& stream, const std::map<Key, Value>& map) {
    stream << static_cast<unsigned>(map.size());
    for (const auto entry : map) {
        stream << entry.first;
        stream << entry.second;
    }
    return stream;
}

// Linux XP2 RVA 0x2907c30
template<class Key, class Value>
IStream& operator>>(IStream& stream, std::map<Key, Value>& map) {
    unsigned count = 0;
    stream >> count;
    for (unsigned i = 0; i < count; ++i) {
        Key key;
        Value value;
        stream >> key;
        stream >> value;
        map.emplace(key, value);
    }
    return stream;
}

} // namespace Serialization
