#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Reporting/Notification/Instance.hpp"

namespace GameCore::Reporting::Notification {

class GovernorPromotionNotification : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d2d3c0
    GovernorPromotionNotification();
protected:
    // XP2 declaration 0x2d2d480
    // DWARF: static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
public:
    // XP2 declaration 0x2d2d4a0
    static void Register();
    // XP2 declaration 0x2d2d560
    virtual ~GovernorPromotionNotification();
};

} // namespace GameCore::Reporting::Notification
