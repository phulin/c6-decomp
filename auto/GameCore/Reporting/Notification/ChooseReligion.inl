#pragma once
#include "GameCore/Reporting/Notification/ChooseReligion.hpp"
#include "GameCore/Player/Instance.hpp"
namespace GameCore::Reporting::Notification {
inline ChooseReligion::ChooseReligion() : Instance(Notifications::Types::NOTIFICATION_CHOOSE_RELIGION) {}
}
