#include "c6/reporting/notifications/emergency_happenings.hpp"

namespace c6::reporting {

// Linux XP2 RVA 0x2d2c6f0
bool EmergencyHappenings::IsDuplicate(const Notification& candidate, const Notification& other) {
    if (candidate.type != other.type) return false;
    const auto first = candidate.Integer(0xf06a2af2);
    const auto second = candidate.Integer(0x876d1a64);
    const auto a = other.Integer(0xf06a2af2);
    const auto b = other.Integer(0x876d1a64);
    return first == a && second == b;
}

} // namespace c6::reporting
