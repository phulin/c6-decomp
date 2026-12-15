#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Reporting/Notification/Instance.hpp"

namespace GameCore::Reporting::Notification {

class PlayerDefeated : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d313d0
    PlayerDefeated();
protected:
    // XP2 declaration 0x2d31520
    // DWARF: static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
public:
    // XP2 declaration 0x2d31540
    static void Register();
    // XP2 declaration 0x2d31600
    virtual ~PlayerDefeated();
};

} // namespace GameCore::Reporting::Notification
