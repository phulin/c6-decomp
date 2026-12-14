#pragma once

#include "GameCore/City/BuildQueue.hpp"

namespace Simulation {

// The collection borrows immutable project rows in collection order.
// Direct index queries can use the span without building the hash index.
class ProjectDefinitions {
public:
    using Rows = std::span<const ProjectDefinition>;
    explicit ProjectDefinitions(Rows);
    [[nodiscard]] std::uint32_t size() const;
    [[nodiscard]] std::uint32_t GetCount() const;
    [[nodiscard]] static const ProjectDefinition* At(Rows, std::uint32_t index);
    [[nodiscard]] const ProjectDefinition* Find(std::uint32_t key) const;
    [[nodiscard]] std::int32_t FindIndex(std::uint32_t key) const;
    [[nodiscard]] std::int32_t FindIndex(const char* type) const;
private:
    Rows rows;
    std::vector<std::pair<std::uint32_t, std::uint32_t>> by_hash;

};

} // namespace Simulation
