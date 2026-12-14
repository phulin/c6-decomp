#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Reporting/Notification/Instance.hpp"

namespace xp2::GameCore::Reporting::Notification {

class ReciprocalPlayer : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d31e40
    ReciprocalPlayer();
protected:
    // XP2 declaration 0x2d31f30
    // DWARF: static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const xp2::Type<"Data::TypedVariantKeyedContainer"> * pkParameters);
public:
    // XP2 declaration 0x2d31f50
    static void Register();
    // XP2 declaration 0x2d32050
    virtual ~ReciprocalPlayer();
};

} // namespace xp2::GameCore::Reporting::Notification
