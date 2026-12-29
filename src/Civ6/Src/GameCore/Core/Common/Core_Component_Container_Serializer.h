#pragma once

#include "Reconstruction/inc/Libraries.hpp"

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

#include "Reconstruction/src/String/Buffer.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"

// Linux XP2 RVA 0x2a45d20
template<class Container, unsigned Version, unsigned MaxNameSize>
CoreComponentContainerReader<Container, Version, MaxNameSize>::
    CoreComponentContainerReader(Container* container) : m_pkContainer(container) {}

// Linux XP2 RVA 0x2a45d30
template<class Container, unsigned Version, unsigned MaxNameSize>
bool CoreComponentContainerReader<Container, Version, MaxNameSize>::ReadComponents(
    Serialization::IStream& loadFrom) {
    bool success = true;
    unsigned version;
    loadFrom >> version;
    if (version <= Version) {
        unsigned count = 0;
        loadFrom >> count;
        for (unsigned i = 0; i < count; ++i) {
            // XP2 expects a component name shorter than MaxNameSize,
            // leaving one byte for its terminator.
            unsigned nameSize;
            loadFrom >> nameSize;
            String::Buffer<MaxNameSize, String::ASCII> name;
            {
                auto writer = name.GetBufferWriter();
                loadFrom.Read(Serialization::IStream::ReadRequest(nameSize, 16),
                              static_cast<char*>(writer), nameSize);
                writer.GetBuffer()[nameSize] = '\0';
            }
            unsigned blockSize;
            loadFrom >> blockSize;
            auto* component = m_pkContainer->EditComponentByName(name.c_str());
            if (component)
                success &= component->Read(loadFrom, blockSize);
            else
                loadFrom.SetOffset(loadFrom.GetOffset() + blockSize);
        }
    }
    return success;
}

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
