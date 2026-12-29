#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_ClaimGreatPerson.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::Reporting::Notification {
inline ClaimGreatPerson::ClaimGreatPerson() : Instance(Notifications::Types::NOTIFICATION_CLAIM_GREAT_PERSON) {}
}
