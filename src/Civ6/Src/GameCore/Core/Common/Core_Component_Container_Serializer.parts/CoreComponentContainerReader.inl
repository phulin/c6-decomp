#pragma once

#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container_Serializer.h"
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
