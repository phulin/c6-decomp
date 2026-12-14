#include "c6/reporting/notifications/civic_discovered.hpp"

namespace c6::reporting {

// Linux XP2 RVA 0x2d2a6a0
bool CivicDiscovered::IsDuplicate(const Notification& candidate, const Notification& other) {
    return candidate.type == other.type && candidate.Integer(0xe4d94f18) == other.Integer(0xe4d94f18);
}

} // namespace c6::reporting
