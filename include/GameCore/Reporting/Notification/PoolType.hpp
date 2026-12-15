#pragma once

#include "GameCore/Reporting/Notification/Instance.hpp"

#include <vector>

namespace GameCore::Reporting::Notification {

struct PoolType {
    void Clear();
    std::vector<Instance> available;

public:
    // XP2 declaration 0x2d28f90
    static void Construct();
};

} // namespace GameCore::Reporting::Notification
