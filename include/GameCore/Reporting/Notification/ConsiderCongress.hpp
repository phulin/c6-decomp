#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Reporting/Notification/Instance.hpp"

namespace GameCore::Reporting::Notification {

class ConsiderCongress : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d2b0b0
    ConsiderCongress();
protected:
    // XP2 declaration 0x2d2b1f0
    // DWARF: static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
public:
    // XP2 declaration 0x2d2b210
    static void Register();
    // XP2 declaration 0x2d2b2e0
    virtual ~ConsiderCongress();
};

} // namespace GameCore::Reporting::Notification
