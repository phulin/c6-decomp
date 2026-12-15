#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Reporting/Notification/Instance.hpp"

namespace GameCore::Reporting::Notification {

class GovernorOpportunity : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d2d200
    GovernorOpportunity();
protected:
    // XP2 declaration 0x2d2d2c0
    // DWARF: static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
public:
    // XP2 declaration 0x2d2d2e0
    static void Register();
    // XP2 declaration 0x2d2d3a0
    virtual ~GovernorOpportunity();
};

} // namespace GameCore::Reporting::Notification
