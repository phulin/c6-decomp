#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantKeyedContainer; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Notifications.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"

namespace GameCore::Reporting::Notification {

class ChooseCityProduction : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d297a0
    ChooseCityProduction();
    // XP2 declaration 0x2d297f0
    virtual bool IsDuplicate(const GameCore::Reporting::Notification::Instance & kCompareTo) const;
    // XP2 declaration 0x2d29800
    virtual bool IsExpired() const;
    // XP2 declaration 0x2d29870
    virtual bool IsValidForPhase() const;
    // XP2 declaration 0x2d297c0
    virtual void Initialize(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
    // XP2 declaration 0x2d298a0
    static void Register();
    // XP2 declaration 0x2d298d0
    static void Unregister();
protected:
    // XP2 declaration 0x2d29880
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
};

} // namespace GameCore::Reporting::Notification
