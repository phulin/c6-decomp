#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

template<class IChildComponent>
class CoreComponentContainer {
    struct ComponentEntry;
    using ComponentArray = std::vector<ComponentEntry, std::allocator<ComponentEntry> >;
    struct ComponentEntry {
        std::unique_ptr<IChildComponent, std::default_delete<IChildComponent> > m_pkPtr;
        uint m_uiID;
        ::String::Buffer<256, ::String::ASCII> m_szName;
    };
protected:
    ComponentArray m_kComponents;
public:
    // XP2 declaration 0x264c060
    // XP2 declaration 0x2815000
    const IChildComponent * GetComponentByIndex(uint uiIndex) const;
    // XP2 declaration 0x264c090
    // XP2 declaration 0x27c4190
    IChildComponent * EditComponentByIndex(uint uiIndex);
    // XP2 declaration 0x26a8de0
    const IChildComponent * GetComponentByName(const char * pszName) const;
    const IChildComponent * GetComponentByID(const uint) const;
    // XP2 declaration 0x2a46be0
    IChildComponent * EditComponentByName(const char * pszName);
    IChildComponent * EditComponentByID(uint);
    // XP2 declaration 0x2a46c70
    const char * GetComponentNameByIndex(uint uiIndex) const;
    // XP2 declaration 0x2667810
    // XP2 declaration 0x27c4170
    uint GetComponentCount() const;
protected:
    // XP2 declaration 0x2662330
    // XP2 declaration 0x2a45c70
    void AddComponent(IChildComponent * pkComponent, const char * pszName);
};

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

#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"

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
