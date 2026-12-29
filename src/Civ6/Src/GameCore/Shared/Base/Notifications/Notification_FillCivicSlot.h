#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantKeyedContainer; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Notifications.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"

namespace GameCore::Reporting::Notification {

class FillCivicSlot : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d2c8f0
    FillCivicSlot();
    // XP2 declaration 0x2d2c940
    virtual bool IsExpired() const;
    // XP2 declaration 0x2d2c9e0
    virtual bool IsValidForPhase() const;
    // XP2 declaration 0x2d2c9f0
    virtual bool IsNeeded() const;
    // XP2 declaration 0x2d2c910
    virtual void Initialize(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
    // XP2 declaration 0x2d2ca20
    static void Register();
    // XP2 declaration 0x2d2ca50
    static void Unregister();
protected:
    // XP2 declaration 0x2d2ca00
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
};

} // namespace GameCore::Reporting::Notification
