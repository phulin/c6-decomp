#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Reporting/Notification/Instance.hpp"

namespace xp2::GameCore::Reporting::Notification {

class CongressResults : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d2af50
    CongressResults();
protected:
    // XP2 declaration 0x2d2af70
    // DWARF: static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const xp2::Type<"Data::TypedVariantKeyedContainer"> * pkParameters);
public:
    // XP2 declaration 0x2d2af90
    static void Register();
    // XP2 declaration 0x2d2b090
    virtual ~CongressResults();
};

} // namespace xp2::GameCore::Reporting::Notification
