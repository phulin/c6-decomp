#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Reporting/Notification/Instance.hpp"

namespace GameCore::Reporting::Notification {

class ChoosePantheon : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d29f20
    ChoosePantheon();
protected:
    // XP2 declaration 0x2d29fd0
    // DWARF: static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
public:
    // XP2 declaration 0x2d29ff0
    static void Register();
    // XP2 declaration 0x2d2a0b0
    virtual ~ChoosePantheon();
};

} // namespace GameCore::Reporting::Notification
