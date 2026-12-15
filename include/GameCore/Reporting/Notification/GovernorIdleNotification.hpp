#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Reporting/Notification/Instance.hpp"

namespace GameCore::Reporting::Notification {

class GovernorIdleNotification : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d2d050
    GovernorIdleNotification();
protected:
    // XP2 declaration 0x2d2d100
    // DWARF: static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
public:
    // XP2 declaration 0x2d2d120
    static void Register();
    // XP2 declaration 0x2d2d1e0
    virtual ~GovernorIdleNotification();
};

} // namespace GameCore::Reporting::Notification
