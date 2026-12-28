#pragma once
#include "GameCore/Reporting/Notification/ClaimGreatPerson.hpp"
#include "GameCore/Player/Instance.hpp"
namespace GameCore::Reporting::Notification {
inline ClaimGreatPerson::ClaimGreatPerson() : Instance(Notifications::Types::NOTIFICATION_CLAIM_GREAT_PERSON) {}
}
