#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Reporting/Notification/Instance.hpp"

namespace xp2::GameCore::Reporting::Notification {

class DedicationQuest : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d2b930
    DedicationQuest();
protected:
    // XP2 declaration 0x2d2ba10
    // DWARF: static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const xp2::Type<"Data::TypedVariantKeyedContainer"> * pkParameters);
public:
    // XP2 declaration 0x2d2ba30
    static void Register();
    // XP2 declaration 0x2d2baf0
    virtual ~DedicationQuest();
};

} // namespace xp2::GameCore::Reporting::Notification
