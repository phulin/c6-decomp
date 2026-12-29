#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantKeyedContainer; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Notifications.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"

namespace GameCore::Reporting::Notification {

class ChooseTech : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d2a2d0
    ChooseTech();
    // XP2 declaration 0x2d2a320
    virtual bool IsExpired() const;
    // XP2 declaration 0x2d2a3a0
    virtual bool IsValidForPhase() const;
    // XP2 declaration 0x2d2a2f0
    virtual void Initialize(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
    // XP2 declaration 0x2d2a3d0
    static void Register();
    // XP2 declaration 0x2d2a400
    static void Unregister();
protected:
    // XP2 declaration 0x2d2a3b0
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
};

} // namespace GameCore::Reporting::Notification
