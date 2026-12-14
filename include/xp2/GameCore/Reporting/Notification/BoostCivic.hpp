#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Reporting/Notification/Instance.hpp"

namespace xp2::GameCore::Reporting::Notification {

class BoostCivic : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d29070
    BoostCivic();
protected:
    // XP2 declaration 0x2d29100
    // DWARF: static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const xp2::Type<"Data::TypedVariantKeyedContainer"> * pkParameters);
public:
    // XP2 declaration 0x2d29120
    static void Register();
    // XP2 declaration 0x2d291e0
    virtual ~BoostCivic();
};

} // namespace xp2::GameCore::Reporting::Notification
