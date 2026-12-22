#pragma once

#include "CoreComponentContainerReader.hpp"

// Linux XP2 RVA 0x2a45d20
template<class Container, unsigned Version, unsigned MaxNameSize>
CoreComponentContainerReader<Container, Version, MaxNameSize>::
    CoreComponentContainerReader(Container* container) : m_pkContainer(container) {}
