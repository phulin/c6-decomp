#pragma once

#include "GameCore/HashID.hpp"

namespace GameCore::Exports {

// Linux XP2 template Exports.GetTypeHashT
template<class Collection, class T>
[[nodiscard]] std::uint32_t GetTypeHashT(const Collection& definitions, T type) {
    const auto key = static_cast<std::uint32_t>(type);
    if (key < definitions.GetCount()) {
        const auto* row = definitions.At(key);
        return row ? row->GetTypeHash() : UINT32_MAX;
    }
    const HashID id(key);
    return id.IsHash() ? id.ID : UINT32_MAX;
}

// Linux XP2 template Exports.GetTypeIndexT
template<class Collection, class T>
[[nodiscard]] unsigned int GetTypeIndexT(const Collection& definitions, T type) {
    const auto key = static_cast<unsigned int>(type);
    if (key < definitions.GetCount()) return key;
    const HashID id(key);
    if (id.IsHash()) {
        // This export returns the first position in the primary sequence.
        for (unsigned int i = 0; i < definitions.size(); ++i) {
            const auto* row = definitions.At(i);
            if (row && row->GetTypeHash() == id.ID) return i;
        }
    }
    return UINT32_MAX;
}

namespace detail {
template<class Collection, class T>
const auto* text_row(const Collection& definitions, T type) {
    const auto key = static_cast<std::uint32_t>(type);
    if (key < definitions.GetCount()) return definitions.At(key);
    const HashID id(key);
    return id.IsHash() ? definitions.Find(id.ID) : nullptr;
}
} // namespace detail

// Linux XP2 template Exports.GetTypeNameT
template<class Collection, class T>
[[nodiscard]] const char* GetTypeNameT(const Collection& definitions, T type) {
    const auto* row = detail::text_row(definitions, type);
    return row ? row->GetTypeName() : "";
}

// Linux XP2 template Exports.GetTypeDisplayNameT
template<class Collection, class T>
[[nodiscard]] const char* GetTypeDisplayNameT(const Collection& definitions, T type) {
    const auto* row = detail::text_row(definitions, type);
    return row ? row->GetName() : "";
}

// Linux XP2 template Exports.GetTypeDisplayDescriptionT
template<class Collection, class T>
[[nodiscard]] const char* GetTypeDisplayDescriptionT(const Collection& definitions, T type) {
    const auto* row = detail::text_row(definitions, type);
    return row ? row->GetDescription() : "";
}

} // namespace GameCore::Exports
