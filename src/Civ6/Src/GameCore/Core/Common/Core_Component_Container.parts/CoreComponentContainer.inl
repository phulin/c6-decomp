#pragma once

#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentIndex.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/src/String/Buffer.inl"

#include <utility>

// Linux XP2 RVA 0x2662330
// Linux XP2 RVA 0x2a45c70
template<class Component>
void CoreComponentContainer<Component>::AddComponent(Component* component, const char* name) {
    ComponentEntry entry;
    entry.m_pkPtr.reset(component);
    entry.m_szName = name ? name : "Unknown";
    entry.m_uiID = name ? GameCore::Utilities::MakeHash(name) : 0;
    m_kComponents.push_back(std::move(entry));
}

// Linux XP2 RVA 0x2a46c70
template<class Component>
const char* CoreComponentContainer<Component>::GetComponentNameByIndex(uint index) const {
    return index < static_cast<uint>(m_kComponents.size()) ? m_kComponents[index].m_szName.c_str() : nullptr;
}

// Linux XP2 RVA 0x26a8de0
template<class Component>
const Component* CoreComponentContainer<Component>::GetComponentByName(const char* name) const {
    if (!name) return nullptr;
    for (const auto& entry : m_kComponents)
        if (entry.m_szName.Compare(name) == 0) return entry.m_pkPtr.get();
    return nullptr;
}

// Linux XP2 RVA 0x2a46be0
template<class Component>
Component* CoreComponentContainer<Component>::EditComponentByName(const char* name) {
    if (!name) return nullptr;
    for (auto& entry : m_kComponents)
        if (entry.m_szName.Compare(name) == 0) return entry.m_pkPtr.get();
    return nullptr;
}
