#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Reporting/Notification/Instance.hpp"

namespace GameCore::Reporting::Notification {

class ChooseBelief : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d295e0
    ChooseBelief();
protected:
    // XP2 declaration 0x2d296a0
    // DWARF: static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
public:
    // XP2 declaration 0x2d296c0
    static void Register();
    // XP2 declaration 0x2d29780
    virtual ~ChooseBelief();
};

} // namespace GameCore::Reporting::Notification
