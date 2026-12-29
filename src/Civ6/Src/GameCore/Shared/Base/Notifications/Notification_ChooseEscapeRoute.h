#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantKeyedContainer; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Notifications.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"

namespace GameCore::Reporting::Notification {

class ChooseEscapeRoute : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d29d80
    ChooseEscapeRoute();
    // XP2 declaration 0x2d29dd0
    virtual bool IsExpired() const;
    // XP2 declaration 0x2d29e10
    virtual bool IsValidForPhase() const;
    // XP2 declaration 0x2d29da0
    virtual void Initialize(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
    // XP2 declaration 0x2d29e40
    static void Register();
    // XP2 declaration 0x2d29e70
    static void Unregister();
protected:
    // XP2 declaration 0x2d29e20
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
};

} // namespace GameCore::Reporting::Notification

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::Reporting::Notification {
inline ChooseEscapeRoute::ChooseEscapeRoute() : Instance(Notifications::Types::NOTIFICATION_SPY_CHOOSE_ESCAPE_ROUTE) {}
}
