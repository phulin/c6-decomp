#pragma once

#include "Libraries.hpp"

namespace Data { class TypedVariantKeyedContainer; }

#include "GameCore/Notifications/Types.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Reporting/Notification/Instance.hpp"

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
