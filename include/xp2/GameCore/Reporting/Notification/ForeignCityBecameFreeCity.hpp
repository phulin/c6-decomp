#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Reporting/Notification/Instance.hpp"

namespace xp2::GameCore::Reporting::Notification {

class ForeignCityBecameFreeCity : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d2cb20
    ForeignCityBecameFreeCity();
    // XP2 declaration 0x2d2cbd0
    static void Register();
protected:
    // XP2 declaration 0x2d2cc00
    // DWARF: static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const xp2::Type<"Data::TypedVariantKeyedContainer"> * pkParameters);
public:
    // XP2 declaration 0x2d2ccb0
    virtual ~ForeignCityBecameFreeCity();
};

} // namespace xp2::GameCore::Reporting::Notification
