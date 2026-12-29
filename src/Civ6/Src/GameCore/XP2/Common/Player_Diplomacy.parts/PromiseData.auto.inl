#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
namespace GameCore::Player {
inline PromiseData::PromiseData()
    : m_TurnMade(0), m_bPromiseSkipped(false), m_bPromiseBroken(false),
      m_bPromiseBrokenNotificationSent(false), m_bPromiseReportRepeatOffense(false), m_TurnBroken(-1) {}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Player {
inline AutoVariableString PromiseData::toString() const {
    AutoVariableString text;
    text.sprintf("m_TurnMade=%d, m_bPromiseSkipped=%d, m_bPromiseBroken=%d, m_bPromiseBrokenNotificationSent=%d, m_bPromiseReportRepeatOffense=%d, m_TurnBroken=%d",
        m_TurnMade, m_bPromiseSkipped, m_bPromiseBroken, m_bPromiseBrokenNotificationSent,
        m_bPromiseReportRepeatOffense, m_TurnBroken);
    return text;
}
}
