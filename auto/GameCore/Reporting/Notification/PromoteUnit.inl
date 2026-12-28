#pragma once
#include "GameCore/Reporting/Notification/PromoteUnit.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
namespace GameCore::Reporting::Notification {
inline PromoteUnit::PromoteUnit() : Instance(Notifications::Types::NOTIFICATION_UNIT_PROMOTION_AVAILABLE) {}
}
