#pragma once

#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Notification.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Player.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
inline void GameCore::Reporting::Notification::Manager::Reset() {
}
namespace GameCore::Reporting::Notification {
inline Manager* Manager::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_CORE_COMMON_NOTIFICATIONS("Notification_Manager.cpp"),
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
