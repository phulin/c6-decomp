#pragma once

#include "Libraries.hpp"

namespace GameCore::Reporting::Notification { class Instance; }

namespace GameCore::Reporting::Notification {

class PoolType : public eastl::vector<GameCore::Reporting::Notification::Instance *, eastl::allocator> {
public:
    // XP2 declaration 0x2d2e670
    void Clear();
};

} // namespace GameCore::Reporting::Notification
