#pragma once
#include "GameCore/Reporting/Notification/ChoosePantheon.hpp"
#include "GameCore/Player/Instance.hpp"
namespace GameCore::Reporting::Notification {
inline ChoosePantheon::ChoosePantheon() : Instance(Notifications::Types::NOTIFICATION_CHOOSE_PANTHEON) {}
}
