#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantKeyedContainer; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Notifications.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"

namespace GameCore::Reporting::Notification {

class ConsiderDisloyalCity : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d2b300
    ConsiderDisloyalCity();
    // XP2 declaration 0x2d2b350
    virtual bool IsExpired() const;
    // XP2 declaration 0x2d2b410
    virtual bool IsValidForPhase() const;
    // XP2 declaration 0x2d2b320
    virtual void Initialize(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
    // XP2 declaration 0x2d2b440
    static void Register();
    // XP2 declaration 0x2d2b470
    static void Unregister();
protected:
    // XP2 declaration 0x2d2b420
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
};

} // namespace GameCore::Reporting::Notification

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::Reporting::Notification {
inline ConsiderDisloyalCity::ConsiderDisloyalCity() : Instance(Notifications::Types::NOTIFICATION_CONSIDER_DISLOYAL_CITY) {}
}
