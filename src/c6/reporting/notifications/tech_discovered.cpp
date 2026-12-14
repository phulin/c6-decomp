#include "c6/reporting/notifications/tech_discovered.hpp"

namespace c6::reporting {

// Linux XP2 RVA 0x2d32090
bool TechDiscovered::IsDuplicate(const Notification& candidate, const Notification& other) {
    return candidate.type == other.type && candidate.Integer(0x772a31a3) == other.Integer(0x772a31a3);
}

} // namespace c6::reporting
