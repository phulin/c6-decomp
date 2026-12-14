#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Reporting/Notification/Instance.hpp"

namespace xp2::GameCore::Reporting::Notification {

class ConsiderCongress : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d2b0b0
    ConsiderCongress();
protected:
    // XP2 declaration 0x2d2b1f0
    // DWARF: static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const xp2::Type<"Data::TypedVariantKeyedContainer"> * pkParameters);
public:
    // XP2 declaration 0x2d2b210
    static void Register();
    // XP2 declaration 0x2d2b2e0
    virtual ~ConsiderCongress();
};

} // namespace xp2::GameCore::Reporting::Notification
