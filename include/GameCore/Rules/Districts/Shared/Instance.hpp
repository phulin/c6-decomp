#pragma once

#include <cstdint>
#include <map>
#include <vector>

namespace Simulation {
struct CaptureDistrict;
struct DistrictWork;
struct DistrictYields;
}

namespace GameCore::Rules::Districts::Shared {

struct Instance {
    // Linux XP2 RVA 0x26ad550
    Instance() = default;
    // The referenced definition rows are in collection order.
    std::map<std::int32_t, std::vector<std::int32_t>> replaces;
    std::map<const Simulation::DistrictWork*, const Simulation::CaptureDistrict*> capture;
    std::map<const Simulation::DistrictWork*, const Simulation::DistrictYields*> yields;
    [[nodiscard]] std::int32_t GetGenericEquivalent(std::int32_t) const;
    [[nodiscard]] std::int32_t GetGenericEquivalent(const Simulation::DistrictWork*) const;
    [[nodiscard]] bool DistrictsMatch(std::int32_t, std::int32_t, bool exact) const;
    [[nodiscard]] bool DistrictsMatch(const Simulation::DistrictWork*, std::int32_t, bool exact) const;
    [[nodiscard]] bool IsActive(const Simulation::DistrictWork*) const;
    [[nodiscard]] bool IsFunctioning(const Simulation::DistrictWork*) const;

    [[nodiscard]] bool DistrictsMatch(const Simulation::DistrictWork*, const Simulation::DistrictWork*, bool exact) const;
};

} // namespace GameCore::Rules::Districts::Shared
