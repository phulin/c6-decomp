#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Reporting/Notification/Instance.hpp"

namespace xp2::GameCore::Reporting::Notification {

class GovernorIdleNotification : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d2d050
    GovernorIdleNotification();
protected:
    // XP2 declaration 0x2d2d100
    // DWARF: static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const xp2::Type<"Data::TypedVariantKeyedContainer"> * pkParameters);
public:
    // XP2 declaration 0x2d2d120
    static void Register();
    // XP2 declaration 0x2d2d1e0
    virtual ~GovernorIdleNotification();
};

} // namespace xp2::GameCore::Reporting::Notification
