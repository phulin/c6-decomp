#pragma once

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDFreeList.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"

static const unsigned RecycledIDContainerVersion_Current = 0x10001;

namespace Serialization {

// Linux XP2 RVA 0x2021970
// Linux XP2 RVA 0x2a5b840
// Linux XP2 RVA 0x2ae3000
// Linux XP2 RVA 0x2b04f20
// Linux XP2 RVA 0x2b0cd30
// Linux XP2 RVA 0x2ba8f30
template<class T, unsigned N, unsigned Bits>
OStream& operator<<(OStream& stream, const RecycledIDContainer<T, N, Bits>& entries) {
    stream << RecycledIDContainerVersion_Current;
    stream << Bits;
    stream << entries.Capacity();
    const uint count = entries.Size();
    stream << count;
    int index = 0;
    const T* object = entries.BeginIndex(&index);
    for (uint i = 0; i < count; ++i) {
        stream << index - 1;
        stream << *object;
        object = entries.NextIndex(&index);
    }

    stream << entries.m_uiCurrentIDBits;
    const uint freeCount = entries.FreeSize();
    stream << freeCount;
    stream << entries.m_uiHeadFreeEntry;
    stream << entries.m_uiTailFreeEntry;
    index = 0;
    uint next = entries.BeginFreeEntryIndex();
    for (uint i = 0; i < freeCount; ++i) {
        stream << next;
        next = entries.NextFreeEntryIndex(next);
    }
    return stream;
}

// Linux XP2 RVA 0x2021720
// Linux XP2 RVA 0x2a5baa0
// Linux XP2 RVA 0x2ae3240
// Linux XP2 RVA 0x2b050a0
// Linux XP2 RVA 0x2b0cf40
// Linux XP2 RVA 0x2ba9220
template<class T, unsigned N, unsigned Bits>
IStream& operator>>(IStream& stream, RecycledIDContainer<T, N, Bits>& entries) {
    uint version;
    uint count = 0;
    stream >> version;
    if (version >= 0x10000) {
        uint indexBits;
        stream >> indexBits;
        if (version >= 0x10001) {
            uint capacity;
            stream >> capacity;
            if (entries.Capacity() != capacity) {
                entries.Destroy();
                entries.Reserve(capacity);
            }
        }
        stream >> count;
    } else {
        // The original unversioned format starts with the object count.
        count = version;
    }
    for (uint i = 0; i < count; ++i) {
        int index;
        stream >> index;
        stream >> *entries.AddAt(index);
    }

    if (version >= 0x10000) stream >> entries.m_uiCurrentIDBits;
    if (version >= 0x10001) {
        uint freeCount;
        stream >> freeCount;
        stream >> entries.m_uiHeadFreeEntry;
        stream >> entries.m_uiTailFreeEntry;
        using Container = RecycledIDContainer<T, N, Bits>;
        uint i = 0;
        uint previous = Container::InvalidID;
        for (; i < freeCount; ++i) {
            uint index;
            stream >> index;
            if (previous != Container::InvalidID) {
                auto& entry = entries.GetBlockEntry(previous);
                entry.m_uiPrev = index;
            }
            previous = index;
        }
        if (previous != Container::InvalidID) entries.GetBlockEntry(previous).m_uiPrev = Container::InvalidID;
    }
    return stream;
}

} // namespace Serialization
