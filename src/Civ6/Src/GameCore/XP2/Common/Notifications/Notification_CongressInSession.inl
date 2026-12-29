#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Notifications/Notification_CongressInSession.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
inline GameCore::Reporting::Notification::CongressInSession::CongressInSession() : Instance(GameCore::Notifications::Types::NOTIFICATION_WORLD_CONGRESS_BLOCKING) {}
