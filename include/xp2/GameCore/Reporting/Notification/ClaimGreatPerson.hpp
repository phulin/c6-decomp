#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Reporting/Notification/Instance.hpp"

namespace xp2::GameCore::Reporting::Notification {

class ClaimGreatPerson : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d2a810
    ClaimGreatPerson();
protected:
    // XP2 declaration 0x2d2a8c0
    // DWARF: static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const xp2::Type<"Data::TypedVariantKeyedContainer"> * pkParameters);
public:
    // XP2 declaration 0x2d2a8e0
    static void Register();
    // XP2 declaration 0x2d2a9a0
    virtual ~ClaimGreatPerson();
};

} // namespace xp2::GameCore::Reporting::Notification
