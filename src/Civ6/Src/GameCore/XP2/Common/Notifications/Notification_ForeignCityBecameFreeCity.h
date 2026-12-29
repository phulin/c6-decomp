#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantKeyedContainer; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Notifications.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"

namespace GameCore::Reporting::Notification {

class ForeignCityBecameFreeCity : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d2cb20
    ForeignCityBecameFreeCity();
    // XP2 declaration 0x2d2cb40
    virtual bool IsExpired() const;
    // XP2 declaration 0x2d2cbd0
    static void Register();
    // XP2 declaration 0x2d2cc20
    static void Unregister();
protected:
    // XP2 declaration 0x2d2cc00
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
};

} // namespace GameCore::Reporting::Notification
