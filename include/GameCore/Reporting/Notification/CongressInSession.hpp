#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Reporting/Notification/Instance.hpp"

namespace GameCore::Reporting::Notification {

class CongressInSession : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d2ada0
    CongressInSession();
protected:
    // XP2 declaration 0x2d2adc0
    // DWARF: static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
public:
    // XP2 declaration 0x2d2ade0
    static void Register();
    // XP2 declaration 0x2d2af30
    virtual ~CongressInSession();
};

} // namespace GameCore::Reporting::Notification
