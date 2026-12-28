#pragma once
#include "GameCore/Reporting/Notification/GovernorIdleNotification.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Phase/Processor.hpp"
#include "GameCore/Player/Governors.hpp"
namespace GameCore::Reporting::Notification {
inline GovernorIdleNotification::GovernorIdleNotification() : Instance(Notifications::Types::NOTIFICATION_GOVERNOR_IDLE) {}
}
namespace GameCore::Reporting::Notification {
inline bool GovernorIdleNotification::IsValidForPhase() const {
    return Phase::Processor::IsAllowStrategicCommands(GetPlayerID());
}
}
