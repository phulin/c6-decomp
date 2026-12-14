#include "c6/reporting/notifications/pride_moment_recorded.hpp"

namespace c6::reporting {

// Linux XP2 RVA 0x2d31640
bool PrideMomentRecorded::IsDuplicate(const Notification& candidate, const Notification& other) {
    return candidate.BaseDuplicate(other) && candidate.Integer(0x68081e66) == other.Integer(0x68081e66);
}

} // namespace c6::reporting
