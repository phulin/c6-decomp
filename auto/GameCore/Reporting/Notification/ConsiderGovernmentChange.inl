#pragma once
#include "GameCore/Reporting/Notification/ConsiderGovernmentChange.hpp"
#include "GameCore/Player/Instance.hpp"
namespace GameCore::Reporting::Notification {
inline ConsiderGovernmentChange::ConsiderGovernmentChange() : Instance(Notifications::Types::NOTIFICATION_CONSIDER_GOVERNMENT_CHANGE) {}
}
