#pragma once

#include <cstdint>
#include <vector>
#include <map>

namespace Simulation {

struct ProjectStats {
    std::vector<std::int32_t> counts;
    std::map<std::uint32_t, std::int32_t> groups{};
    void ProjectAdvanced(std::int32_t index);
    void IncrementNumProjectsAdvanced(std::int32_t index);
    [[nodiscard]] std::int32_t GetNumProjectsAdvanced(std::int32_t index) const noexcept;
};

} // namespace Simulation
