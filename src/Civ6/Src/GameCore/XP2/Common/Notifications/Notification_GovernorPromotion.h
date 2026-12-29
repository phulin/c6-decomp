#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantKeyedContainer; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Notifications.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"

namespace GameCore::Reporting::Notification {

class GovernorPromotionNotification : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d2d3c0
    GovernorPromotionNotification();
    // XP2 declaration 0x2d2d410
    virtual bool IsExpired() const;
    // XP2 declaration 0x2d2d470
    virtual bool IsValidForPhase() const;
    // XP2 declaration 0x2d2d3e0
    virtual void Initialize(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
    // XP2 declaration 0x2d2d4a0
    static void Register();
    // XP2 declaration 0x2d2d4d0
    static void Unregister();
protected:
    // XP2 declaration 0x2d2d480
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
};

} // namespace GameCore::Reporting::Notification

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::Reporting::Notification {
inline GovernorPromotionNotification::GovernorPromotionNotification() : Instance(Notifications::Types::NOTIFICATION_GOVERNOR_PROMOTION_AVAILABLE) {}
}
