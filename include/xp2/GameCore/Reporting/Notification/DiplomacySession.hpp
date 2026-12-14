#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Reporting/Notification/Instance.hpp"

namespace xp2::GameCore::Reporting::Notification {

class DiplomacySession : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d2bb10
    DiplomacySession();
    // XP2 declaration 0x2d2c0f0
    GameCore::Diplomacy::Action::Types::Type GetActionType() const;
protected:
    // XP2 declaration 0x2d2c160
    GameCore::Diplomacy::SessionID GetSessionID() const;
    // XP2 declaration 0x2d2c430
    // DWARF: static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const xp2::Type<"Data::TypedVariantKeyedContainer"> * pkParameters);
public:
    // XP2 declaration 0x2d2c450
    static void Register();
    // XP2 declaration 0x2d2c5a0
    virtual ~DiplomacySession();
};

} // namespace xp2::GameCore::Reporting::Notification
