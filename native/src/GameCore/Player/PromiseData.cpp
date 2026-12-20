#include "GameCore/Player/PromiseData.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2ab4b70
PromiseData::PromiseData()
    : m_TurnMade(0), m_bPromiseSkipped(false), m_bPromiseBroken(false),
      m_bPromiseBrokenNotificationSent(false), m_bPromiseReportRepeatOffense(false), m_TurnBroken(-1) {}

} // namespace GameCore::Player
