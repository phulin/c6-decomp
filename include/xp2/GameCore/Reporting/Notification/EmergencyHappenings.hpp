#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Reporting/Notification/Instance.hpp"

namespace xp2::GameCore::Reporting::Notification {

class EmergencyHappenings : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d2c6d0
    EmergencyHappenings();
protected:
    // XP2 declaration 0x2d2c7b0
    // DWARF: static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const xp2::Type<"Data::TypedVariantKeyedContainer"> * pkParameters);
public:
    // XP2 declaration 0x2d2c7d0
    static void Register();
    // XP2 declaration 0x2d2c8d0
    virtual ~EmergencyHappenings();
};

} // namespace xp2::GameCore::Reporting::Notification
