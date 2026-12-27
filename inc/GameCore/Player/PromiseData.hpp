#pragma once

#include "Libraries.hpp"

class AutoVariableString;

namespace GameCore::Player {

struct PromiseData {
    int m_TurnMade;
    bool m_bPromiseSkipped;
    bool m_bPromiseBroken;
    bool m_bPromiseBrokenNotificationSent;
    bool m_bPromiseReportRepeatOffense;
    int m_TurnBroken;
    // XP2 declaration 0x2ab8b40
    AutoVariableString toString() const;
    // XP2 declaration 0x2ab4b70
    PromiseData();
};

} // namespace GameCore::Player
