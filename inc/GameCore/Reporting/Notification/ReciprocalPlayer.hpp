#pragma once

#include "Libraries.hpp"

namespace Data { class TypedVariantKeyedContainer; }

#include "GameCore/Notifications/Types.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Reporting/Notification/Instance.hpp"

namespace GameCore::Reporting::Notification {

class ReciprocalPlayer : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d31e40
    ReciprocalPlayer();
    // XP2 declaration 0x2d31e60
    virtual bool IsDuplicate(const GameCore::Reporting::Notification::Instance & kCompareTo) const;
    // XP2 declaration 0x2d31f50
    static void Register();
    // XP2 declaration 0x2d31fc0
    static void Unregister();
protected:
    // XP2 declaration 0x2d31f30
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
};

} // namespace GameCore::Reporting::Notification
