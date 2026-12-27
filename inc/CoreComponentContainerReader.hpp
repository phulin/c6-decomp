#pragma once

#include "Libraries.hpp"

namespace Serialization { class IStream; }

template<class IComponentContainer, unsigned int HEADER_VERSION, unsigned int MAX_NAME_SIZE>
class CoreComponentContainerReader {
public:
    IComponentContainer * m_pkContainer;
    // XP2 declaration 0x2a45d20
    CoreComponentContainerReader(IComponentContainer * pkContainer);
    // XP2 declaration 0x2a45d30
    bool ReadComponents(::Serialization::IStream & loadFrom);
};
