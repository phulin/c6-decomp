#pragma once

#include "GameCore/Definition/references.hpp"

namespace GameCore::Definition {

// Gameplay views that use signed collection indices reserve -1 for an absent row.
template<class T>
std::int32_t reference_index(const T* row) {
    if (!row) return -1;
    if constexpr (requires { row->m_CollectionIndex; })
        return static_cast<std::int32_t>(row->m_CollectionIndex);
    else if constexpr (requires { row->collection_index; })
        return static_cast<std::int32_t>(row->collection_index);
    else
        return static_cast<std::int32_t>(row->GetCollectionIndex());
}

template<class T>
std::vector<std::int32_t> reference_indices(const DefinitionReferenceCollection<T>& rows) {
    std::vector<std::int32_t> result;
    result.reserve(rows.GetCount());
    for (auto* row : rows) result.push_back(reference_index(row));
    return result;
}

} // namespace GameCore::Definition
