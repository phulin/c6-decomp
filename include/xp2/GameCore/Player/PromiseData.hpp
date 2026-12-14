#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class PromiseData {
public:
    // XP2 declaration 0x2ab8b40
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    int m_TurnMade;  // 0x0
    bool m_bPromiseSkipped;  // 0x4
    bool m_bPromiseBroken;  // 0x5
    bool m_bPromiseBrokenNotificationSent;  // 0x6
    bool m_bPromiseReportRepeatOffense;  // 0x7
    int m_TurnBroken;  // 0x8
};

} // namespace xp2::GameCore::Player
