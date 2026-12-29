#pragma once

#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container_Serializer.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentIndex.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/HeapAllocator.inl"
#include "Reconstruction/src/Serialization/MemoryOStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include <cstring>

// Linux XP2 RVA 0x2a45ee0
template<class Container, unsigned Version, unsigned MaxNameSize>
CoreComponentContainerWriter<Container, Version, MaxNameSize>::
    CoreComponentContainerWriter(const Container* container) : m_pkContainer(container) {}

// Linux XP2 RVA 0x2a45ef0
template<class Container, unsigned Version, unsigned MaxNameSize>
bool CoreComponentContainerWriter<Container, Version, MaxNameSize>::WriteComponents(
    Serialization::OStream& saveTo) const {
    bool success = true;
    unsigned version = Version;
    saveTo << version;
    unsigned count = m_pkContainer->GetComponentCount();
    saveTo << count;
    if (count) {
        Platform::HeapAllocator<45, 0> allocator;
        Serialization::MemoryOStream buffer(allocator, 0x8000);
        for (unsigned i = 0; i < m_pkContainer->GetComponentCount(); ++i) {
            const auto* component = m_pkContainer->GetComponentByIndex(i);
            if (!component) continue;
            const char* name = m_pkContainer->GetComponentNameByIndex(i);
            if (name) {
                unsigned size = static_cast<unsigned>(std::strlen(name));
                saveTo << size;
                saveTo.Write(name, size);
                buffer.SetOffset(0);
                success &= component->Write(buffer);
                size = static_cast<unsigned>(buffer.GetOffset());
                saveTo << size;
                if (size) saveTo.Write(buffer.GetBytes(), size);
            } else {
                unsigned size = 7;
                saveTo << size;
                saveTo.Write("Unknown", size);
                size = 0;
                saveTo << size;
            }
        }
    }
    return success;
}
