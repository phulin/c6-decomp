#pragma once

#include "Simulation/NotificationFactory.hpp"

#include "XP2/Types.hpp"
#include "GameCore/Reporting/Notification/Instance.hpp"

namespace GameCore::Reporting::Notification {

class ConsiderRazeCity : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d2b710
    ConsiderRazeCity();
protected:
    // XP2 declaration 0x2d2b830
    // DWARF: static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
    static Simulation::Reporting::NotificationFactory Create;
public:
    // XP2 declaration 0x2d2b850
    static void Register(Manager&);
    // XP2 declaration 0x2d2b910
    virtual ~ConsiderRazeCity();
};

} // namespace GameCore::Reporting::Notification
