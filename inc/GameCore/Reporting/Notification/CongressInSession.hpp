#pragma once

#include "Libraries.hpp"

namespace Data { class TypedVariantKeyedContainer; }

#include "GameCore/Notifications/Types.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Reporting/Notification/Instance.hpp"

namespace GameCore::Reporting::Notification {

class CongressInSession : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d2ada0
    CongressInSession();
    // XP2 declaration 0x2d2ae50
    virtual bool IsExpired() const;
    // XP2 declaration 0x2d2ae90
    virtual bool IsValidForPhase() const;
    // XP2 declaration 0x2d2ae20
    virtual void Initialize(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
    // XP2 declaration 0x2d2ade0
    static void Register();
    // XP2 declaration 0x2d2ae10
    static void Unregister();
protected:
    // XP2 declaration 0x2d2adc0
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
};

} // namespace GameCore::Reporting::Notification
