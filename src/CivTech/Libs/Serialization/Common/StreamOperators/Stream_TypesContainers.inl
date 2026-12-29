#pragma once

#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include <EASTL/hash_map.h>

namespace Serialization {

// Linux XP2 RVA 0x2ba90d0
// Linux XP2 RVA 0x2bab8b0
template<class Key, class Value>
OStream& operator<<(OStream& stream, const eastl::hash_map<Key, Value>& map) {
    using Writer = SerializeFromAssociativeContainer<eastl::pair<Key, Value>,
                                                     const eastl::hash_map<Key, Value>>;
    eastl::for_each(map.begin(), map.end(), Writer(stream, map));
    return stream;
}

// Linux XP2 RVA 0x2bab7f0
// Linux XP2 RVA 0x2bab9c0
template<class ElementType, class ContainerType>
SerializeFromAssociativeContainer<ElementType, ContainerType>::SerializeFromAssociativeContainer(
    OStream& saveTo, ContainerType& container)
    : m_saveTo(saveTo), m_container(container) {
    m_saveTo << static_cast<unsigned>(container.size());
}

// Linux XP2 RVA 0x2bab820
// Linux XP2 RVA 0x2bab9f0
template<class ElementType, class ContainerType>
void SerializeFromAssociativeContainer<ElementType, ContainerType>::operator()(const ElementType& element) {
    m_saveTo << element;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace Serialization {

// Linux XP2 RVA 0x1ff5430
// Linux XP2 RVA 0x264bed0
template<class A, String::Encoding E>
OStream& operator<<(OStream& stream, const String::BasicT<A, E>& value) {
    static_assert(E == String::ASCII || E == String::UTF8, "Expected a byte string");
    const unsigned length = static_cast<unsigned>(value.GetLength());
    stream << length;
    stream.Write(value.c_str(), length);
    return stream;
}

// Linux XP2 RVA 0x1ff4d20
// Linux XP2 RVA 0x264d200
template<class A, String::Encoding E>
IStream& operator>>(IStream& stream, String::BasicT<A, E>& value) {
    static_assert(E == String::ASCII || E == String::UTF8, "Expected a byte string");
    unsigned length;
    stream >> length;
    if (length != 0) {
        if (length <= 2048) {
            auto* bytes = static_cast<char*>(__builtin_alloca(length));
            stream.Read(IStream::ReadRequest(length, 16), bytes, length);
            stream.Block();
            value.Assign(bytes, length);
        } else {
            ::Types::Vector<char, ::Types::LinearAlloc::Default<1, 0>> bytes(length);
            bytes.resize(length);
            stream.Read(IStream::ReadRequest(length, 16), &bytes[0], length);
            stream.Block();
            value.Assign(&bytes[0], length);
        }
    }
    return stream;
}

} // namespace Serialization
