#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantKeyedContainer; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Notifications.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"

namespace GameCore::Reporting::Notification {

class ChoosePantheon : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d29f20
    ChoosePantheon();
    // XP2 declaration 0x2d29f70
    virtual bool IsExpired() const;
    // XP2 declaration 0x2d29fc0
    virtual bool IsValidForPhase() const;
    // XP2 declaration 0x2d29f40
    virtual void Initialize(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
    // XP2 declaration 0x2d29ff0
    static void Register();
    // XP2 declaration 0x2d2a020
    static void Unregister();
protected:
    // XP2 declaration 0x2d29fd0
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
};

} // namespace GameCore::Reporting::Notification

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::Reporting::Notification {
inline ChoosePantheon::ChoosePantheon() : Instance(Notifications::Types::NOTIFICATION_CHOOSE_PANTHEON) {}
}
