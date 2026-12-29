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
