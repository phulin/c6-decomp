#pragma once

// Overload resolution instantiates the promise pair parameter types.
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Reconstruction/src/Serialization/ContainerStreams.hpp"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/Hash.inl"

namespace Serialization {

// Linux XP2 template Serialization.WriteIndexHashArray
template<class T, class Collection>
bool WriteIndexHashArray(OStream& out, const T* values, const Collection& definitions) {
    const uint count = definitions.GetCount();
    out << count;
    for (uint i = 0; i < count; ++i) {
        out << static_cast<uint>(definitions.At(i)->GetTypeHash());
        out << values[i];
    }
    return true;
}

// Linux XP2 template Serialization.ReadIndexHashArray
template<class T, class Collection>
bool ReadIndexHashArray(IStream& in, T* values, const Collection& definitions) {
    uint count;
    in >> count;
    for (uint i = 0; i < count; ++i) {
        uint hash;
        in >> hash;
        const auto index = HashToIndex(hash, definitions);
        if (index >= 0) {
            in >> values[index];
        } else {
            T discarded;
            in >> discarded;
        }
    }
    return true;
}

// Linux XP2 RVA 0x1ff7480
// Linux XP2 RVA 0x2a55ae0
// Linux XP2 RVA 0x2b78e70
template<class T, class C, const C& (*F)()>
OStream& operator<<(OStream& out, const GameCore::IndexList<T, C, F, void>& list) {
    WriteIndexHashArray(out, list.get().data(), F());
    return out;
}

// Linux XP2 RVA 0x1ff7100
// Linux XP2 RVA 0x2a55a90
// Linux XP2 RVA 0x2b78e00
template<class T, class C, const C& (*F)()>
IStream& operator>>(IStream& in, GameCore::IndexList<T, C, F, void>& list) {
    list.Reset();
    ReadIndexHashArray(in, list.edit().data(), F());
    return in;
}

// Linux XP2 template Serialization.ReadIndexHashArrayVersioned
template<class T, class Default, class Collection>
bool ReadIndexHashArrayVersioned(IStream& in, T* values, const Collection& definitions,
                                 int version, int&& required, Default&& fallback) {
    if (version < required) {
        for (const auto& row : definitions) values[row->GetCollectionIndex()] = fallback;
        return true;
    }
    return ReadIndexHashArray(in, values, definitions);
}

// Linux XP2 template Serialization.ReadArrayVersioned
template<class T, class Default>
int ReadArrayVersioned(IStream& in, T* values, std::size_t capacity,
                       int version, int&& required, Default fallback) {
    uint count;
    if (version < required) {
        for (uint i = 0; i < capacity; ++i) values[i] = fallback;
        count = static_cast<uint>(capacity);
    } else {
        in >> count;
        for (uint i = 0; i < count; ++i) {
            if (i >= capacity) {
                T discarded;
                in >> discarded;
            } else {
                in >> values[i];
            }
        }
    }
    return static_cast<int>(count);
}

} // namespace Serialization
