#pragma once

#include "GameCore/Definition/references.hpp"

#include <algorithm>
#include <memory>

namespace c6::initialization { std::uint32_t MakeHash(const char*); }

namespace c6::research { struct Boost; }
namespace c6::policies { struct UnlockSpeed; }
namespace c6 { struct TurnSegment; }
namespace c6 { struct GrowthBuilding; }
namespace c6::builder { struct RouteXP2; }
namespace c6 { struct ResourceConsumption; }
namespace c6::builder { struct Improvement; }

namespace GameCore::Definition {
using Boost = c6::research::Boost;
using GameSpeed = c6::policies::UnlockSpeed;
using TurnSegment = c6::TurnSegment;
using Building_XP2 = c6::GrowthBuilding;
using Route_XP2 = c6::builder::RouteXP2;
using Resource_Consumption = c6::ResourceConsumption;
using Improvement_XP2 = c6::builder::Improvement;

template<class T>
struct DefinitionCollection {
    std::vector<std::unique_ptr<T>> m_Definitions;

    [[nodiscard]] std::uint32_t size() const { return static_cast<std::uint32_t>(m_Definitions.size()); }
    [[nodiscard]] std::uint32_t GetCount() const { return size(); }
    [[nodiscard]] const T* At(std::uint32_t index) const {
        return index < m_Definitions.size() ? m_Definitions[index].get() : nullptr;
    }
};

template<class T>
struct DefinitionCollectionWithTypeIndex : DefinitionCollection<T> {
    using DefinitionCollection<T>::m_Definitions;
    [[nodiscard]] std::uint32_t size() const { return DefinitionCollection<T>::size(); }
    [[nodiscard]] std::uint32_t GetCount() const { return size(); }
    [[nodiscard]] const T* At(std::uint32_t index) const { return DefinitionCollection<T>::At(index); }

    // The catalog builder supplies this view in stable, unsigned type-hash order.
    std::vector<const T*> m_DefinitionsByHash;

    [[nodiscard]] const T* Find(std::uint32_t key) const {
        if (key < m_Definitions.size()) return m_Definitions[key].get();
        const auto range = std::ranges::equal_range(m_DefinitionsByHash, key, {}, &T::GetTypeHash);
        return range.empty() ? nullptr : *range.begin();
    }
    [[nodiscard]] const T* Find(const char* name) const {
        return Find(c6::initialization::MakeHash(name));
    }
    [[nodiscard]] std::int32_t FindIndex(std::uint32_t key) const {
        const auto* row = Find(key);
        return row ? static_cast<std::int32_t>(row->GetCollectionIndex()) : -1;
    }
    [[nodiscard]] std::int32_t FindIndex(const char* name) const {
        return FindIndex(c6::initialization::MakeHash(name));
    }
};

} // namespace GameCore::Definition
