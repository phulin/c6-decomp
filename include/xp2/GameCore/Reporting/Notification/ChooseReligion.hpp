#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Reporting/Notification/Instance.hpp"

namespace xp2::GameCore::Reporting::Notification {

class ChooseReligion : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d2a0d0
    ChooseReligion();
protected:
    // XP2 declaration 0x2d2a1d0
    // DWARF: static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const xp2::Type<"Data::TypedVariantKeyedContainer"> * pkParameters);
public:
    // XP2 declaration 0x2d2a1f0
    static void Register();
    // XP2 declaration 0x2d2a2b0
    virtual ~ChooseReligion();
};

} // namespace xp2::GameCore::Reporting::Notification
