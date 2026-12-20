#pragma once

#include "Simulation/NotificationFactory.hpp"

#include "XP2/Types.hpp"
#include "GameCore/Reporting/Notification/Instance.hpp"

namespace GameCore::Reporting::Notification {

class CommandUnits : public GameCore::Reporting::Notification::Instance {
protected:
    // XP2 declaration 0x2d2aaf0
    // DWARF: static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
    static Simulation::Reporting::NotificationFactory Create;
public:
    // XP2 declaration 0x2d2ab10
    static void Register(Manager&);
    // XP2 declaration 0x2d2abd0
    virtual ~CommandUnits();
};

} // namespace GameCore::Reporting::Notification
