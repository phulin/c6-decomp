#pragma once

#include "Libraries.hpp"

namespace Data { class TypedVariantKeyedContainer; }

#include "GameCore/Notifications/Types.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Reporting/Notification/Instance.hpp"

namespace GameCore::Reporting::Notification {

class GiveInfluenceToken : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d2ccd0
    GiveInfluenceToken();
    // XP2 declaration 0x2d2cd20
    virtual bool IsExpired() const;
    // XP2 declaration 0x2d2cd80
    virtual bool IsValidForPhase() const;
    // XP2 declaration 0x2d2ccf0
    virtual void Initialize(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
    // XP2 declaration 0x2d2cdb0
    static void Register();
    // XP2 declaration 0x2d2cde0
    static void Unregister();
protected:
    // XP2 declaration 0x2d2cd90
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
};

} // namespace GameCore::Reporting::Notification
