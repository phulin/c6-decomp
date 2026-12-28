#pragma once
#include "GameCore/Reporting/Notification/ChooseCivic.hpp"
#include "GameCore/Player/Instance.hpp"
namespace GameCore::Reporting::Notification {
inline ChooseCivic::ChooseCivic() : Instance(Notifications::Types::NOTIFICATION_CHOOSE_CIVIC) {}
}
