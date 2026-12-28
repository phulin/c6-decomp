#pragma once
#include "GameCore/Reporting/Notification/PlayerDefeated.hpp"
#include "GameCore/Player/Instance.hpp"
namespace GameCore::Reporting::Notification {
inline PlayerDefeated::PlayerDefeated() : Instance(Notifications::Types::NOTIFICATION_PLAYER_DEFEATED) {}
}
