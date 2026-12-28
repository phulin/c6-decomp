#pragma once
#include "GameCore/Reporting/Notification/ConsiderCongress.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
namespace GameCore::Reporting::Notification {
inline ConsiderCongress::ConsiderCongress() : Instance(Notifications::Types::NOTIFICATION_WORLD_CONGRESS_SPECIAL_SESSION_BLOCKING) {}
}
