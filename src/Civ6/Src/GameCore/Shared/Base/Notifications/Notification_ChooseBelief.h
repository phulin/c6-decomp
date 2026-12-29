#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantKeyedContainer; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Notifications.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"

namespace GameCore::Reporting::Notification {

class ChooseBelief : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d295e0
    ChooseBelief();
    // XP2 declaration 0x2d29630
    virtual bool IsExpired() const;
    // XP2 declaration 0x2d29690
    virtual bool IsValidForPhase() const;
    // XP2 declaration 0x2d29600
    virtual void Initialize(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
    // XP2 declaration 0x2d296c0
    static void Register();
    // XP2 declaration 0x2d296f0
    static void Unregister();
protected:
    // XP2 declaration 0x2d296a0
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
};

} // namespace GameCore::Reporting::Notification

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::Reporting::Notification {
inline ChooseBelief::ChooseBelief() : Instance(Notifications::Types::NOTIFICATION_CHOOSE_BELIEF) {}
}
