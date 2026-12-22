#pragma once

#include "CoreComponentContainerWriter.hpp"

// Linux XP2 RVA 0x2a45ee0
template<class Container, unsigned Version, unsigned MaxNameSize>
CoreComponentContainerWriter<Container, Version, MaxNameSize>::
    CoreComponentContainerWriter(const Container* container) : m_pkContainer(container) {}
