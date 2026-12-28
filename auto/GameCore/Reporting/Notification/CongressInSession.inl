#pragma once
#include "GameCore/Reporting/Notification/CongressInSession.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
inline GameCore::Reporting::Notification::CongressInSession::CongressInSession() : Instance(GameCore::Notifications::Types::NOTIFICATION_WORLD_CONGRESS_BLOCKING) {}
