#pragma once

#include "Libraries.hpp"

namespace Data { class TypedVariantKeyedContainer; }

#include "GameCore/Notifications/Types.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Reporting/Notification/Instance.hpp"

namespace GameCore::Reporting::Notification {

class EmergencyHappenings : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d2c6d0
    EmergencyHappenings();
    // XP2 declaration 0x2d2c6f0
    virtual bool IsDuplicate(const GameCore::Reporting::Notification::Instance & kCompareTo) const;
    // XP2 declaration 0x2d2c7d0
    static void Register();
    // XP2 declaration 0x2d2c840
    static void Unregister();
protected:
    // XP2 declaration 0x2d2c7b0
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
};

} // namespace GameCore::Reporting::Notification
