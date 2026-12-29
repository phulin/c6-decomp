#pragma once

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Exports {

// Linux XP2 template Exports.GetTypeHashT
template<class Collection, class T>
[[nodiscard]] std::uint32_t GetTypeHashT(const Collection& definitions, T type) {
    const auto key = static_cast<std::uint32_t>(type);
    if (key < definitions.GetCount()) {
        const auto* row = definitions.At(key);
        if (row) return row->GetTypeHash();
    } else {
        HashID id(key);
        if (id.IsHash()) return id.ID;
    }
    return UINT32_MAX;
}

// Linux XP2 template Exports.GetTypeIndexT
template<class Collection, class T>
[[nodiscard]] unsigned int GetTypeIndexT(const Collection& definitions, T type) {
    const auto key = static_cast<unsigned int>(type);
    if (key < definitions.GetCount()) {
        return key;
    } else {
        HashID id(key);
        if (id.IsHash()) {
            // This export returns the first position in the primary sequence.
            for (unsigned int i = 0; i < definitions.size(); ++i) {
                const auto* row = definitions.At(i);
                if (row && row->GetTypeHash() == id.ID) return i;
            }
        }
    }
    return UINT32_MAX;
}

// Linux XP2 template Exports.GetTypeNameT
template<class Collection, class T>
[[nodiscard]] const char* GetTypeNameT(const Collection& definitions, T type) {
    const auto key = static_cast<std::uint32_t>(type);
    if (key < definitions.GetCount()) {
        const auto* row = definitions.At(key);
        if (row) return row->GetTypeName();
    } else {
        const HashID id(key);
        if (id.IsHash()) {
            const auto* row = definitions.Find(id.ID);
            if (row) return row->GetTypeName();
        }
    }
    return "";
}

// Linux XP2 template Exports.GetTypeDisplayNameT
template<class Collection, class T>
[[nodiscard]] const char* GetTypeDisplayNameT(const Collection& definitions, T type) {
    const auto key = static_cast<std::uint32_t>(type);
    if (key < definitions.GetCount()) {
        const auto* row = definitions.At(key);
        if (row) return row->GetName();
    } else {
        const HashID id(key);
        if (id.IsHash()) {
            const auto* row = definitions.Find(id.ID);
            if (row) return row->GetName();
        }
    }
    return "";
}

// Linux XP2 template Exports.GetTypeDisplayDescriptionT
template<class Collection, class T>
[[nodiscard]] const char* GetTypeDisplayDescriptionT(const Collection& definitions, T type) {
    const auto key = static_cast<std::uint32_t>(type);
    if (key < definitions.GetCount()) {
        const auto* row = definitions.At(key);
        if (row) return row->GetDescription();
    } else {
        const HashID id(key);
        if (id.IsHash()) {
            const auto* row = definitions.Find(id.ID);
            if (row) return row->GetDescription();
        }
    }
    return "";
}

} // namespace GameCore::Exports
