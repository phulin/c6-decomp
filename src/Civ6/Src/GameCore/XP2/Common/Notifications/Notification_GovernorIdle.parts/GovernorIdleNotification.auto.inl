#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Notifications/Notification_GovernorIdle.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Phase_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
namespace GameCore::Reporting::Notification {
inline GovernorIdleNotification::GovernorIdleNotification() : Instance(Notifications::Types::NOTIFICATION_GOVERNOR_IDLE) {}
}
namespace GameCore::Reporting::Notification {
inline bool GovernorIdleNotification::IsValidForPhase() const {
    return Phase::Processor::IsAllowStrategicCommands(GetPlayerID());
}
}
