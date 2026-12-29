#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantKeyedContainer; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Notifications.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"

namespace GameCore::Reporting::Notification {

class ChooseDragnetPriority : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d29bf0
    ChooseDragnetPriority();
    // XP2 declaration 0x2d29c40
    virtual bool IsExpired() const;
    // XP2 declaration 0x2d29c70
    virtual bool IsValidForPhase() const;
    // XP2 declaration 0x2d29c10
    virtual void Initialize(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
    // XP2 declaration 0x2d29ca0
    static void Register();
    // XP2 declaration 0x2d29cd0
    static void Unregister();
protected:
    // XP2 declaration 0x2d29c80
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
};

} // namespace GameCore::Reporting::Notification

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::Reporting::Notification {
inline ChooseDragnetPriority::ChooseDragnetPriority() : Instance(Notifications::Types::NOTIFICATION_SPY_CHOOSE_DRAGNET_PRIORITY) {}
}
