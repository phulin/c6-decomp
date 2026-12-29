#pragma once

#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"

// Linux XP2 RVA 0x2667810
// Linux XP2 RVA 0x27c4170
template<class Component>
uint CoreComponentContainer<Component>::GetComponentCount() const {
    return static_cast<uint>(m_kComponents.size());
}

// Linux XP2 RVA 0x264c060
// Linux XP2 RVA 0x2815000
template<class Component>
const Component* CoreComponentContainer<Component>::GetComponentByIndex(uint index) const {
    return index < static_cast<uint>(m_kComponents.size()) ? m_kComponents[index].m_pkPtr.get() : nullptr;
}

// Linux XP2 RVA 0x264c090
// Linux XP2 RVA 0x27c4190
template<class Component>
Component* CoreComponentContainer<Component>::EditComponentByIndex(uint index) {
    return index < static_cast<uint>(m_kComponents.size()) ? m_kComponents[index].m_pkPtr.get() : nullptr;
}
