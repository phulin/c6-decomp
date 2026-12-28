#pragma once
#include "GameCore/Reporting/Notification/ChooseTech.hpp"
#include "GameCore/Player/Instance.hpp"
namespace GameCore::Reporting::Notification {
inline ChooseTech::ChooseTech() : Instance(Notifications::Types::NOTIFICATION_CHOOSE_TECH) {}
}
