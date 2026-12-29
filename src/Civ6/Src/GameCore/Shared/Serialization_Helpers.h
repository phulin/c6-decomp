#pragma once

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

namespace Serialization {

// Linux XP2 template Serialization.HashToIndex
template<class Collection>
[[nodiscard]] int HashToIndex(uint hash, const Collection& definitions) {
    const auto row = definitions.Find(hash);
    return row ? static_cast<int>(row->GetCollectionIndex()) : -1;
}

// Linux XP2 RVA 0x2d514d0
// Linux XP2 template Serialization.ValidateHash
template<class Collection>
[[nodiscard]] uint ValidateHash(uint hash, const Collection& definitions) {
    const auto row = definitions.Find(hash);
    return row ? row->GetTypeHash() : UINT32_MAX;
}

// Linux XP2 template Serialization.IndexToHash
template<class Collection>
[[nodiscard]] uint IndexToHash(uint index, const Collection& definitions) {
    if (index < definitions.GetCount()) return definitions.At(index)->GetTypeHash();
    // Some callers already hold a hash. Preserve it only if the catalog resolves it.
    return definitions.Find(index) ? index : UINT32_MAX;
}

// Linux XP2 template Serialization.WriteIndexToHash
template<class Collection>
void WriteIndexToHash(OStream& out, uint index, const Collection& definitions) {
    const uint hash = IndexToHash(index, definitions);
    out << hash;
}

// Linux XP2 template Serialization.ReadHashToIndex
template<class Collection>
[[nodiscard]] int ReadHashToIndex(IStream& in, const Collection& definitions) {
    uint hash;
    in >> hash;
    return HashToIndex(hash, definitions);
}

// Linux XP2 template Serialization.ReadHashToIndexVersioned
template<class Collection>
[[nodiscard]] int ReadHashToIndexVersioned(IStream& in, const Collection& definitions,
                                           int version, int&& required, int&& fallback) {
    if (version < required) return fallback;
    uint hash;
    in >> hash;
    return HashToIndex(hash, definitions);
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

namespace Serialization {

// Linux XP2 RVA 0x2a7e160
template<class T>
bool WriteArray(OStream& stream, const T* values, size_t count) {
    stream << static_cast<uint>(count);
    for (uint i = 0; i < count; ++i) stream << values[i];
    return true;
}

// Linux XP2 RVA 0x2a7ea50
// Linux XP2 RVA 0x2ba94a0
template<class T>
int ReadArray(IStream& stream, T* values, size_t capacity) {
    uint count;
    stream >> count;
    if (count != 0) {
        for (uint i = 0; i < count; ++i) {
            if (i < capacity) {
                stream >> values[i];
            } else {
                T discarded;
                stream >> discarded;
            }
        }
    }
    return static_cast<int>(count);
}

} // namespace Serialization

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include <EASTL/list.h>
#include <type_traits>
#include <utility>

// These free XP2 operators take precedence over the scalar stream members.
template<class T, class Owner>
Serialization::OStream& operator<<(Serialization::OStream&, const FAutoVariable<T, Owner>&);
template<class T, class Owner>
Serialization::IStream& operator>>(Serialization::IStream&, FAutoVariable<T, Owner>&);

namespace Serialization {

template<class T>
OStream& operator<<(OStream&, const eastl::vector<T>&);
template<class T>
IStream& operator>>(IStream&, eastl::vector<T>&);
template<class T>
IStream& operator>>(IStream&, eastl::list<T>&);
template<class T>
OStream& operator<<(OStream&, const eastl::list<T>&);
template<class A, String::Encoding E>
OStream& operator<<(OStream&, const String::BasicT<A, E>&);
template<class A, String::Encoding E>
IStream& operator>>(IStream&, String::BasicT<A, E>&);

// Linux XP2 RVA 0x20191f0
// Linux XP2 RVA 0x201cf40
// Linux XP2 RVA 0x2dd87f0
template<class T, class Default>
IStream& ReadVersioned(IStream& stream, T& field, int version, int&& required, Default&& fallback) {
    if (version < required) C6If(C6Bool<std::is_enum<std::decay_t<Default>>::value &&
                         !std::is_assignable<T&, Default&&>::value>(), [&](auto id) {
        // XP2 0x29aa7d0 converts the scoped default to the archived integer.
        id(field) = static_cast<std::underlying_type_t<std::decay_t<decltype(id(fallback))>>>(fallback);
    }, [&](auto id) {
        id(field) = std::forward<Default>(fallback);
    });
    else stream >> field;
    return stream;
}

} // namespace Serialization

#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"

namespace Serialization {

// Linux XP2 RVA 0x2b9fe60
template<class First, class Second>
IStream& operator>>(IStream& stream, std::pair<First, Second>& value) {
    stream >> value.first;
    stream >> value.second;
    return stream;
}

// Linux XP2 RVA 0x2b9ffd0
template<class First, class Second>
OStream& operator<<(OStream& stream, const std::pair<First, Second>& value) {
    stream << value.first;
    stream << value.second;
    return stream;
}

} // namespace Serialization

#include "Reconstruction/src/Serialization/ContainerStreams.hpp"

namespace Serialization {

// Free templates called by the XP2 target streams.
template<class T, class Default>
IStream& ReadVersioned(IStream&, T&, int, int&&, Default&&);

} // namespace Serialization
