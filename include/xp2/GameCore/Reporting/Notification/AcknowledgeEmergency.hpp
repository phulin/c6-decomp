#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Reporting/Notification/Instance.hpp"

namespace xp2::GameCore::Reporting::Notification {

class AcknowledgeEmergency : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d28e10
    AcknowledgeEmergency();
protected:
    // XP2 declaration 0x2d28eb0
    // DWARF: static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const xp2::Type<"Data::TypedVariantKeyedContainer"> * pkParameters);
public:
    // XP2 declaration 0x2d28ed0
    static void Register();
    // XP2 declaration 0x2d28fc0
    virtual ~AcknowledgeEmergency();
};

} // namespace xp2::GameCore::Reporting::Notification
