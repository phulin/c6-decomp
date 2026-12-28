#pragma once
#include "GameCore/Reporting/Notification/GiveInfluenceToken.hpp"
#include "GameCore/Player/Instance.hpp"
namespace GameCore::Reporting::Notification {
inline GiveInfluenceToken::GiveInfluenceToken() : Instance(Notifications::Types::NOTIFICATION_GIVE_INFLUENCE_TOKEN) {}
}
