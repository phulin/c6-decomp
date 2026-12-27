#pragma once

#include "Libraries.hpp"

namespace Serialization { class OStream; }

template<class IComponentContainer, unsigned int HEADER_VERSION, unsigned int MAX_NAME_SIZE>
class CoreComponentContainerWriter {
public:
    const IComponentContainer * m_pkContainer;
    // XP2 declaration 0x2a45ee0
    CoreComponentContainerWriter(const IComponentContainer * pkContainer);
    // XP2 declaration 0x2a45ef0
    bool WriteComponents(::Serialization::OStream & saveTo) const;
};
