#pragma once

#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include <EASTL/algorithm.h>

namespace Serialization {

// Linux XP2 RVA 0x29e13b0
template<class First, class Second>
OStream& operator<<(OStream& stream, const eastl::pair<First, Second>& value) {
    stream << value.first;
    stream << value.second;
    return stream;
}

// Linux XP2 RVA 0x29e1550
template<class First, class Second>
IStream& operator>>(IStream& stream, eastl::pair<First, Second>& value) {
    stream >> value.first;
    stream >> value.second;
    return stream;
}

// Linux XP2 RVA 0x1feffc0
template<class ElementType, class ContainerType>
SerializeFromSequenceContainer<ElementType, ContainerType>::SerializeFromSequenceContainer(
    OStream& saveTo, ContainerType& container)
    : m_saveTo(saveTo), m_container(container) {
    m_saveTo << static_cast<unsigned>(container.size());
}

// Linux XP2 RVA 0x1fefff0
template<class ElementType, class ContainerType>
void SerializeFromSequenceContainer<ElementType, ContainerType>::operator()(ElementType& element) {
    m_saveTo << element;
}

// Linux XP2 RVA 0x1fefe20
// Linux XP2 RVA 0x269f2d0
// Linux XP2 RVA 0x269fa60
// Linux XP2 RVA 0x282ae60
// Linux XP2 RVA 0x299f0c0
// Linux XP2 RVA 0x299fc40
// Linux XP2 RVA 0x29a0580
// Linux XP2 RVA 0x2a38a80
// Linux XP2 RVA 0x2a69590
// Linux XP2 RVA 0x2de14e0
template<class T, class Container>
void SerializeToSequenceContainer(IStream& stream, Container& container) {
    container.clear();
    unsigned count = 0;
    stream >> count;
    if (count) {
        container.reserve(count);
        for (unsigned i = 0; i < count; ++i) {
            container.push_back();
            stream >> container.back();
        }
    }
}

// Linux XP2 RVA 0x264f570
// Linux XP2 RVA 0x2af5670
template<class T, class A>
IStream& operator>>(IStream& stream, ::Types::Vector<T, A>& values) {
    SerializeToSequenceContainer<T>(stream, values);
    return stream;
}

// Linux XP2 RVA 0x1feff10
// Linux XP2 RVA 0x264f840
// Linux XP2 RVA 0x2af3f10
template<class T, class A>
OStream& operator<<(OStream& stream, const ::Types::Vector<T, A>& values) {
    using Writer = SerializeFromSequenceContainer<const T, const ::Types::Vector<T, A>>;
    eastl::for_each(values.begin(), values.end(), Writer(stream, values));
    return stream;
}

// Linux XP2 RVA 0x264e060
// Linux XP2 RVA 0x2650680
// Linux XP2 RVA 0x2651af0
// Linux XP2 RVA 0x286b1a0
// Linux XP2 RVA 0x29dc8a0
// Linux XP2 RVA 0x29e13e0
// Linux XP2 RVA 0x2a2e240
template<class T>
IStream& operator>>(IStream& stream, eastl::vector<T>& values) {
    SerializeToSequenceContainer<T>(stream, values);
    return stream;
}

// Linux XP2 RVA 0x264e610
// Linux XP2 RVA 0x2650c10
// Linux XP2 RVA 0x2652110
// Linux XP2 RVA 0x26a2af0
// Linux XP2 RVA 0x26a39e0
// Linux XP2 RVA 0x2868a60
// Linux XP2 RVA 0x29dcf30
// Linux XP2 RVA 0x29e1150
// Linux XP2 RVA 0x2a2e1e0
// Linux XP2 RVA 0x2a37a20
// Linux XP2 RVA 0x2a69a30
template<class T>
OStream& operator<<(OStream& stream, const eastl::vector<T>& values) {
    using Writer = SerializeFromSequenceContainer<const T, const eastl::vector<T>>;
    eastl::for_each(values.begin(), values.end(), Writer(stream, values));
    return stream;
}

} // namespace Serialization
