#pragma once

#include "Libraries.hpp"

namespace Serialization { class OStream; }

namespace Serialization {

template<class ElementType, class ContainerType>
struct SerializeFromAssociativeContainer {
    ::Serialization::OStream & m_saveTo;
    ContainerType & m_container;
    // XP2 declaration 0x21ad2c0
    // XP2 declaration 0x2699b20
    // XP2 declaration 0x269adc0
    // XP2 declaration 0x2ac77d0
    // XP2 declaration 0x2ad2aa0
    // XP2 declaration 0x2ad3b80
    // XP2 declaration 0x2add810
    // XP2 declaration 0x2add9b0
    // XP2 declaration 0x2addb30
    // XP2 declaration 0x2addd90
    // XP2 declaration 0x2bab7f0
    // XP2 declaration 0x2bab9c0
    SerializeFromAssociativeContainer(::Serialization::OStream & saveTo, ContainerType & container);
    // XP2 declaration 0x21ad2f0
    // XP2 declaration 0x2699b50
    // XP2 declaration 0x269adf0
    // XP2 declaration 0x2ac7810
    // XP2 declaration 0x2ad2ad0
    // XP2 declaration 0x2ad3bb0
    // XP2 declaration 0x2add840
    // XP2 declaration 0x2add9e0
    // XP2 declaration 0x2addb60
    // XP2 declaration 0x2adddc0
    // XP2 declaration 0x2bab820
    // XP2 declaration 0x2bab9f0
    void operator()(const ElementType & i);
};

} // namespace Serialization
