#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantKeyedContainer; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Notifications.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"

namespace GameCore::Reporting::Notification {

class GovernorAppointment : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d2ce90
    GovernorAppointment();
    // XP2 declaration 0x2d2cee0
    virtual bool IsExpired() const;
    // XP2 declaration 0x2d2cf40
    virtual bool IsValidForPhase() const;
    // XP2 declaration 0x2d2ceb0
    virtual void Initialize(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
    // XP2 declaration 0x2d2cf70
    static void Register();
    // XP2 declaration 0x2d2cfa0
    static void Unregister();
protected:
    // XP2 declaration 0x2d2cf50
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
};

} // namespace GameCore::Reporting::Notification

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::Reporting::Notification {
inline GovernorAppointment::GovernorAppointment() : Instance(Notifications::Types::NOTIFICATION_GOVERNOR_APPOINTMENT_AVAILABLE) {}
}
