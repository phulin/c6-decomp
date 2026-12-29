#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantKeyedContainer; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Notifications.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"

namespace GameCore::Reporting::Notification {

class AcknowledgeEmergency : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d28e10
    AcknowledgeEmergency();
    // XP2 declaration 0x2d28e60
    virtual bool IsExpired() const;
    // XP2 declaration 0x2d28ea0
    virtual bool IsValidForPhase() const;
    // XP2 declaration 0x2d28e30
    virtual void Initialize(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
    // XP2 declaration 0x2d28ed0
    static void Register();
    // XP2 declaration 0x2d28f00
    static void Unregister();
protected:
    // XP2 declaration 0x2d28eb0
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
};

} // namespace GameCore::Reporting::Notification

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::Reporting::Notification {
inline AcknowledgeEmergency::AcknowledgeEmergency() : Instance(Notifications::Types::NOTIFICATION_EMERGENCY_NEEDS_ATTENTION) {}
}
