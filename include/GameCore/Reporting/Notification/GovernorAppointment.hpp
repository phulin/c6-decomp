#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Reporting/Notification/Instance.hpp"

namespace GameCore::Reporting::Notification {

class GovernorAppointment : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d2ce90
    GovernorAppointment();
protected:
    // XP2 declaration 0x2d2cf50
    // DWARF: static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
public:
    // XP2 declaration 0x2d2cf70
    static void Register();
    // XP2 declaration 0x2d2d030
    virtual ~GovernorAppointment();
};

} // namespace GameCore::Reporting::Notification
