#pragma once
#include "GameCore/Player/PromiseData.hpp"
namespace GameCore::Player {
inline PromiseData::PromiseData()
    : m_TurnMade(0), m_bPromiseSkipped(false), m_bPromiseBroken(false),
      m_bPromiseBrokenNotificationSent(false), m_bPromiseReportRepeatOffense(false), m_TurnBroken(-1) {}
}
