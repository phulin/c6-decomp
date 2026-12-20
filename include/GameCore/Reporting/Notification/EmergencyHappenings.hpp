#pragma once

#include "Simulation/NotificationFactory.hpp"

#include "XP2/Types.hpp"
#include "GameCore/Reporting/Notification/Instance.hpp"

namespace GameCore::Reporting::Notification {

class EmergencyHappenings : public GameCore::Reporting::Notification::Instance {
public:
    static bool IsDuplicate(const Instance& candidate, const Instance& other);
    // XP2 declaration 0x2d2c6d0
    EmergencyHappenings();
protected:
    // XP2 declaration 0x2d2c7b0
    // DWARF: static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
    static Simulation::Reporting::NotificationFactory Create;
public:
    // XP2 declaration 0x2d2c7d0
    static void Register(Manager&);
    // XP2 declaration 0x2d2c8d0
    virtual ~EmergencyHappenings();
};

} // namespace GameCore::Reporting::Notification
