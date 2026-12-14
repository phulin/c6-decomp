#pragma once

#include "c6/blocking.hpp"

namespace c6::reporting {

struct PrideMomentRecorded {
    static bool IsDuplicate(const Notification& candidate, const Notification& other);
};

} // namespace c6::reporting
