#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantKeyedContainer; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Notifications.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"

namespace GameCore::Reporting::Notification {

class CommemorationAvailable : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d2abf0
    CommemorationAvailable();
    // XP2 declaration 0x2d2ac40
    virtual bool IsExpired() const;
    // XP2 declaration 0x2d2ac90
    virtual bool IsValidForPhase() const;
    // XP2 declaration 0x2d2ac10
    virtual void Initialize(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
    // XP2 declaration 0x2d2acc0
    static void Register();
    // XP2 declaration 0x2d2acf0
    static void Unregister();
protected:
    // XP2 declaration 0x2d2aca0
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
};

} // namespace GameCore::Reporting::Notification

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::Reporting::Notification {
inline CommemorationAvailable::CommemorationAvailable() : Instance(Notifications::Types::NOTIFICATION_COMMEMORATION_AVAILABLE) {}
}
