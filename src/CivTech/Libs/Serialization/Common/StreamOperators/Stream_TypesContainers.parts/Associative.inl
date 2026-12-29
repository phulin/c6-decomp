#pragma once

#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.parts/Sequence.inl"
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
