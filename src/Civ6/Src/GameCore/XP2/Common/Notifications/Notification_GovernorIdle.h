#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantKeyedContainer; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Notifications.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"

namespace GameCore::Reporting::Notification {

class GovernorIdleNotification : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d2d050
    GovernorIdleNotification();
    // XP2 declaration 0x2d2d0a0
    virtual bool IsExpired() const;
    // XP2 declaration 0x2d2d0f0
    virtual bool IsValidForPhase() const;
    // XP2 declaration 0x2d2d070
    virtual void Initialize(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
    // XP2 declaration 0x2d2d120
    static void Register();
    // XP2 declaration 0x2d2d150
    static void Unregister();
protected:
    // XP2 declaration 0x2d2d100
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
};

} // namespace GameCore::Reporting::Notification

#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Phase_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
namespace GameCore::Reporting::Notification {
inline GovernorIdleNotification::GovernorIdleNotification() : Instance(Notifications::Types::NOTIFICATION_GOVERNOR_IDLE) {}
}
namespace GameCore::Reporting::Notification {
inline bool GovernorIdleNotification::IsValidForPhase() const {
    return Phase::Processor::IsAllowStrategicCommands(GetPlayerID());
}
}
