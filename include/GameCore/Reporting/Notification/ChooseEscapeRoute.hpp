#pragma once

#include "Simulation/NotificationFactory.hpp"

#include "XP2/Types.hpp"
#include "GameCore/Reporting/Notification/Instance.hpp"

namespace GameCore::Reporting::Notification {

class ChooseEscapeRoute : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d29d80
    ChooseEscapeRoute();
protected:
    // XP2 declaration 0x2d29e20
    // DWARF: static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
    static Simulation::Reporting::NotificationFactory Create;
public:
    // XP2 declaration 0x2d29e40
    static void Register(Manager&);
    // XP2 declaration 0x2d29f00
    virtual ~ChooseEscapeRoute();
};

} // namespace GameCore::Reporting::Notification
