#pragma once

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"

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
