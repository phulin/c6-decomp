#pragma once
#include "GameCore/Reporting/Notification/ChooseBelief.hpp"
#include "GameCore/Player/Instance.hpp"
namespace GameCore::Reporting::Notification {
inline ChooseBelief::ChooseBelief() : Instance(Notifications::Types::NOTIFICATION_CHOOSE_BELIEF) {}
}
