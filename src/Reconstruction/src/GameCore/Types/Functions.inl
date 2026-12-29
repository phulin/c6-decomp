#pragma once

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"

namespace GameCore::Types {

// Linux XP2 template Types.GetTypeHashT
template<class Collection, class T>
[[nodiscard]] uint GetTypeHashT(const Collection& definitions, T type) {
    const auto key = static_cast<uint>(type);
    if (key < definitions.GetCount()) {
        const auto* row = definitions.At(key);
        if (row) return row->GetTypeHash();
    } else {
        HashID id(key);
        if (id.IsHash()) return id.ID;
    }
    return UINT32_MAX;
}

// Linux XP2 template Types.GetTypeIndexT
template<class Collection, class T>
[[nodiscard]] T GetTypeIndexT(const Collection& definitions, T type) {
    const auto key = static_cast<uint>(type);
    if (key < definitions.GetCount()) {
        return type;
    } else {
        HashID id(key);
        if (id.IsHash()) {
            if (const auto* row = definitions.Find(id.ID))
                return static_cast<T>(row->GetCollectionIndex());
        }
    }
    return static_cast<T>(-1);
}

// Linux XP2 template Types.GetTypeNameT
template<class Collection, class T>
[[nodiscard]] const char* GetTypeNameT(const Collection& definitions, T type) {
    const auto key = static_cast<uint>(type);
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

// Linux XP2 template Types.GetTypeDisplayNameT
template<class Collection, class T>
[[nodiscard]] const char* GetTypeDisplayNameT(const Collection& definitions, T type) {
    const auto key = static_cast<uint>(type);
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

// Linux XP2 template Types.GetTypeDisplayDescriptionT
template<class Collection, class T>
[[nodiscard]] const char* GetTypeDisplayDescriptionT(const Collection& definitions, T type) {
    const auto key = static_cast<uint>(type);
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

// Linux XP2 template Types.GetHashT
template<class T>
[[nodiscard]] uint GetHashT(HashID id) {
    return GetHash(static_cast<T>(id.ID));
}

// Linux XP2 template Types.GetIndexT
template<class T>
[[nodiscard]] T GetIndexT(HashID id) {
    return GetIndex(static_cast<T>(id.ID));
}

// Linux XP2 template Types.GetNameT
template<class T>
[[nodiscard]] const char* GetNameT(HashID id) {
    return GetName(static_cast<T>(id.ID));
}

} // namespace GameCore::Types
