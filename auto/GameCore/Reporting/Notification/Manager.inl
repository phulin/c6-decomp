#pragma once
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Definition/Notification.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Reporting/Notification/Instance.hpp"
#include "GameCore/Reporting/Notification/PlayerNotifications.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "Platform/Memory.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
inline void GameCore::Reporting::Notification::Manager::Reset() {
}
namespace GameCore::Reporting::Notification {
inline Manager* Manager::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.cpp",
        46, 51, 0) Manager();
}
}
namespace GameCore::Reporting::Notification {
inline void Manager::RegisterNotifications() {
    Instance::RegisterDefault();
}
}
namespace GameCore::Reporting::Notification {
inline void Manager::UnregisterNotifications() {
    Instance::UnregisterDefault();
}
}
namespace GameCore::Reporting::Notification {
inline PlayerNotifications& Manager::EditPlayerNotifications(PlayerTypes ePlayer) {
    return *m_apPlayerNotifications[uint(ePlayer)];
}
}
