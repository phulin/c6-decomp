#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantKeyedContainer; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Notifications.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"

namespace GameCore::Reporting::Notification {

class GovernorOpportunity : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d2d200
    GovernorOpportunity();
    // XP2 declaration 0x2d2d250
    virtual bool IsExpired() const;
    // XP2 declaration 0x2d2d2b0
    virtual bool IsValidForPhase() const;
    // XP2 declaration 0x2d2d220
    virtual void Initialize(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
    // XP2 declaration 0x2d2d2e0
    static void Register();
    // XP2 declaration 0x2d2d310
    static void Unregister();
protected:
    // XP2 declaration 0x2d2d2c0
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
};

} // namespace GameCore::Reporting::Notification

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::Reporting::Notification {
inline GovernorOpportunity::GovernorOpportunity() : Instance(Notifications::Types::NOTIFICATION_GOVERNOR_OPPORTUNITY_AVAILABLE) {}
}
