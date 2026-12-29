#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantKeyedContainer; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Notifications.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"

namespace GameCore::Reporting::Notification {

class ConsiderGovernmentChange : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d2b520
    ConsiderGovernmentChange();
    // XP2 declaration 0x2d2b570
    virtual bool IsExpired() const;
    // XP2 declaration 0x2d2b5f0
    virtual bool IsValidForPhase() const;
    // XP2 declaration 0x2d2b600
    virtual bool IsNeeded() const;
    // XP2 declaration 0x2d2b540
    virtual void Initialize(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
    // XP2 declaration 0x2d2b630
    static void Register();
    // XP2 declaration 0x2d2b660
    static void Unregister();
protected:
    // XP2 declaration 0x2d2b610
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
};

} // namespace GameCore::Reporting::Notification
