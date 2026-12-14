#pragma once

#include "GameCore/Utilities/MakeHash.hpp"

#include "GameCore/Definition/References.hpp"

#include <algorithm>
#include <memory>

namespace GameCore::Definition {

struct Boost;

struct GameSpeed;

struct TurnSegment;

struct Building_XP2;

struct Route_XP2;

struct Resource_Consumption;

struct Improvement_XP2;

} // namespace GameCore::Definition

namespace GameCore::Definition {
using Boost = GameCore::Definition::Boost;
using GameSpeed = GameCore::Definition::GameSpeed;
using TurnSegment = GameCore::Definition::TurnSegment;
using Building_XP2 = GameCore::Definition::Building_XP2;
using Route_XP2 = GameCore::Definition::Route_XP2;
using Resource_Consumption = GameCore::Definition::Resource_Consumption;
using Improvement_XP2 = GameCore::Definition::Improvement_XP2;

template<class T>
struct DefinitionCollection {
    std::vector<std::unique_ptr<T>> m_Definitions;

    // Linux XP2 template DefinitionCollection.DefinitionCollection
    DefinitionCollection() = default;
    DefinitionCollection(DefinitionCollection&&) noexcept = default;
    DefinitionCollection& operator=(DefinitionCollection&&) noexcept = default;
    // Linux XP2 template DefinitionCollection.~DefinitionCollection
    ~DefinitionCollection() { clear(); }

    // Linux XP2 template DefinitionCollection.clear
    void clear() {
        // XP2 releases non-null rows in insertion order before resetting the end pointer.
        for (auto& row : m_Definitions) row.reset();
        m_Definitions.clear();
    }
    // Linux XP2 template DefinitionCollection.reserve
    void reserve(std::uint32_t count) { m_Definitions.reserve(count); }
    // Linux XP2 template DefinitionCollection.push_back
    void push_back(std::unique_ptr<T> row) { m_Definitions.push_back(std::move(row)); }
    // Linux XP2 template DefinitionCollection.begin
    // Linux XP2 template DefinitionCollectionWithTypeIndex.begin
    auto begin() { return m_Definitions.begin(); }
    // Linux XP2 template DefinitionCollection.end
    // Linux XP2 template DefinitionCollectionWithTypeIndex.end
    auto end() { return m_Definitions.end(); }
    auto begin() const { return m_Definitions.begin(); }
    auto end() const { return m_Definitions.end(); }
    // Linux XP2 template DefinitionCollection.AtRow
    // Linux XP2 template DefinitionCollectionWithTypeIndex.AtRow
    [[nodiscard]] const T* AtRow(std::int32_t id) const {
        for (const auto& row : m_Definitions)
            if (row && row->GetDatabaseRowId() == id) return row.get();
        return nullptr;
    }

    // Linux XP2 template DefinitionCollection.size
    [[nodiscard]] std::uint32_t size() const { return static_cast<std::uint32_t>(m_Definitions.size()); }
    // Linux XP2 template DefinitionCollection.GetCount
    [[nodiscard]] std::uint32_t GetCount() const { return size(); }
    // Linux XP2 template DefinitionCollection.At
    [[nodiscard]] const T* At(std::uint32_t index) const {
        return index < m_Definitions.size() ? m_Definitions[index].get() : nullptr;
    }
};

template<class T>
struct DefinitionCollectionWithTypeIndex : DefinitionCollection<T> {
    using DefinitionCollection<T>::m_Definitions;
    // Linux XP2 template DefinitionCollectionWithTypeIndex.size
    [[nodiscard]] std::uint32_t size() const { return DefinitionCollection<T>::size(); }
    // Linux XP2 template DefinitionCollectionWithTypeIndex.GetCount
    [[nodiscard]] std::uint32_t GetCount() const { return size(); }
    // Linux XP2 template DefinitionCollectionWithTypeIndex.At
    [[nodiscard]] const T* At(std::uint32_t index) const { return DefinitionCollection<T>::At(index); }

    // Linux XP2 template DefinitionCollectionWithTypeIndex.DefinitionCollectionWithTypeIndex
    DefinitionCollectionWithTypeIndex() = default;
    DefinitionCollectionWithTypeIndex(DefinitionCollectionWithTypeIndex&&) noexcept = default;
    DefinitionCollectionWithTypeIndex& operator=(DefinitionCollectionWithTypeIndex&&) noexcept = default;
    // Linux XP2 template DefinitionCollectionWithTypeIndex.~DefinitionCollectionWithTypeIndex
    ~DefinitionCollectionWithTypeIndex() { clear(); }

    // Linux XP2 template DefinitionCollectionWithTypeIndex.clear
    void clear() {
        DefinitionCollection<T>::clear();
        m_DefinitionsByHash.clear();
    }
    // Linux XP2 template DefinitionCollectionWithTypeIndex.reserve
    void reserve(std::uint32_t count) {
        DefinitionCollection<T>::reserve(count);
        m_DefinitionsByHash.reserve(count);
    }
    // Linux XP2 template DefinitionCollectionWithTypeIndex.push_back
    void push_back(std::unique_ptr<T> row) {
        if (!row) return;
        const auto* added = row.get();
        DefinitionCollection<T>::push_back(std::move(row));
        // Insert before equal hashes so Find returns the most recent match.
        const auto where = std::lower_bound(m_DefinitionsByHash.begin(), m_DefinitionsByHash.end(),
            added,
            // Linux XP2 template DefinitionCollectionWithTypeIndex.RowLessRow
            [](const T* lhs, const T* rhs) {
                const auto left = std::uint32_t(lhs->GetTypeHash());
                return left < std::uint32_t(rhs->GetTypeHash());
            });
        m_DefinitionsByHash.insert(where, added);
    }

    // Non-owning secondary view. The primary sequence stays in insertion order.
    std::vector<const T*> m_DefinitionsByHash;

    // Linux XP2 template DefinitionCollectionWithTypeIndex.Find
    [[nodiscard]] const T* Find(std::uint32_t key) const {
        if (key < m_Definitions.size()) return m_Definitions[key].get();
        const auto first = std::lower_bound(m_DefinitionsByHash.begin(), m_DefinitionsByHash.end(), key,
            // Linux XP2 template DefinitionCollectionWithTypeIndex.RowLessKey
            [](const T* row, std::uint32_t hash) {
                return std::uint32_t(row->GetTypeHash()) < hash;
            });
        const auto last = std::upper_bound(first, m_DefinitionsByHash.end(), key,
            // Linux XP2 template DefinitionCollectionWithTypeIndex.KeyLessRow
            [](std::uint32_t hash, const T* row) {
                return hash < std::uint32_t(row->GetTypeHash());
            });
        return first == last ? nullptr : *first;
    }
    // Linux XP2 template DefinitionCollectionWithTypeIndex.FindByName
    [[nodiscard]] const T* Find(const char* name) const {
        return Find(GameCore::Utilities::MakeHash(name));
    }
    // Linux XP2 template DefinitionCollectionWithTypeIndex.FindIndex
    [[nodiscard]] std::int32_t FindIndex(std::uint32_t key) const {
        const auto* row = Find(key);
        return row ? static_cast<std::int32_t>(row->GetCollectionIndex()) : -1;
    }
    // Linux XP2 template DefinitionCollectionWithTypeIndex.FindIndexByName
    [[nodiscard]] std::int32_t FindIndex(const char* name) const {
        return FindIndex(GameCore::Utilities::MakeHash(name));
    }
};

} // namespace GameCore::Definition
