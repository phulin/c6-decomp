#pragma once
#include "GameCore/Reporting/Notification/FillCivicSlot.hpp"
#include "GameCore/Player/Instance.hpp"
namespace GameCore::Reporting::Notification {
inline FillCivicSlot::FillCivicSlot() : Instance(Notifications::Types::NOTIFICATION_FILL_CIVIC_SLOT) {}
}
