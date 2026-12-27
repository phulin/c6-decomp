#pragma once

#include "Libraries.hpp"

namespace Data { class TypedVariantKeyedContainer; }
namespace GameCore::Reporting::Notification { class Instance; }

#include "GameCore/Notifications/Types.hpp"
#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Reporting::Notification {

using NotificationCreatorFunc = GameCore::Reporting::Notification::Instance *(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, const ::Data::TypedVariantKeyedContainer *);

} // namespace GameCore::Reporting::Notification
