#pragma once

#include "GameCore/Definition/ReferenceIndices.hpp"

#include <ranges>
#include <span>

namespace Simulation::PlotYield {

// Catalog links may be assigned before their target receives a collection
// index. Only synthetic maps supply indices directly.
template<class T>
auto indices(const GameCore::Definition::DefinitionReferenceCollection<T>& refs,
             std::span<const std::int32_t> resolved) {
    const auto count = refs.GetCount() ? refs.m_Items.size() : resolved.size();
    return std::views::iota(std::size_t{}, count) | std::views::transform(
        [&refs, resolved](std::size_t i) {
            return refs.GetCount() ? GameCore::Definition::reference_index(refs.m_Items[i]) : resolved[i];
        });
}

} // namespace Simulation::PlotYield
