#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantKeyedContainer; }
namespace GameCore::Reporting::Notification { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Notifications.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Reporting::Notification {

using NotificationCreatorMap = eastl::hash_map<unsigned int, GameCore::Reporting::Notification::Instance *(*)(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, const ::Data::TypedVariantKeyedContainer *), eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>;

} // namespace GameCore::Reporting::Notification
